#!/usr/bin/env python3
"""Generate the Breezy Emerald world viewer from the game's source data.

Reads the real game data (C preprocessor output of the species and item
tables, map JSON files, map scripts, wild encounters, region map graphics)
and writes a self-contained viewer to build/world_viewer/:

    index.html          the page (copied from this folder)
    data.json           locations, sources, Pokémon, TMs and items
    map.png             the in-game Hoenn region map, scaled x4
    pokemon_icons.png   atlas of 32x32 Pokémon icons
    item_icons.png      atlas of 24x24 item icons

Run from the repository root:  python3 tools/breezy/world_viewer/generate.py
"""
import glob
import json
import os
import re
import shutil
import subprocess
import sys
from collections import defaultdict
from datetime import datetime, timezone

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(ROOT, 'build', 'world_viewer')
CPP = ['arm-none-eabi-cpp', '-iquote', 'include', '-Wno-trigraphs', '-DMODERN=1',
       '-DTESTING=0', '-DEMERALD', '-std=gnu17']

MAP_SCALE = 4          # region map cells are 8 px; the image is scaled x4
MAP_ORIGIN = (1, 2)    # MAPCURSOR_X_MIN / MAPCURSOR_Y_MIN in src/region_map.c
ICON_COLS = 32

# Sections with their own cell that also get a round marker on it.
MARKED_CELLS = ('MAPSEC_MIRAGE_ISLAND', 'MAPSEC_SKY_PILLAR')

warnings = []


# Maps the game splits in two (a map whose top rows use their own wild
# tables). The viewer shows the part above row max_y as its own location:
# wild tables whose base_label ends in suffix, objects above max_y, map
# scripts run by those objects, and the maps listed in `maps`. None at the
# moment: Route 104's north part, the first such case, is now a map of its
# own (Rustboro Pond). Entry format:
#   'MAP_X': {'max_y': 34, 'suffix': '_North', 'id': 'MAP_X_NORTH',
#             'map_name': 'X_North', 'section': 'MAPSEC_X_NORTH',
#             'name': 'X North', 'cells': [[0, 7]], 'maps': [...]},
SPLIT_MAPS = {}

def rel(*p):
    return os.path.join(ROOT, *p)


def read(*p):
    with open(rel(*p), encoding='utf-8') as f:
        return f.read()


def preprocess(src):
    return subprocess.run(CPP + [src], cwd=ROOT, capture_output=True, text=True, check=True).stdout


# ---------------------------------------------------------------- C helpers

def parse_enum(text, header):
    """Return {name: value} for the enum whose declaration starts with header."""
    i = text.index(header)
    body = text[text.index('{', i) + 1:text.index('};', i)]
    body = '\n'.join(l for l in body.split('\n') if not l.lstrip().startswith('#'))
    values, nxt = {}, 0
    for entry in body.split(','):
        entry = entry.strip()
        if not entry:
            continue
        if '=' in entry:
            name, expr = (x.strip() for x in entry.split('=', 1))
            if re.fullmatch(r'-?\d+', expr):
                val = int(expr)
            elif re.fullmatch(r'0x[0-9a-fA-F]+', expr):
                val = int(expr, 16)
            elif expr in values:
                val = values[expr]
            else:
                continue
        else:
            name, val = entry, nxt
        values[name] = val
        nxt = val + 1
    return values


def c_blocks(text, array_marker, key_prefix):
    """Yield (key, body) for designated initializers [KEY_X] = { ... } after array_marker."""
    pos = 0
    pat = re.compile(r'\n\s*\[(' + key_prefix + r'\w*)\]\s*=\s*\n?\s*\{')
    for start in [m.start() for m in re.finditer(re.escape(array_marker), text)]:
        end = text.find('\n};', start)
        chunk = text[start:end]
        for m in pat.finditer(chunk):
            depth, i = 0, m.end() - 1
            while True:
                c = chunk[i]
                if c == '{':
                    depth += 1
                elif c == '}':
                    depth -= 1
                    if depth == 0:
                        break
                elif c == '"':
                    i += 1
                    while chunk[i] != '"':
                        i += 2 if chunk[i] == '\\' else 1
                i += 1
            yield m.group(1), chunk[m.end():i]
    return pos


def c_int(expr):
    """Evaluate the small constant expressions found in the tables (ternaries, arithmetic)."""
    expr = expr.strip()
    py = re.sub(r'(\S[^?:]*?)\?([^:]*):(.*)', r'(\2) if (\1) else (\3)', expr)
    try:
        return int(eval(py, {'__builtins__': {}}))
    except Exception:
        return None


def field(body, name):
    m = re.search(r'\.' + name + r'\s*=\s*((?:[^,\n(]|\([^()]*\))+)', body)
    return m.group(1).strip() if m else None


def string_of(expr):
    if not expr:
        return None
    m = re.search(r'"((?:[^"\\]|\\.)*)"', expr)
    return m.group(1) if m else None


def read_jasc(path):
    lines = open(path, encoding='utf-8').read().split('\n')
    cols = [tuple(int(v) for v in l.split()) for l in lines[3:] if l.strip()]
    flat = [c for rgb in cols for c in rgb]
    return flat + [0] * (768 - len(flat))


def nice_name(raw):
    """'ROUTE 101' -> 'Route 101', 'GraniteCave_1F' -> 'Granite Cave 1F'."""
    if raw.isupper() or ' ' in raw:
        words = raw.replace('_', ' ').split()
        return ' '.join(w if re.fullmatch(r'[0-9A-Z]{1,3}\d*F?|B\d+F|\d+\w*', w) and not w.isalpha()
                        else w.capitalize() for w in words)
    s = re.sub(r'(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z][a-z])', ' ', raw).replace('_', ' ')
    return re.sub(r'\s+', ' ', s).strip()


# ------------------------------------------------------------------ species

# Dex numbers of the base stage of each starter line and of each fossil line.
STARTERS = {1, 4, 7, 152, 155, 158, 252, 255, 258, 387, 390, 393, 495, 498, 501, 650, 653, 656}
FOSSILS = {138, 140, 142, 345, 347, 408, 410, 564, 566, 696, 698}


def load_species(poke_i):
    dex = parse_enum(poke_i, 'enum NationalDexOrder')
    icon_paths = dict(re.findall(r'(gMonIcon_\w+)\[\]\s*=\s*INCGFX_U8\("([^"]+)"', poke_i))
    species = {}
    for key, body in c_blocks(poke_i, 'const struct SpeciesInfo gSpeciesInfo', 'SPECIES_'):
        nat = field(body, 'natDexNum')
        name = string_of(field(body, 'speciesName'))
        if not nat or nat not in dex or dex[nat] == 0 or not name:
            continue
        evos = []
        m = re.search(r'\.evolutions\s*=\s*\(const struct Evolution\[\]\)\s*\{(.*?)\{\s*(?:EVOLUTIONS_END|0xFFFF)\s*\}', body, re.S)
        if m:
            evos = re.findall(r'\{\s*(EVO_\w+)\s*,\s*([^,]*),\s*(SPECIES_\w+)', m.group(1))
        species[key] = {
            'id': key,
            'dex': dex[nat],
            'name': name,
            'icon': icon_paths.get(field(body, 'iconSprite') or ''),
            'pal': c_int(field(body, 'iconPalIndex') or '0') or 0,
            'evos': [(e, p.strip(), t) for e, p, t in evos],
            'items': [x for x in (field(body, 'itemCommon'), field(body, 'itemRare')) if x and x != 'ITEM_NONE'],
            'learnset': field(body, 'levelUpLearnset'),
            'special': bool(re.search(r'\.is(RestrictedLegendary|SubLegendary|Mythical)\s*=\s*(TRUE|1)\b', body)),
            'form': bool(re.search(r'\.is(MegaEvolution|PrimalReversion|UltraBurst|Gigantamax|TeraForm)\s*=\s*TRUE', body)),
        }
    return species


def load_species_aliases():
    """Aliases from include/constants/species.h (e.g. SPECIES_SHELLOS = SPECIES_SHELLOS_WEST)."""
    pairs = dict(re.findall(r'^\s*(SPECIES_\w+)\s*=\s*(SPECIES_\w+)\s*,', read('include', 'constants', 'species.h'), re.M))
    aliases = {}
    for a in pairs:
        t = pairs[a]
        while t in pairs and t != a:
            t = pairs[t]
        aliases[a] = t
    return aliases


def build_icon_atlas(entries, size, out_path, loader):
    rows = (len(entries) + ICON_COLS - 1) // ICON_COLS
    atlas = Image.new('RGBA', (ICON_COLS * size, max(1, rows) * size), (0, 0, 0, 0))
    for n, entry in enumerate(entries):
        try:
            img = loader(entry)
        except Exception as e:  # noqa: BLE001
            warnings.append(f'icon for {entry} not loaded: {e}')
            continue
        if img is not None:
            atlas.paste(img, ((n % ICON_COLS) * size, (n // ICON_COLS) * size))
    atlas.save(out_path, optimize=True)


def mon_icon(sp):
    if not sp['icon']:
        return None
    img = Image.open(rel(sp['icon']))
    pal = read_jasc(rel('graphics', 'pokemon', 'icon_palettes', f"pal{sp['pal']}.pal"))
    frame = img.crop((0, 0, 32, 32))
    if frame.mode == 'P':
        frame.putpalette(pal)
        rgba = frame.convert('RGBA')
        px = rgba.load()
        idx = frame.load()
        for y in range(32):
            for x in range(32):
                if idx[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        return rgba
    return frame.convert('RGBA')


# -------------------------------------------------------------------- items

def load_items(item_i):
    values = parse_enum(item_i, 'enum __attribute__((packed)) Item')
    by_value = {}
    for name, v in values.items():
        # The first ITEM_ name declared for a value is canonical (skips FIRST_BERRY_INDEX etc.).
        if name.startswith('ITEM_') and 'INDEX' not in name:
            by_value.setdefault(v, name)
    gfx = read('src', 'data', 'graphics', 'items.h')
    pics = dict(re.findall(r'(gItemIcon_\w+)\[\]\s*=\s*INCGFX_U32\("([^"]+)"', gfx))
    pals = dict(re.findall(r'(gItemIconPalette_\w+)\[\]\s*=\s*INCGFX_U16\("([^"]+)"', gfx))
    items = {}
    for key, body in c_blocks(item_i, 'const struct ItemInfo gItemsInfo', 'ITEM_'):
        if key not in values or values[key] == 0:
            continue
        canon = by_value[values[key]]
        items[canon] = {
            'id': canon,
            'num': values[key],
            'name': (re.search(r'\.name\s*=[^\n]*?"((?:[^"\\]|\\.)*)"', body) or [None, None])[1],
            'pocket': (field(body, 'pocket') or 'POCKET_NONE').replace('POCKET_', ''),
            'pic': pics.get(field(body, 'iconPic') or ''),
            'palf': pals.get(field(body, 'iconPalette') or ''),
        }
    return values, by_value, items


def item_icon(it):
    if not it['pic']:
        return None
    img = Image.open(rel(it['pic']))
    if img.mode == 'P' and it['palf']:
        pal = read_jasc(rel(it['palf']))
        idx = img.load()
        img.putpalette(pal)
        rgba = img.convert('RGBA')
        px = rgba.load()
        for y in range(img.size[1]):
            for x in range(img.size[0]):
                if idx[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        return rgba.crop((0, 0, 24, 24))
    return img.convert('RGBA').crop((0, 0, 24, 24))


def tm_list(items, move_names, move_types):
    text = read('include', 'constants', 'tms_hms.h')
    def moves(macro):
        m = re.search(r'#define ' + macro + r'\(F\)\s*\\\n(.*?)\n\s*\n', text, re.S)
        return re.findall(r'F\((\w+)\)', m.group(1)) if m else []
    out = []
    for n, mv in enumerate(moves('FOREACH_TM'), 1):
        out.append({'id': f'ITEM_TM{n:02d}', 'label': f'TM{n:02d}', 'move': move_names.get('MOVE_' + mv, mv.title()),
                    'type': move_types.get('MOVE_' + mv, '')})
    for n, mv in enumerate(moves('FOREACH_HM'), 1):
        out.append({'id': f'ITEM_HM{n:02d}', 'label': f'HM{n:02d}', 'move': move_names.get('MOVE_' + mv, mv.title()),
                    'type': move_types.get('MOVE_' + mv, '')})
    return out


# --------------------------------------------------------------- map sources

ITEM_RE = re.compile(r'\b(ITEM_[A-Z0-9_]+)\b')
LABEL_RE = re.compile(r'^([A-Za-z0-9_]+)::?\s*$')


def script_events(text):
    """Return [(label, command, args)] for source commands in a script file."""
    out, label = [], None
    for raw in text.split('\n'):
        line = raw.split('@')[0].strip()
        m = LABEL_RE.match(line)
        if m:
            label = m.group(1)
            continue
        m = re.match(r'(giveitem|finditem|giveitem_msg|givemon|giveegg|setwildbattle|seteventmon|pokemart|ingame_trade)\s+(.*)', line)
        if m:
            out.append((label, m.group(1), [a.strip() for a in m.group(2).split(',')]))
    return out


TRAINER_CMD_RE = re.compile(r'^(trainerbattle\w*|setmultitrainerbattle)\s+(.*)')
FLOW_RE = re.compile(r'^(?:goto|call|goto_if\w*|call_if\w*)\s+(.*)')


def script_trainers(text):
    """Return ({label: [trainer constants]}, {label: labels it jumps to}) for a script file."""
    battles, jumps, label = defaultdict(list), defaultdict(set), None
    for raw in text.split('\n'):
        line = raw.split('@')[0].strip()
        m = LABEL_RE.match(line)
        if m:
            label = m.group(1)
            continue
        if label is None:
            continue
        m = TRAINER_CMD_RE.match(line)
        if m:
            for t in re.findall(r'\b(TRAINER_[A-Z0-9_]+)\b', m.group(2)):
                if t != 'TRAINER_NONE' and t not in battles[label]:
                    battles[label].append(t)
        m = FLOW_RE.match(line)
        if m:
            jumps[label].update(re.findall(r'\b([A-Za-z_]\w*_(?:EventScript|Script)\w*)\b', m.group(1)))
    return battles, jumps


def species_constant(name):
    """Species name as written in trainers.party -> SPECIES_ constant (as tools/trainerproc does)."""
    if name.startswith('SPECIES_'):
        return name
    name = name.replace('\u2642', '_M').replace('\u2640', '_F').replace('\u00e9', 'E').replace('\u00c9', 'E')
    name = re.sub(r"['\u2019%]", '', name)
    return 'SPECIES_' + re.sub(r'[^A-Za-z0-9]+', '_', name).strip('_').upper()


def load_parties(text):
    """Parse src/data/trainers.party into {TRAINER_X: {...}}."""
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    parties = {}
    for m in re.finditer(r'^=== (TRAINER_\w+) ===\s*\n(.*?)(?=^=== |\Z)', text, re.S | re.M):
        blocks = [b.strip() for b in re.split(r'\n\s*\n', m.group(2)) if b.strip()]
        if not blocks:
            continue
        head = dict(l.split(':', 1) for l in blocks[0].split('\n') if ':' in l)
        head = {k.strip(): v.strip() for k, v in head.items()}
        mons = []
        for b in blocks[1:]:
            lines = [l.strip() for l in b.split('\n') if l.strip()]
            first = lines[0]
            item = None
            if ' @ ' in first:
                first, item = (x.strip() for x in first.split(' @ ', 1))
            first = re.sub(r'\s*\((M|F)\)\s*$', '', first)
            nick = None
            pm = re.match(r'(.*?)\s*\(([^()]+)\)$', first)
            if pm:
                nick, first = pm.group(1).strip() or None, pm.group(2).strip()
            mon = {'name': first, 'species': species_constant(first), 'moves': []}
            if nick:
                mon['nick'] = nick
            if item:
                mon['item'] = item
            for l in lines[1:]:
                if l.startswith('- '):
                    mon['moves'].append(l[2:].strip())
                elif ':' in l:
                    k, v = (x.strip() for x in l.split(':', 1))
                    if k in ('Level', 'Ability', 'IVs', 'EVs', 'Nature', 'Shiny', 'Ball', 'Happiness', 'Tera Type'):
                        mon[k.lower().replace(' ', '_')] = v
                elif l.endswith(' Nature'):
                    mon['nature'] = l[:-len(' Nature')]
            mons.append(mon)
        parties[m.group(1)] = {
            'name': head.get('Name', ''), 'class': head.get('Class', 'Pkmn Trainer'),
            'double': head.get('Double Battle', 'No').lower() == 'yes' or head.get('Battle Type', '').lower().startswith('double'),
            'ai': head.get('AI', ''), 'items': head.get('Items', ''), 'mons': mons,
        }
    return parties


def default_moves(learnset, level):
    """The moves a trainer's Pokémon knows when the party lists none (GiveBoxMonInitialMoveset)."""
    moves = []
    for lv, mv in learnset:
        if lv > level:
            break
        if lv == 0 or mv in moves:
            continue
        if len(moves) == 4:
            moves.pop(0)
        moves.append(mv)
    return moves


def mart_macros():
    """Item list macros used in Poke Mart lists (Breezy Emerald common stock)."""
    macros = {}
    text = read('asm', 'macros', 'event.inc')
    for m in re.finditer(r'^\s*\.macro\s+(breezy_mart_\w+)\s*\n(.*?)^\s*\.endm', text, re.M | re.S):
        macros[m.group(1)] = re.findall(r'\.2byte\s+(\w+)', m.group(2))
    return macros


def mart_badge_requirements():
    """Badges needed to buy an item in a Poke Mart (sMartBadgeRequirements in src/shop_criteria.c)."""
    text = read('src', 'shop_criteria.c')
    block = re.search(r'sMartBadgeRequirements\[\]\s*=\s*\{(.*?)\n\};', text, re.S)
    return {it: int(n) for it, n in re.findall(r'\{\s*(ITEM_\w+),\s*(\d+)\s*\}', block.group(1))} if block else {}


def fishing_rod_group_chances():
    """Chance (%) of each slot group (old, good, super) for each Fishing Rod level
    (sFishingRodGroupChances in src/wild_encounter.c)."""
    text = read('src', 'wild_encounter.c')
    block = re.search(r'sFishingRodGroupChances\[\]\[[^\]]*\]\s*=\s*\{(.*?)\n\};', text, re.S)
    rows = re.findall(r'\[(\w+)_ROD\]\s*=\s*\{\s*(\d+),\s*(\d+),\s*(\d+)\s*\}', block.group(1))
    order = {'OLD': 1, 'GOOD': 2, 'SUPER': 3}
    return {order[r[0]]: dict(zip(('old_rod', 'good_rod', 'super_rod'), map(int, r[1:]))) for r in rows}


def mart_lists(texts):
    macros = mart_macros()
    lists = {}
    for text in texts:
        for m in re.finditer(r'^([A-Za-z0-9_]+):+\s*\n((?:\s*(?:\.2byte\s+\w+|breezy_mart_\w+)\s*\n)+)\s*pokemartlistend', text, re.M):
            items = []
            for line in m.group(2).split('\n'):
                line = line.strip()
                if line.startswith('.2byte'):
                    items.append(line.split()[1])
                elif line in macros:
                    items.extend(macros[line])
            lists[m.group(1)] = items
    return lists


def main():
    os.makedirs(OUT, exist_ok=True)
    poke_i = preprocess('src/pokemon.c')
    item_i = preprocess('src/item.c')

    species = load_species(poke_i)
    aliases = load_species_aliases()

    def canon(sp):
        """Alias constants (used in maps, tables and parties) -> the gSpeciesInfo key."""
        return aliases.get(sp, sp)
    item_values, item_by_value, items = load_items(item_i)
    moves_h = read('src', 'data', 'moves_info.h')
    move_names = dict(re.findall(r'\[(MOVE_\w+)\]\s*=\s*\{\s*\.name\s*=\s*COMPOUND_STRING\("([^"]*)"\)', moves_h))
    move_types = {}
    for m in re.finditer(r'\[(MOVE_\w+)\]\s*=\s*\{', moves_h):
        t = re.search(r'\.type\s*=\s*TYPE_(\w+)', moves_h[m.end():m.end() + 3000])
        if t:
            move_types[m.group(1)] = t.group(1).title()

    def canon_item(name):
        return item_by_value.get(item_values[name]) if name in item_values else None

    # National Pokédex entries: the base species of each enabled dex number.
    by_dex = {}
    for sp in species.values():
        if sp['form']:
            continue
        if sp['dex'] not in by_dex:
            by_dex[sp['dex']] = sp
    dex_of = {k: v['dex'] for k, v in species.items()}

    # ------------------------------------------------------------- maps
    sections = {s['id']: s for s in json.loads(read('src', 'data', 'region_map', 'region_map_sections.json'))['map_sections']}
    layout = read('src', 'data', 'region_map', 'region_map_layout.h')
    rows = re.findall(r'\{(MAPSEC_[^}]*)\}', layout[layout.index('sRegionMap_MapSectionLayout'):])
    cells = defaultdict(list)
    for y, row in enumerate(rows):
        for x, sec in enumerate(s.strip() for s in row.split(',')):
            if sec and sec != 'MAPSEC_NONE':
                cells[sec].append([x, y])

    maps = {}
    for path in sorted(glob.glob(rel('data', 'maps', '*', 'map.json'))):
        m = json.load(open(path, encoding='utf-8'))
        if m.get('region') != 'REGION_HOENN':
            continue
        maps[m['id']] = {'json': m, 'dir': os.path.dirname(path), 'name': m['name']}

    # Battle Tents with no way in: their maps still exist, but no map outside
    # the tent warps to them, so nothing in them can be obtained.
    for lobby in [mid for mid in maps if mid.endswith('_BATTLE_TENT_LOBBY')]:
        tent = lobby[:-len('LOBBY')]
        if not any(w['dest_map'].startswith(tent) for mid, mp in maps.items() if not mid.startswith(tent)
                   for w in mp['json'].get('warp_events', [])):
            maps = {mid: mp for mid, mp in maps.items() if not mid.startswith(tent)}

    # Marine and Terra Caves: the abnormal weather that opens them no longer
    # happens, so nothing in them can be obtained.
    closed = ('MAP_MARINE_CAVE', 'MAP_TERRA_CAVE', 'MAP_UNDERWATER_MARINE_CAVE')
    maps = {mid: mp for mid, mp in maps.items() if not mid.startswith(closed)}

    # Split maps: the north part becomes a map of its own, in its own section.
    for mid, sp in SPLIT_MAPS.items():
        sec = maps[mid]['json']['region_map_section']
        sections[sp['section']] = {'id': sp['section'], 'name': sp['name']}
        cells[sp['section']] = sp['cells']
        cells[sec] = [c for c in cells[sec] if c not in sp['cells']]
        maps[sp['id']] = {'json': {'id': sp['id'], 'region_map_section': sp['section']}, 'dir': None, 'name': sp['map_name']}
        for other in sp['maps']:
            maps[other]['json']['region_map_section'] = sp['section']

    def part(mid, y):
        """The map an object at row y belongs to, for split maps."""
        sp = SPLIT_MAPS.get(mid)
        return sp['id'] if sp and y is not None and y < sp['max_y'] else mid

    loc_of_map = {mid: mp['json'].get('region_map_section', 'MAPSEC_NONE') for mid, mp in maps.items()}
    map_sources = defaultdict(lambda: {'wild': {}, 'items': [], 'mons': []})

    def add_item(mid, item, how, extra=''):
        c = canon_item(item)
        if not c:
            if item not in ('ITEM_NONE',):
                warnings.append(f'{mid}: unknown item {item}')
            return
        entry = {'item': c, 'how': how, 'note': extra}
        lst = map_sources[mid]['items']
        if how in ('shop', 'gift', 'found') and entry in lst:
            return
        lst.append(entry)

    def add_mon(mid, sp, how, extra=''):
        sp = canon(sp)
        if sp not in species:
            warnings.append(f'{mid}: unknown species {sp}')
            return
        entry = {'species': sp, 'how': how, 'note': extra}
        if entry not in map_sources[mid]['mons']:
            map_sources[mid]['mons'].append(entry)

    # Berry trees planted at the start of a new game.
    tree_berry = dict(re.findall(r'setberrytree\s+(BERRY_TREE_\w+)\s*,\s*BERRY_ID_(\w+)', read('data', 'scripts', 'new_game.inc')))

    # Ground items, hidden items and berry trees from map.json.
    for mid, mp in maps.items():
        m = mp['json']
        for o in m.get('object_events', []):
            # Item balls and fossils, also those with their own script
            # (e.g. one that can only be taken after an event)
            is_item_obj = (o.get('graphics_id') in ('OBJ_EVENT_GFX_ITEM_BALL', 'OBJ_EVENT_GFX_FOSSIL')
                           and str(o.get('trainer_sight_or_berry_tree_id', '')).startswith('ITEM_'))
            if o.get('script') == 'Common_EventScript_FindItem' or is_item_obj:
                hidden = 'HIDDEN' in (o.get('flag') or '')
                add_item(part(mid, o.get('y')), o.get('trainer_sight_or_berry_tree_id', ''), 'hidden' if hidden else 'ground')
            elif o.get('script') == 'BerryTreeScript':
                tree = o.get('trainer_sight_or_berry_tree_id', '')
                if tree in tree_berry:
                    add_item(part(mid, o.get('y')), f'ITEM_{tree_berry[tree]}_BERRY', 'berry tree')
        for b in m.get('bg_events', []):
            if b.get('type') == 'hidden_item':
                add_item(part(mid, b.get('y')), b.get('item', ''), 'hidden')

    # Map scripts and the shared scripts they call.
    script_texts = {}
    for mid, mp in maps.items():
        p = os.path.join(mp['dir'], 'scripts.inc') if mp['dir'] else ''
        if os.path.exists(p):
            script_texts[mid] = open(p, encoding='utf-8').read()
    shared_files = [p for p in sorted(glob.glob(rel('data', 'scripts', '*.inc')))
                    if not re.search(r'(_frlg|debug|cable_club|gift_)\w*\.inc$', p)]
    shared_texts = {p: open(p, encoding='utf-8').read() for p in shared_files}
    marts = mart_lists(list(script_texts.values()) + list(shared_texts.values()))
    mart_badges = mart_badge_requirements()
    trades = {}
    trade_h = read('src', 'data', 'trade.h')
    for key, body in re.findall(r'\[(INGAME_TRADE_\w+)\]\s*=\s*\{(.*?)\n\s*\},', trade_h, re.S):
        sp = re.search(r'\.species\s*=\s*(SPECIES_\w+)', body)
        req = re.search(r'\.requestedSpecies\s*=\s*(SPECIES_\w+)', body)
        trades[key] = (canon(sp.group(1)) if sp else None, canon(req.group(1)) if req else None)

    def apply_event(mid, cmd, args):
        a0 = args[0] if args else ''
        if cmd in ('giveitem', 'finditem', 'giveitem_msg'):
            item = a0 if cmd != 'giveitem_msg' else next((a for a in args if a.startswith('ITEM_')), '')
            if item.startswith('ITEM_'):
                add_item(mid, item, 'found' if cmd == 'finditem' else 'gift')
        elif cmd == 'pokemart':
            for it in marts.get(a0, []):
                if it.startswith('ITEM_'):
                    n = mart_badges.get(it, 0)
                    if it == 'ITEM_REVIVE' and mid == 'MAP_LAVARIDGE_TOWN_MART':
                        n = 0  # Lavaridge Town's special (ShopCriteria_BadgeCount)
                    add_item(mid, it, 'shop', f"{n} badge{'s' if n > 1 else ''}" if n else '')
        elif cmd == 'givemon' and a0.startswith('SPECIES_'):
            add_mon(mid, a0, 'gift', f'Lv. {args[1]}' if len(args) > 1 and args[1].isdigit() else '')
        elif cmd == 'giveegg' and a0.startswith('SPECIES_'):
            add_mon(mid, a0, 'egg')
        elif cmd in ('setwildbattle', 'seteventmon') and a0.startswith('SPECIES_'):
            add_mon(mid, a0, 'static', f'Lv. {args[1]}' if len(args) > 1 and args[1].isdigit() else '')
        elif cmd == 'ingame_trade' and a0 in trades:
            got, req = trades[a0]
            if got:
                note = f"for {species[req]['name']}" if req in species else ''
                add_mon(mid, got, 'trade', note)

    for mid, text in script_texts.items():
        # In split maps, a script goes to the part of the object or sign that runs it.
        label_y = {e.get('script'): e.get('y') for k in ('object_events', 'bg_events')
                   for e in maps[mid]['json'].get(k, [])} if mid in SPLIT_MAPS else {}
        for label, cmd, args in script_events(text):
            apply_event(part(mid, label_y.get(label)), cmd, args)

    # Shared scripts: attribute each command to the maps that reference its label.
    all_map_text = {mid: script_texts.get(mid, '') + json.dumps(mp['json']) for mid, mp in maps.items()}
    unplaced = []
    def label_bodies(text):
        bodies, cur = {}, None
        for l in text.split('\n'):
            m = LABEL_RE.match(l.split('@')[0].strip())
            if m:
                cur = m.group(1)
                bodies[cur] = ''
            elif cur:
                bodies[cur] += l + '\n'
        return bodies

    def maps_referencing(label):
        return [mid for mid, t in all_map_text.items() if re.search(r'\b' + re.escape(label) + r'\b', t)]

    for p, text in shared_texts.items():
        bodies = label_bodies(text)
        for label, cmd, args in script_events(text):
            if label is None:
                continue
            # Follow callers inside the shared file up to three levels until a map references one.
            frontier, seen, targets = [label], {label}, []
            for _ in range(4):
                for lab in frontier:
                    targets += maps_referencing(lab)
                if targets:
                    break
                frontier = [c for c, b in bodies.items() if c not in seen
                            and any(re.search(r'\b' + re.escape(f) + r'\b', b) for f in frontier)]
                seen.update(frontier)
            if cmd == 'pokemart' or label in ('Common_EventScript_FindItem',):
                continue
            if targets:
                for mid in sorted(set(targets)):
                    apply_event(mid, cmd, args)
            elif any(x.startswith(('ITEM_', 'SPECIES_')) for x in args):
                unplaced.append(f'{os.path.basename(p)}: {label}: {cmd} {", ".join(args)}')

    # Trainers: battles started in map scripts, placed at the object (or
    # trigger) whose script reaches the battle through goto/call.
    learnsets = {}
    for name, body in re.findall(r'static const struct LevelUpMove (\w+)\[\]\s*=\s*\{(.*?)\};', poke_i, re.S):
        learnsets[name] = [(int(lv), mv) for mv, lv in re.findall(r'\.move\s*=\s*(MOVE_\w+),\s*\.level\s*=\s*(\d+)', body)]
    parties = load_parties(read('src', 'data', 'trainers.party'))
    rematch = {}
    for row in re.findall(r'REMATCH\(([^)]*)\)', read('src', 'battle_setup.c')):
        ts = [x.strip() for x in row.split(',')]
        if len(ts) == 6 and all(t.startswith('TRAINER_') for t in ts[:5]):
            rematch[ts[0]] = [t for t in ts[1:5] if t != 'TRAINER_NONE']

    def team(tid):
        p = parties.get(tid)
        if not p:
            warnings.append(f'trainer {tid} not found in trainers.party')
            return None
        mons = []
        for mon in p['mons']:
            e = {k: v for k, v in mon.items() if k != 'species'}
            sp = canon(mon['species'])
            if sp not in species:
                # A base name such as Castform stands for its first form (SPECIES_CASTFORM_NORMAL).
                sp = next((k for k in species if k.startswith(sp + '_')), sp)
            if sp in species:
                e['species'] = sp
            else:
                warnings.append(f'{tid}: species {mon["name"]} not matched')
            lv = int(mon.get('level', '100'))
            if not mon['moves'] and sp in species:
                ls = learnsets.get(species[sp]['learnset'] or '', [])
                e['moves'] = [move_names.get(mv, mv) for mv in default_moves(ls, lv)]
                e['default_moves'] = True
            mons.append(e)
        return {'id': tid, 'name': p['name'], 'class': p['class'], 'double': p['double'],
                'ai': p['ai'], 'items': p['items'], 'mons': mons}

    trainer_maps = defaultdict(list)
    placed_trainers = set()
    for mid, text in script_texts.items():
        battles, jumps = script_trainers(text)
        if not battles:
            continue
        m = maps[mid]['json']
        entries = []
        for o in m.get('object_events', []):
            entries.append((o.get('script'), {'x': o.get('x'), 'y': o.get('y'), 'kind': 'object',
                                              'sight': o.get('trainer_sight_or_berry_tree_id') if o.get('trainer_type', 'TRAINER_TYPE_NONE') != 'TRAINER_TYPE_NONE' else None,
                                              'gfx': o.get('graphics_id', '')}))
        for c in m.get('coord_events', []):
            entries.append((c.get('script'), {'x': c.get('x'), 'y': c.get('y'), 'kind': 'trigger'}))
        found = {}
        for label, at in entries:
            frontier, seen = [label], {label}
            for _ in range(5):
                nxt = []
                for lab in frontier:
                    for t in battles.get(lab, []):
                        found.setdefault(t, [])
                        if at not in found[t]:
                            found[t].append(at)
                    nxt += [j for j in jumps.get(lab, ()) if j not in seen]
                seen.update(nxt)
                frontier = nxt
        for lab, ts in battles.items():
            for t in ts:
                found.setdefault(t, [])
        for t, ats in found.items():
            tm = team(t)
            if not tm:
                continue
            tm['at'] = ats
            tm['rematches'] = [x for x in (team(r) for r in rematch.get(t, [])) if x]
            trainer_maps[part(mid, ats[0]['y'] if ats else None)].append(tm)
            placed_trainers.add(t)

    # Wild encounters.
    wild = json.loads(read('src', 'data', 'wild_encounters.json'))
    group = next(g for g in wild['wild_encounter_groups'] if g['label'] == 'gWildMonHeaders')
    rates = {f['type']: f for f in group['fields']}
    rod_chances = fishing_rod_group_chances()
    for enc in group['encounters']:
        mid = enc['map']
        if mid not in maps:
            continue
        # Encounters use two periods (see GetEncounterPeriod in src/wild_encounter.c):
        # tables without a time suffix, or with _Morning/_Day, are the day tables.
        label = enc.get('base_label', '')
        night = re.search(r'_(Evening|Night)$', label) is not None
        if mid in SPLIT_MAPS and SPLIT_MAPS[mid]['suffix'] in label:
            mid = SPLIT_MAPS[mid]['id']
        notes = 'night' if night else ''
        for kind in ('land_mons', 'water_mons', 'rock_smash_mons', 'fishing_mons', 'honey_mons'):
            if kind not in enc:
                continue
            mons = enc[kind]['mons']
            r = rates[kind]['encounter_rates']
            groups = rates[kind].get('groups') or {kind.replace('_mons', ''): list(range(len(mons)))}
            for gname, idxs in groups.items():
                table = {}
                for i in idxs:
                    if i >= len(mons):
                        continue
                    mon = mons[i]
                    sp = canon(mon['species'])
                    t = table.setdefault(sp, {'species': sp, 'min': mon['min_level'], 'max': mon['max_level'], 'rate': 0})
                    t['min'] = min(t['min'], mon['min_level'])
                    t['max'] = max(t['max'], mon['max_level'])
                    t['rate'] += r[i]
                method = {'land': 'grass', 'water': 'surf', 'rock_smash': 'rock smash', 'honey': 'honey tree',
                          'old_rod': 'old rod', 'good_rod': 'good rod', 'super_rod': 'super rod'}.get(gname, gname)
                if notes:
                    method += f' ({notes})'
                map_sources[mid]['wild'][method] = sorted(table.values(), key=lambda t: -t['rate'])
            if kind == 'fishing_mons':
                # Breezy Emerald: one Fishing Rod; each level mixes the unlocked slot groups
                group_tables = {g: map_sources[mid]['wild'].pop(
                    {'old_rod': 'old rod', 'good_rod': 'good rod', 'super_rod': 'super rod'}[g] + (f' ({notes})' if notes else ''), [])
                    for g in groups}
                for level, chances in sorted(rod_chances.items()):
                    table = {}
                    for g, pct in chances.items():
                        for t in group_tables.get(g, []) if pct else []:
                            c = table.setdefault(t['species'], {'species': t['species'], 'min': t['min'], 'max': t['max'], 'rate': 0})
                            c['min'] = min(c['min'], t['min'])
                            c['max'] = max(c['max'], t['max'])
                            c['rate'] += t['rate'] * pct / 100
                    for c in table.values():
                        c['rate'] = round(c['rate'], 1)
                        if c['rate'] == int(c['rate']):
                            c['rate'] = int(c['rate'])
                    method = f'fishing rod (level {level}' + (f', {notes})' if notes else ')')
                    map_sources[mid]['wild'][method] = sorted(table.values(), key=lambda t: -t['rate'])

    # ------------------------------------------------------- global sources
    globals_ = {'items': [], 'mons': []}
    src = read('src', 'battle_script_commands.c')
    pick = src[src.index('sPickupTable[]'):]
    pick = pick[:pick.index('};')]
    for it in re.findall(r'\{\s*(ITEM_\w+)\s*,', pick):
        if canon_item(it):
            globals_['items'].append({'item': canon_item(it), 'how': 'pickup', 'note': 'Pickup ability'})
    ex = read('src', 'data', 'battle_frontier', 'battle_frontier_exchange_corner.h')
    for it in sorted(set(ITEM_RE.findall(ex))):
        if it != 'ITEM_LIST_END' and canon_item(it):
            globals_['items'].append({'item': canon_item(it), 'how': 'frontier', 'note': 'Battle Frontier exchange'})
    for sp in re.findall(r'TryAddRoamer\((SPECIES_\w+)', read('src', 'roamer.c')):
        if sp in species:
            globals_['mons'].append({'species': sp, 'how': 'roaming', 'note': 'Roams Hoenn routes'})

    # Wild held items: only for species that appear in the wild.
    wild_species = {t['species'] for s in map_sources.values() for tab in s['wild'].values() for t in tab}
    for sp in sorted(wild_species):
        if sp in species:
            for it in species[sp]['items']:
                if canon_item(it):
                    globals_['items'].append({'item': canon_item(it), 'how': 'wild held', 'note': f"held by wild {species[sp]['name']}"})

    # ------------------------------------------------------------ locations
    locations = {}
    for mid, mp in maps.items():
        sec = loc_of_map[mid]
        s = map_sources.get(mid)
        loc = locations.setdefault(sec, {
            'id': sec,
            'name': nice_name(sections[sec]['name']) if sections.get(sec, {}).get('name') else nice_name(sec.replace('MAPSEC_', '')),
            'cells': cells.get(sec) or ([[x, y] for x in range(sections[sec]['x'], sections[sec]['x'] + sections[sec].get('width', 0))
                                         for y in range(sections[sec]['y'], sections[sec]['y'] + sections[sec].get('height', 0))]
                                        if sections.get(sec, {}).get('width') else []),
            'grid': bool(cells.get(sec)),
            'marker': not cells.get(sec) or sec in MARKED_CELLS,
            'maps': [],
        })
        trs = sorted(trainer_maps.get(mid, []), key=lambda t: (t['at'][0]['y'] if t['at'] else 999, t['at'][0]['x'] if t['at'] else 999, t['id']))
        if (s and (s['wild'] or s['items'] or s['mons'])) or trs:
            s = s or {'wild': {}, 'items': [], 'mons': []}
            loc['maps'].append({'id': mid, 'name': nice_name(mp['name']), 'wild': s['wild'], 'items': s['items'],
                                'mons': s['mons'], 'trainers': trs})
    for loc in locations.values():
        n = loc['name'].upper()
        loc['kind'] = 'city' if n.endswith(('TOWN', 'CITY')) else 'route' if n.startswith('ROUTE') else 'place'
        loc['maps'].sort(key=lambda m: m['name'])

    # ------------------------------------------------- availability summary
    mon_where = defaultdict(list)
    for loc in locations.values():
        for m in loc['maps']:
            for method, tab in m['wild'].items():
                for t in tab:
                    mon_where[dex_of.get(t['species'])].append({'loc': loc['id'], 'map': m['name'], 'how': method})
            for e in m['mons']:
                mon_where[dex_of.get(e['species'])].append({'loc': loc['id'], 'map': m['name'], 'how': e['how']})
    for e in globals_['mons']:
        mon_where[dex_of.get(e['species'])].append({'loc': None, 'map': e['note'], 'how': e['how']})

    status = {d: 'direct' for d in mon_where if d}
    evo_edges = [(dex_of[a], dex_of[t]) for a, sp in species.items() for _, _, t in sp['evos'] if t in dex_of]
    changed = True
    while changed:
        changed = False
        for a, b in evo_edges:
            if a in status and b not in status:
                status[b] = 'evolution'
                changed = True
            if b in status and a not in status:
                status[a] = 'breeding'
                changed = True

    # Evolution line of each dex number, named after its base stage.
    parent = {}

    def root(d):
        while d in parent:
            d = parent[d]
        return d

    for a, b in evo_edges:
        if root(a) != root(b):
            parent[root(b)] = root(a)
    evolved = {b for a, b in evo_edges if a != b}
    line_base = {}
    for d in sorted(by_dex):
        if d not in evolved:
            line_base.setdefault(root(d), d)
    line_of = {d: line_base.get(root(d), d) for d in by_dex}

    special = {sp['dex'] for sp in species.values() if sp['special']}

    def category(d):
        if line_of[d] in STARTERS:
            return 'starter'
        if line_of[d] in FOSSILS:
            return 'fossil'
        return 'legendary' if d in special else None

    item_where = defaultdict(list)
    for loc in locations.values():
        for m in loc['maps']:
            for e in m['items']:
                item_where[e['item']].append({'loc': loc['id'], 'map': m['name'], 'how': e['how']})
    for e in globals_['items']:
        item_where[e['item']].append({'loc': None, 'map': e['note'], 'how': e['how']})

    # ---------------------------------------------------------------- icons
    dex_list = [by_dex[d] for d in sorted(by_dex)]
    build_icon_atlas(dex_list, 32, os.path.join(OUT, 'pokemon_icons.png'), mon_icon)
    item_list = sorted(items.values(), key=lambda i: i['num'])
    build_icon_atlas(item_list, 24, os.path.join(OUT, 'item_icons.png'), item_icon)
    item_icon_idx = {it['id']: n for n, it in enumerate(item_list)}

    # Region map, rendered from the game's tiles and tilemap.
    tiles = Image.open(rel('graphics', 'pokenav', 'region_map', 'map.png'))
    tmap = open(rel('graphics', 'pokenav', 'region_map', 'map.bin'), 'rb').read()
    bg = Image.new('P', (512, 512))
    bg.putpalette(tiles.getpalette())
    tpr = tiles.size[0] // 8
    for i, b in enumerate(tmap):
        tx, ty = (b % tpr) * 8, (b // tpr) * 8
        bg.paste(tiles.crop((tx, ty, tx + 8, ty + 8)), ((i % 64) * 8, (i // 64) * 8))
    bg.crop((0, 0, 240, 160)).convert('RGB').resize((240 * MAP_SCALE, 160 * MAP_SCALE), Image.NEAREST).save(os.path.join(OUT, 'map.png'))

    # ----------------------------------------------------------------- data
    commit = subprocess.run(['git', 'log', '-1', '--format=%h %cs %s'], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    dirty = bool(subprocess.run(['git', 'status', '--porcelain', '--untracked-files=no'], cwd=ROOT,
                                capture_output=True, text=True).stdout.strip())
    tms = tm_list(items, move_names, move_types)
    tm_ids = {t['id'] for t in tms}
    data = {
        'generated': {'commit': commit, 'dirty': dirty,
                      'at': datetime.now(timezone.utc).strftime('%Y-%m-%d %H:%M UTC')},
        'map': {'scale': MAP_SCALE, 'cell': 8, 'origin': MAP_ORIGIN, 'size': [240, 160]},
        'species': {sp['id']: {'name': sp['name'], 'dex': sp['dex']} for sp in species.values()},
        'pokedex': [{'dex': sp['dex'], 'id': sp['id'], 'name': sp['name'], 'icon': n,
                     'line': line_of[sp['dex']],
                     'category': category(sp['dex']),
                     'status': status.get(sp['dex'], 'missing'), 'where': mon_where.get(sp['dex'], [])}
                    for n, sp in enumerate(dex_list)],
        'items': [{'id': it['id'], 'name': it['name'] or it['id'], 'pocket': it['pocket'].title().replace('_', ' '),
                   'icon': item_icon_idx[it['id']], 'where': item_where.get(it['id'], [])}
                  for it in item_list if it['id'] not in tm_ids and it['id'] not in ('ITEM_NONE',)],
        'tms': [dict(t, icon=item_icon_idx.get(t['id']), where=item_where.get(t['id'], [])) for t in tms],
        'item_names': {it['id']: it['name'] or it['id'] for it in item_list},
        'item_icons': item_icon_idx,
        'mon_icons': {sp['id']: n for n, sp in enumerate(dex_list)},
        'locations': sorted(locations.values(), key=lambda l: (l['kind'] != 'city', l['kind'] != 'route', l['name'])),
        'globals': globals_,
        'unplaced': unplaced,
    }
    # Forms map to their base species icon.
    for sp in species.values():
        data['mon_icons'].setdefault(sp['id'], data['mon_icons'].get(by_dex.get(sp['dex'], {}).get('id')))
    with open(os.path.join(OUT, 'data.json'), 'w', encoding='utf-8') as f:
        json.dump(data, f, ensure_ascii=False, separators=(',', ':'))
    shutil.copy(os.path.join(HERE, 'index.html'), os.path.join(OUT, 'index.html'))

    have = sum(1 for p in data['pokedex'] if p['status'] != 'missing')
    print(f"Pokémon: {have}/{len(data['pokedex'])} obtainable")
    print(f"TMs/HMs: {sum(1 for t in data['tms'] if t['where'])}/{len(data['tms'])} with a source")
    print(f"Items:   {sum(1 for i in data['items'] if i['where'])}/{len(data['items'])} with a source")
    print(f"Trainers: {len(placed_trainers)} placed in map scripts")
    print(f"Locations: {len(data['locations'])}, unplaced shared-script sources: {len(unplaced)}")
    for w in warnings[:20]:
        print('warning:', w, file=sys.stderr)
    if len(warnings) > 20:
        print(f'warning: ... {len(warnings) - 20} more', file=sys.stderr)
    print('Output:', os.path.relpath(OUT, ROOT))


if __name__ == '__main__':
    main()
