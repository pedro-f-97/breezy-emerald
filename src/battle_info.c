#include "global.h"
#include "battle_info.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "battle_gimmick.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "bg.h"
#include "breezy_ui.h"
#include "data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "line_break.h"
#include "palette.h"
#include "party_menu.h"
#include "item.h"
#include "frontier_util.h"
#include "link.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "decompress.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "config/battle_info.h"
#include "constants/battle_info.h"
#include "constants/battle.h"
#include "constants/party_menu.h"
#include "constants/abilities.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/pokemon.h"

#define EMERALD_BG           1
#define EMERALD_BG_PAL       14
#define PAGE_PAL             15

// Colors that replace the last ones of the page palette
#define COLOR_GENDER         MENU_COLOR_DIMMED
#define COLOR_STAT_DROP      MENU_COLOR_INACTIVE_SHADOW

// Overview, in pixels of the page window
#define CARD_WIDTH           100
#define CARD_HEIGHT          51
#define CARD_STRIP_HEIGHT    15 // the last row is the line under it
#define CARD_LEFT_X          14
#define CARD_CENTER_X        70
#define CARD_RIGHT_X         126
#define CARD_OPPONENT_Y      16
#define CARD_PLAYER_Y        72

// Detail
#define STAT_ROW_COUNT       7
#define STAT_ROW_HEIGHT      10
#define STAT_ROWS_Y          67
#define EFFECTS_X            137
#define EFFECTS_WIDTH        98
#define EFFECTS_TOP          21
#define EFFECTS_BOTTOM       140
#define EFFECT_ROW_HEIGHT    16
#define EFFECT_MAX_LINES     8

#define HP_BAR_SEGMENTS      6
#define HP_BAR_TILES         (HP_BAR_SEGMENTS + 2)
#define HP_BAR_WIDTH         (HP_BAR_TILES * TILE_WIDTH)

struct BattleInfo
{
    u8 label;
    u8 durationRemaining;
    u8 baseTotalDuration;
    u8 stackCount:4;
    u8 setterSide:2;
    u8 durationKnown:1;
    u8 padding:1;
};

struct BattlerSprites
{
    u8 monIcon;
    u8 status;
    u8 gimmick;
    u8 hpBar;
};

struct BattleInfoMenuData
{
    u8 menuState;
    u8 page;
    u8 selectedCard;
    struct BattlerSprites sprites[MAX_BATTLERS_COUNT]; // the detail page uses the first one
    u8 typeIconSpriteIds[2];
    struct BattleInfo activeEffects[B_INFO_DETAIL_MAX_ACTIVE_EFFECTS];
    u8 activeEffectsCount;
    u8 effectsCursor;
    u8 effectsScroll;
    u16 bg0Tilemap[BG_SCREEN_SIZE / sizeof(u16)];
};

struct EffectDescription
{
    u8 text[512];
    u8 font;
    u8 lineSpacing;
    u8 height;
};

static EWRAM_DATA struct BattleInfoMenuData *sData = NULL;

static void CB2_BattleInfoMenu(void);
static void Task_BattleInfoLoadPage(u8 taskId);
static void Task_BattleMenuStatus_HandleInput(u8 taskId);
static void BattleInfoVBlankCB(void);
static void BattleInfoMainCB(void);
static void BattleInfoInitBgs(void);
static void BattleInfoInit(void);
static void Overview_Draw(void);
static void Detail_Draw(void);
static void Detail_DrawEffects(void);
static void DestroyPageSprites(void);
static u32 GetCardCount(void);
static bool32 CanViewCard(u32 slot);
static enum BattlerId GetSelectedBattler(void);
static enum BattlerId GetBattlerFromSlot(u32 slot);
static void TryAddActiveWeather(enum BattleInfoLabels label, enum BattleSide side);
static void TryAddActiveTerrain(enum BattleInfoLabels label, enum BattleSide side);
static void TryAddActiveScreen(enum BattleInfoLabels label, u32 sideStatus, u32 remaining, u32 extendedTotal, enum BattleSide side);
static bool32 ShouldShowIncreasedDuration(enum BattleSide side);
struct DisplayTimer
{
    s8 baseTotal;
    s8 extendedTotal;
    s8 remaining;
};
static void SetRemainingDuration(struct DisplayTimer *timer);
static void TryAddActiveFieldStatus(enum BattleInfoLabels label, u32 fieldStatus, u32 timer, u32 totalTimer, enum BattleSide side);
static void TryAddActiveSideStatus(enum BattleInfoLabels label, u32 sideStatus, u32 timer, u32 totalTimer, enum BattleSide side);
static void TryAddActiveStatus(enum BattleInfoLabels label, u32 timerOrFlag, enum BattleSide side);
static void TryAddActiveStatusTimer(enum BattleInfoLabels label, u32 remaining, u32 baseTotal, enum BattleSide side);
static void TryAddActiveStatusInternal(enum BattleInfoLabels label, u32 timerOrFlag, u32 baseTotal, enum BattleSide side, bool32 isTimer);
static enum BattleInfoLabels GetStatusEffectFromWeather(void);
static enum BattleInfoLabels GetStatusEffectFromTerrain(void);
static enum BattleInfoLabels GetInfoFromSemiInvulnerableState(u32 semiInvulnerable);
static void TryAddActiveDamageNonTypes(enum BattleSide side);
static void TryAddActiveThirdType(enum BattlerId battler, enum BattleSide side);

static const u8 *const sStatLabels[STAT_ROW_COUNT] =
{
    COMPOUND_STRING("Attack"),
    COMPOUND_STRING("Defense"),
    COMPOUND_STRING("Sp. Atk"),
    COMPOUND_STRING("Sp. Def"),
    COMPOUND_STRING("Speed"),
    COMPOUND_STRING("Accuracy"),
    COMPOUND_STRING("Evasion"),
};

static const enum Stat sStatIds[STAT_ROW_COUNT] =
{
    STAT_ATK,
    STAT_DEF,
    STAT_SPATK,
    STAT_SPDEF,
    STAT_SPEED,
    STAT_ACC,
    STAT_EVASION,
};

struct BattleInfoEffectData
{
    const u8 *name;
    const u8 *description;
};

static const struct BattleInfoEffectData sBattleInfoEffects[INFO_COUNT] =
{
    [INFO_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Harsh Sunlight"),
        COMPOUND_STRING("Boosts the damage dealt by Fire-type moves by 50% and halves the damage dealt by Water-type moves.")
    },
    [INFO_RAIN] =
    {
        COMPOUND_STRING("Rain"),
        COMPOUND_STRING("Boosts the damage dealt by Water-type moves by 50% and halves the damage dealt by Fire-type moves.")
    },
    [INFO_SANDSTORM] =
    {
        COMPOUND_STRING("Sandstorm"),
        COMPOUND_STRING("Pokémon that are not Rock, Ground, or Steel types take damage equal to 1/16 of their max HP at the end of every turn. Boosts the Sp. Def stats of Rock-type Pokémon by 50%.")
    },
    [INFO_SNOW] =
    {
        COMPOUND_STRING("Snow"),
        COMPOUND_STRING("Boosts the Defense stats of Ice-type Pokémon by 50%.")
    },
    [INFO_ELECTRIC_TERRAIN] =
    {
        COMPOUND_STRING("Electric Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Electric-type moves boosted by 30% and they cannot fall asleep.")
    },
    [INFO_GRASSY_TERRAIN] =
    {
        COMPOUND_STRING("Grassy Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Grass-type moves boosted by 30% and they have 1/16 of their max HP restored at the end of every turn.")
    },
    [INFO_MISTY_TERRAIN] =
    {
        COMPOUND_STRING("Misty Terrain"),
        COMPOUND_STRING("Halves the damage dealt by Dragon-type moves used against Pokémon on the ground. Pokémon on the ground are also immune to status conditions and cannot become confused.")
    },
    [INFO_TRICK_ROOM] =
    {
        COMPOUND_STRING("Trick Room"),
        COMPOUND_STRING("Pokémon with lower Speed stats move first.")
    },
    [INFO_MAGIC_ROOM] =
    {
        COMPOUND_STRING("Magic Room"),
        COMPOUND_STRING("Most held items do not work.")
    },
    [INFO_WONDER_ROOM] =
    {
        COMPOUND_STRING("Wonder Room"),
        COMPOUND_STRING("Pokémon's Defense and Sp. Def stats are swapped.")
    },
    [INFO_CRITICAL_HIT_BOOST] =
    {
        COMPOUND_STRING("Critical Hit Boost"),
        COMPOUND_STRING("The Pokémon's attacks are more likely to be critical hits.")
    },
    [INFO_CONFUSION] =
    {
        COMPOUND_STRING("Confused"),
        COMPOUND_STRING("For 1-4 turns, the Pokémon has a 1-in-3 chance of hurting itself.")
    },
    [INFO_INFATUATION] =
    {
        COMPOUND_STRING("Infatuation"),
        COMPOUND_STRING("The Pokémon has a 50% chance of being unable to use its moves while the Pokémon that gave it the Infatuated status is on the field.")
    },
    [INFO_NIGHTMARE] =
    {
        COMPOUND_STRING("Nightmare"),
        COMPOUND_STRING("The Pokémon will lose HP each turn as long as it is sleeping.")
    },
    [INFO_DROWSY] =
    {
        COMPOUND_STRING("Drowsy"),
        COMPOUND_STRING("The Pokémon will fall asleep at the end of the next turn after becoming drowsy.")
    },
    [INFO_ENCORE] =
    {
        COMPOUND_STRING("Encore"),
        COMPOUND_STRING("The Pokémon can only use {STR_VAR_1}.")
    },
    [INFO_NO_ABILITY] =
    {
        COMPOUND_STRING("No Ability"),
        COMPOUND_STRING("The Pokémon's Ability loses its effect.")
    },
    [INFO_TORMENT] =
    {
        COMPOUND_STRING("Unable to Repeat"),
        COMPOUND_STRING("The Pokémon cannot use the same move twice in a row.")
    },
    [INFO_TAILWIND] =
    {
        COMPOUND_STRING("Tailwind"),
        COMPOUND_STRING("Doubles the Pokémon's Speed stat.")
    },
    [INFO_LUCKY_CHANT] =
    {
        COMPOUND_STRING("Lucky Chant"),
        COMPOUND_STRING("The opponent's moves won't result in a critical hit.")
    },
    [INFO_GRUDGE] =
    {
        COMPOUND_STRING("Grudge"),
        COMPOUND_STRING("If the Pokémon faints as a result of a move, the PP of that move will be reduced to 0.")
    },
    [INFO_HEALING_PREVENTED] =
    {
        COMPOUND_STRING("Healing Prevented"),
        COMPOUND_STRING("The Pokémon is unable to restore HP through moves, Abilities, or held items.")
    },
    [INFO_IDENTIFIED] =
    {
        COMPOUND_STRING("-"),
        COMPOUND_STRING("The Pokémon will be hit by certain moves that usually wouldn't affect it. If the Pokémon's evasiveness has been boosted, the benefits will be ignored when it is attacked.")
    },
    [INFO_MOVE_DISABLED] =
    {
        COMPOUND_STRING("Move Disabled"),
        COMPOUND_STRING("{STR_VAR_1} cannot be used.")
    },
    [INFO_CANT_ESCAPE] =
    {
        COMPOUND_STRING("Can't Escape"),
        COMPOUND_STRING("The Pokémon cannot be switched out of battle.")
    },
    [INFO_LOCK_ON] =
    {
        COMPOUND_STRING("Lock-On"),
        COMPOUND_STRING("On the next turn after gaining the Locked On status, the Pokémon's move will not miss if targeting the Pokémon that was locked onto.")
    },
    [INFO_EMBARGO] =
    {
        COMPOUND_STRING("Embargo"),
        COMPOUND_STRING("The Pokémon cannot use its held item and no items can be used on it.")
    },
    [INFO_CHARGE] =
    {
        COMPOUND_STRING("Electric Boost"),
        COMPOUND_STRING("The power of the next Electric-type move used by the Pokémon will be doubled.")
    },
    [INFO_GRAVITY] =
    {
        COMPOUND_STRING("Gravity"),
        COMPOUND_STRING("Boosts the accuracy of moves by 67%. Pokémon such as Flying types or ones with the Levitate Ability become grounded. Moves that involve flying or leaping cannot be used.")
    },
    [INFO_MIST] =
    {
        COMPOUND_STRING("Mist"),
        COMPOUND_STRING("The Pokémon's stats won't be lowered.")
    },
    [INFO_SAFEGUARD] =
    {
        COMPOUND_STRING("Safeguard"),
        COMPOUND_STRING("The Pokémon is immune to status conditions and cannot become confused.")
    },
    [INFO_STEALTH_ROCK] =
    {
        COMPOUND_STRING("Stealth Rock"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage differs depending on the Pokémon's type matchup with the Rock type.")
    },
    [INFO_STOCKPILING] =
    {
        COMPOUND_STRING("Stockpiling"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def stats are boosted by 1 stage for each time it has used Stockpile.")
    },
    [INFO_TAUNT] =
    {
        COMPOUND_STRING("Taunted"),
        COMPOUND_STRING("The Pokémon can use only attacks.")
    },
    [INFO_TELEKINESIS] =
    {
        COMPOUND_STRING("Telekinesis"),
        COMPOUND_STRING("Moves used against the Pokémon will hit without fail, except for one-hit KO moves. Also, Ground-type moves won't hit the Pokémon.")
    },
    [INFO_MAGNET_RISE] =
    {
        COMPOUND_STRING("Magnet Rise"),
        COMPOUND_STRING("The Pokémon floats off the ground, making it immune to Ground-type moves, as well as the Spikes, Toxic Spikes, and Sticky Web statuses.")
    },
    [INFO_TOXIC_SPIKES] =
    {
        COMPOUND_STRING("Toxic Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will be poisoned or, if 2 layers of Toxic Spikes are set, badly poisoned. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_MUD_SPORT] =
    {
        COMPOUND_STRING("Mud Sport"),
        COMPOUND_STRING("The power of Electric-type moves will be halved.")
    },
    [INFO_WISH] =
    {
        COMPOUND_STRING("Wish"),
        COMPOUND_STRING("At the end of the next turn after the Wish status is activated, the HP of the Pokémon in the affected spot will be restored by 1/2 of the max HP of the Pokémon that caused the status.")
    },
    [INFO_STICKY_WEB] =
    {
        COMPOUND_STRING("Sticky Web"),
        COMPOUND_STRING("Pokémon that switch into battle will have their Speed stats lowered by 1 stage. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_INGRAIN] =
    {
        COMPOUND_STRING("Ingrained"),
        COMPOUND_STRING("The Pokémon loses 1/4 of its max HP at the end of every turn.")
    },
    [INFO_CURSE] =
    {
        COMPOUND_STRING("Cursed"),
        COMPOUND_STRING("The Pokémon loses 1/4 of its max HP at the end of every turn.")
    },
    [INFO_TRICK_OR_TREAT] =
    {
        COMPOUND_STRING("Trick-or-Treating"),
        COMPOUND_STRING("The Pokémon gains the Ghost type.")
    },
    [INFO_LIGHT_SCREEN] =
    {
        COMPOUND_STRING("Light Screen"),
        COMPOUND_STRING("Halves the damage taken from special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_REFLECT] =
    {
        COMPOUND_STRING("Reflect"),
        COMPOUND_STRING("Halves the damage taken from physical moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_IMPRISON] =
    {
        COMPOUND_STRING("Sealing Off"),
        COMPOUND_STRING("Any moves known by the Pokémon that caused this status cannot be used by its opponents.")
    },
    [INFO_PERISHING] =
    {
        COMPOUND_STRING("Perishing"),
        COMPOUND_STRING("The Pokémon will faint 3 turns after gaining the Perishing status.")
    },
    [INFO_SPIKES] =
    {
        COMPOUND_STRING("Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage will increase if 2 layers of Spikes are set, and again if 3 layers are set. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_WATER_SPORT] =
    {
        COMPOUND_STRING("Water Sport"),
        COMPOUND_STRING("The power of Fire-type moves will be halved.")
    },
    [INFO_DESTINY_BOND] =
    {
        COMPOUND_STRING("Destiny Bound"),
        COMPOUND_STRING("If the Pokémon is knocked out by an opponent, that opponent will also be knocked out.")
    },
    [INFO_FORESTS_CURSE] =
    {
        COMPOUND_STRING("Forest's Curse"),
        COMPOUND_STRING("The Pokémon gains the Grass type.")
    },
    [INFO_LEECH_SEED] =
    {
        COMPOUND_STRING("Leech Seeded"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. Whichever Pokémon is in the spot of the Pokémon that caused the Leech Seeded status has its HP restored by the same amount.")
    },
    [INFO_BOUND] =
    {
        COMPOUND_STRING("Bound"),
        COMPOUND_STRING("For 4-5 turns, the Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. It cannot be switched out of battle.")
    },
    [INFO_BIDE] =
    {
        COMPOUND_STRING("Bide"),
        COMPOUND_STRING("The Pokémon endures attacks for two turns, then strikes back to inflict double the damage it has taken.")
    },
    [INFO_RAMPAGING] =
    {
        COMPOUND_STRING("Rampaging"),
        COMPOUND_STRING("For 2-3 turns, the Pokémon continues its attack and is unable to take any other actions. After that, it becomes confused.")
    },
    [INFO_BADLY_POISONED] =
    {
        COMPOUND_STRING("Badly Poisoned"),
        COMPOUND_STRING("The Pokémon takes increasing poison damage at the end of every turn, starting at 1/16 of the Pokémon's max HP, then 2/16, then 3/16, and so on. If the Pokémon switches out and reenters battle, the damage restarts at 1/16 of its max HP.")
    },
    [INFO_FUTURE_ATTACK] =
    {
        COMPOUND_STRING("Future Attack"),
        COMPOUND_STRING("The Pokémon in the targeted spot will take damage 2 turns after the Future Attack status is activated.")
    },
    [INFO_UPROAR] =
    {
        COMPOUND_STRING("Uproar"),
        COMPOUND_STRING("For 3 turns, the Pokémon continues its attack and is unable to take any other actions. During this time, no Pokémon on the field can fall asleep.")
    },
    [INFO_AQUA_RING] =
    {
        COMPOUND_STRING("Aqua Ring"),
        COMPOUND_STRING("The Pokémon has 1/16 of its max HP restored at the end of every turn.")
    },
    [INFO_AUTOTOMIZE] =
    {
        COMPOUND_STRING("Autotomize"),
        COMPOUND_STRING("The Pokémon's weight is reduced, and its Speed is sharply increased.")
    },
    [INFO_SMACK_DOWN] =
    {
        COMPOUND_STRING("Landed"),
        COMPOUND_STRING("The Pokémon is now grounded and can be affected by Ground-type moves.")
    },
    [INFO_FAIRY_LOCK] =
    {
        COMPOUND_STRING("Fairy Locked"),
        COMPOUND_STRING("No Pokémon on the field can be switched out of battle until the end of the next turn after the Fairy Locked status is activated.")
    },
    [INFO_RAINBOW] =
    {
        COMPOUND_STRING("Rainbow"),
        COMPOUND_STRING("The additional effects of moves are more likely to occur.")
    },
    [INFO_SWAMP] =
    {
        COMPOUND_STRING("Swamp"),
        COMPOUND_STRING("Speed is reduced by 75% in swampy conditions.")
    },
    [INFO_SEA_OF_FIRE] =
    {
        COMPOUND_STRING("Sea of Fire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn.")
    },
    [INFO_EXTREMELY_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Extremely Harsh Sunlight"),
        COMPOUND_STRING("Boosts the power of Fire-type moves and protects Pokémon from Water-type moves.")
    },
    [INFO_HEAVY_RAIN] =
    {
        COMPOUND_STRING("Heavy Rain"),
        COMPOUND_STRING("Boosts the power of Water-type moves and protects Pokémon from Fire-type moves.")
    },
    [INFO_STRONG_WINDS] =
    {
        COMPOUND_STRING("Strong Winds"),
        COMPOUND_STRING("The power of moves that are super effective against Flying-type Pokémon is decreased.")
    },
    [INFO_PSYCHIC_TERRAIN] =
    {
        COMPOUND_STRING("Psychic Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Psychic-type moves boosted by 30% and they are immune to priority moves.")
    },
    [INFO_THROAT_CHOP] =
    {
        COMPOUND_STRING("Throat Chopped"),
        COMPOUND_STRING("The Pokémon cannot use any sound-based moves for 2 turns.")
    },
    [INFO_AURORA_VEIL] =
    {
        COMPOUND_STRING("Aurora Veil"),
        COMPOUND_STRING("Halves the damage taken from physical and special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_LASER_FOCUS] =
    {
        COMPOUND_STRING("Laser Focus"),
        COMPOUND_STRING("The next move used will always result in a critical hit.")
    },
    [INFO_TAR_SHOT] =
    {
        COMPOUND_STRING("Tar Shot"),
        COMPOUND_STRING("The Pokémon has been made weaker to Fire-type moves.")
    },
    [INFO_OCTOLOCK] =
    {
        COMPOUND_STRING("Octolock"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def are both lowered with each passing turn.")
    },
    [INFO_WIDE_OPEN] =
    {
        COMPOUND_STRING("Wide Open"),
        COMPOUND_STRING("Opponents’ moves will not miss the Pokémon and will deal double damage.")
    },
    // G-Max effects
    [INFO_G_MAX_WILDFIRE] =
    {
        COMPOUND_STRING("G-Max Wildfire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_VOLCALITH] =
    {
        COMPOUND_STRING("G-Max Volcalith"),
        COMPOUND_STRING("Pokémon that are not Rock types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_STEELSURGE] =
    {
        COMPOUND_STRING("G-Max Steelsurge"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage.")
    },
    [INFO_G_MAX_VINE_LASH] =
    {
        COMPOUND_STRING("G-Max Vine Lash"),
        COMPOUND_STRING("Pokémon that are not Grass types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_CANNONADE] =
    {
        COMPOUND_STRING("G-Max Cannonade"),
        COMPOUND_STRING("Pokémon that are not Water types will take damage every turn for four turns.")
    },
    [INFO_FOG] =
    {
        COMPOUND_STRING("Fog"),
        COMPOUND_STRING("All moves are less accurate, apart from moves that are always sure to hit.")
    },
    [INFO_SALT_CURE] =
    {
        COMPOUND_STRING("Salt Cured"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/16 of its max HP at the end of every turn. If the Pokémon is a Steel type or Water type, it takes damage equal to 1/8 of its max HP instead.")
    },
    [INFO_SYRUPY] =
    {
        COMPOUND_STRING("Syrupy"),
        COMPOUND_STRING("The Pokémon's Speed stat is lowered by 1 stage at the end of every turn.")
    },
    [INFO_GOING_ALL_OUT] =
    {
        COMPOUND_STRING("Going All Out"),
        COMPOUND_STRING("The Pokémon's Attack and Sp. Atk are both boosted thanks to a Trainer's cheer.")
    },
    [INFO_HANGING_TOUGH] =
    {
        COMPOUND_STRING("Hanging Tough"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def are both boosted thanks to a Trainer's cheer.")
    },
    [INFO_BATTLE_STATE_112] =
    {
        COMPOUND_STRING("-"),
        COMPOUND_STRING("No description.")
    },
    [INFO_RECHARGING] =
    {
        COMPOUND_STRING("Recharging"),
        COMPOUND_STRING("The Pokémon cannot take any actions for 1 turn.")
    },
    [INFO_CHARGING] =
    {
        COMPOUND_STRING("Charging"),
        COMPOUND_STRING("The Pokémon spends 1 turn charging before using a move.")
    },
    [INFO_SKY_HIGH] =
    {
        COMPOUND_STRING("Sky-High"), // Fly, Bounce, Sky Drop
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, excluding moves such as Thunder, Hurricane, and Smack Down. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_SUBMERGED] =
    {
        COMPOUND_STRING("Submerged"), // Dive
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Surf and Whirlpool will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_UNDERGROUND] =
    {
        COMPOUND_STRING("Underground"), // Dig
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Earthquake will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_CONCEALED] =
    {
        COMPOUND_STRING("Concealed"), // Shadow Force, Phantom Force
        COMPOUND_STRING("The Pokémon cannot be hit by moves and is unaffected by the terrain.")
    },
    [INFO_MINIMIZED] =
    {
        COMPOUND_STRING("Minimized"),
        COMPOUND_STRING("Moves such as Supercell Slam, Body Slam, Dragon Rush, Flying Press, Heat Crash, and Heavy Slam will not miss the Pokémon and will deal double damage.")
    },
    [INFO_ATK_DEF_SWAPPED] =
    {
        COMPOUND_STRING("Atk/Def Swapped"), // Power Trick
        COMPOUND_STRING("The Pokémon's Attack and Defense stats are swapped.")
    },
    [INFO_FLASH_FIRE] =
    {
        COMPOUND_STRING("Flash Fire"),
        COMPOUND_STRING("Boosts the power of the Pokémon's Fire-type moves by 50%.")
    },
    [INFO_MICLE_BERRY] =
    {
        COMPOUND_STRING("Micle Berry"),
        COMPOUND_STRING("Boosts the accuracy of the Pokémon's next move by 20%.")
    },
};

static const struct OamData sOamData_BattleInfoHpBar =
{
    .shape = SPRITE_SHAPE(32x8),
    .size = SPRITE_SIZE(32x8),
};

static const struct Subsprite sBattleInfoHpBarSubsprites[] =
{
    {
        .x = -16,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
    },
    {
        .x = 16,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
    }
};

static const struct SubspriteTable sBattleInfoHpBarSubspriteTable[] =
{
    {ARRAY_COUNT(sBattleInfoHpBarSubsprites), sBattleInfoHpBarSubsprites}
};

static const struct SpritePalette sSpritePalette_BattleInfoHpBar =
{
    gBattleInterface_BallDisplayPal, B_INFO_HP_BAR_PAL_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBar =
{
    .paletteTag = B_INFO_HP_BAR_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBar,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_BattleInfoGimmick =
{
    .shape = SPRITE_SHAPE(8x16),
    .size = SPRITE_SIZE(8x16),
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoGimmick =
{
    .oam = &sOamData_BattleInfoGimmick,
    .callback = SpriteCallbackDummy,
};

static const struct BgTemplate sBattleInfoMenuBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    {
        .bg = EMERALD_BG,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 1,
    },
};

static const struct WindowTemplate sBattleInfoMenuWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(0, PAGE_PAL),
    [WIN_PAGE] = PAGE_WINDOW(0, PAGE_PAL),
    DUMMY_WIN_TEMPLATE
};

void CB2_BattleInfoFromBattle(void)
{
    sData = AllocZeroed(sizeof(struct BattleInfoMenuData));

    if (sData == NULL)
    {
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
        return;
    }

    SetMainCallback2(CB2_BattleInfoMenu);
}

static void CB2_BattleInfoMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        if (!MenuHelpers_IsLinkActive())
            ResetTasks();
        memset(sData->sprites, SPRITE_NONE, sizeof(sData->sprites));
        memset(sData->typeIconSpriteIds, SPRITE_NONE, sizeof(sData->typeIconSpriteIds));
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 2:
        BattleInfoInitBgs();
        gMain.state++;
        break;
    case 3:
        InitWindows(sBattleInfoMenuWindowTemplates);
        DeactivateAllTextPrinters();
        BattleInfoInit();
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 4:
        sData->menuState = B_INFO_STATE_HANDLE_INPUT;
        CreateTask(Task_BattleInfoLoadPage, 0);
        SetVBlankCallback(BattleInfoVBlankCB);
        SetMainCallback2(BattleInfoMainCB);
        gMain.state++;
        break;
    }
}

static void Task_BattleInfoLoadPage(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    switch (sData->menuState)
    {
    case B_INFO_STATE_ENTER_PAGE:
        DestroyPageSprites();
        if (sData->page == B_INFO_PAGE_DETAIL)
            Detail_Draw();
        else
            Overview_Draw();
        sData->menuState = B_INFO_STATE_HANDLE_INPUT;
        break;
    case B_INFO_STATE_EXIT:
        DestroyPageSprites();
        FreeMonIconPalettes();
        FreeAllWindowBuffers();
        FREE_AND_SET_NULL(sData);
        DestroyTask(taskId);
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
        break;
    case B_INFO_STATE_HANDLE_INPUT:
        gTasks[taskId].func = Task_BattleMenuStatus_HandleInput;
        break;
    }
}

static void BattleInfoVBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void BattleInfoMainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void BattleInfoInitBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    CpuFill32(0, (void *)VRAM, BG_VRAM_SIZE);

    InitBgsFromTemplates(0, sBattleInfoMenuBgTemplates, ARRAY_COUNT(sBattleInfoMenuBgTemplates));
    SetBgTilemapBuffer(0, sData->bg0Tilemap);
    ResetAllBgsCoordinates();
    LoadEmeraldBackground(EMERALD_BG, 0, EMERALD_BG_PAL);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(EMERALD_BG);
    ShowBg(0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void BattleInfoInit(void)
{
    LoadMonIconPalettes();
    LoadPartyMenuAilmentGfx();
    LoadSpritePalette(&sSpritePalette_BattleInfoHpBar);
    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal,      .tag = gSpriteTemplate_MoveTypes.paletteTag }, 13);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal + 16, .tag = B_INFO_MOVE_TYPES_PAL_TAG_1 }, 14);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal + 32, .tag = B_INFO_MOVE_TYPES_PAL_TAG_2 }, 15);
    LoadIndicatorSpritesGfx();

    while (sData->selectedCard < GetCardCount() - 1 && !CanViewCard(sData->selectedCard))
        sData->selectedCard++;

    PutWindowTilemap(WIN_BAR);
    PutWindowTilemap(WIN_PAGE);
    CopyBgTilemapBufferToVram(0);
    Overview_Draw();
}

static void DestroySpriteById(u8 *spriteId)
{
    if (*spriteId == SPRITE_NONE)
        return;
    DestroySprite(&gSprites[*spriteId]);
    *spriteId = SPRITE_NONE;
}

static void DestroyPageSprites(void)
{
    for (u32 i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattlerSprites *sprites = &sData->sprites[i];

        if (sprites->monIcon != SPRITE_NONE)
        {
            FreeAndDestroyMonIconSprite(&gSprites[sprites->monIcon]);
            sprites->monIcon = SPRITE_NONE;
        }
        DestroySpriteById(&sprites->status);
        DestroySpriteById(&sprites->gimmick);
        DestroySpriteById(&sprites->hpBar);
        FreeSpriteTilesByTag(B_INFO_GIMMICK_TILE_TAG + i);
        FreeSpriteTilesByTag(B_INFO_HP_BAR_TILE_TAG + i);
    }

    DestroySpriteById(&sData->typeIconSpriteIds[0]);
    DestroySpriteById(&sData->typeIconSpriteIds[1]);
}

static u32 GetBarGfxId(u32 hp, u32 maxHp)
{
    switch (GetHPBarLevel(hp, maxHp))
    {
    case HP_BAR_GREEN:
    case HP_BAR_FULL:
        return HEALTHBOX_GFX_HP_BAR_GREEN;
    case HP_BAR_YELLOW:
        return HEALTHBOX_GFX_HP_BAR_YELLOW;
    default:
        return HEALTHBOX_GFX_HP_BAR_RED;
    }
}

static u32 GetAilmentFromBattler(enum BattlerId battler)
{
    if (!IsBattlerAlive(battler))
        return AILMENT_FNT;
    return GetAilmentFromStatus(gBattleMons[battler].status1);
}

// The HP bar of the healthboxes, without its last column (see DrawHpBarEnd). x and y are pixels of the page window
static void CreateHpBar(u32 index, enum BattlerId battler, u32 x, u32 y)
{
    ALIGNED(4) u8 tiles[HP_BAR_TILES * TILE_SIZE_4BPP];
    u32 hp = gBattleMons[battler].hp;
    u32 maxHp = gBattleMons[battler].maxHP;
    u32 pixels = GetScaledHPFraction(hp, maxHp, HP_BAR_SEGMENTS * TILE_WIDTH);
    struct SpriteSheet sheet = {tiles, sizeof(tiles), B_INFO_HP_BAR_TILE_TAG + index};
    struct SpriteTemplate template = sSpriteTemplate_BattleInfoHpBar;

    if (pixels == 0 && hp > 0)
        pixels = 1;

    memcpy(tiles, gHealthboxElementsGfxTable[HEALTHBOX_GFX_HP_LABEL], 2 * TILE_SIZE_4BPP);
    for (u32 i = 0; i < HP_BAR_SEGMENTS; i++)
    {
        u32 segmentPixels = min(pixels, TILE_WIDTH);

        memcpy(&tiles[(2 + i) * TILE_SIZE_4BPP], gHealthboxElementsGfxTable[GetBarGfxId(hp, maxHp) + segmentPixels], TILE_SIZE_4BPP);
        pixels -= segmentPixels;
    }
    LoadSpriteSheet(&sheet);

    template.tileTag = sheet.tag;
    u32 spriteId = CreateSprite(&template, x + 16, y + PAGE_TOP, 0);
    if (spriteId != SPRITE_NONE)
        SetSubspriteTables(&gSprites[spriteId], sBattleInfoHpBarSubspriteTable);
    sData->sprites[index].hpBar = spriteId;
}

static void DrawHpBarEnd(u32 x, u32 y)
{
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_OUTLINE), x + HP_BAR_WIDTH, y + 2, 1, 5);
}

// The positions of these are the center of the sprite, in pixels of the page window
static void CreateIcon(u32 index, enum BattlerId battler, u32 x, u32 y)
{
    struct Pokemon *mon = GetBattlerMon(battler);
    u32 spriteId = CreateMonIcon(GetMonData(mon, MON_DATA_SPECIES_OR_EGG), SpriteCB_MonIcon, x, y + PAGE_TOP, 1, GetMonData(mon, MON_DATA_PERSONALITY));

    if (spriteId != SPRITE_NONE)
        gSprites[spriteId].oam.priority = 0;
    sData->sprites[index].monIcon = spriteId;
}

static void CreateStatusIcon(u32 index, enum BattlerId battler, u32 x, u32 y)
{
    u32 ailment = GetAilmentFromBattler(battler);

    if (ailment == AILMENT_NONE || ailment == AILMENT_PKRS)
        return;

    u32 spriteId = CreateSprite(&gSpriteTemplate_StatusIcons, x, y + PAGE_TOP, 0);
    if (spriteId != SPRITE_NONE)
    {
        StartSpriteAnim(&gSprites[spriteId], ailment - 1);
        gSprites[spriteId].oam.priority = 0;
    }
    sData->sprites[index].status = spriteId;
}

static void CreateGimmickIcon(u32 index, enum BattlerId battler, u32 x, u32 y)
{
    struct SpriteTemplate template = sSpriteTemplate_BattleInfoGimmick;
    struct SpriteSheet sheet =
    {
        .data = GetIndicatorSpriteSrc(battler),
        .size = B_INFO_GIMMICK_GFX_SIZE,
        .tag = B_INFO_GIMMICK_TILE_TAG + index,
    };

    template.tileTag = sheet.tag;
    template.paletteTag = GetIndicatorPalTag(battler);
    if (sheet.data == NULL || template.paletteTag == TAG_NONE || template.paletteTag == 0)
        return;

    LoadSpriteSheet(&sheet);
    sData->sprites[index].gimmick = CreateSprite(&template, x, y + PAGE_TOP, 0);
}

static void PrintColoredText(u32 font, const u8 *text, u32 x, u32 y, u32 color, u32 shadow)
{
    const u8 colors[] = {TEXT_COLOR_TRANSPARENT, color, shadow};

    AddTextPrinterParameterized4(WIN_PAGE, font, x, y, 0, 0, colors, TEXT_SKIP_DRAW, text);
}

// The name with its gender symbol. The page palette has the color of the gender in genderColor
static void PrintNameAndGender(enum BattlerId battler, u32 x, u32 y, u32 maxWidth, u32 color, u32 shadow, u32 genderColor)
{
    struct Pokemon *mon = GetBattlerMon(battler);
    u32 gender = GetMonGender(mon);
    u8 name[POKEMON_NAME_LENGTH + 1];

    GetMonData(mon, MON_DATA_NICKNAME, name);
    u32 font = GetFontIdToFit(name, FONT_NORMAL, 0, maxWidth);
    PrintColoredText(font, name, x, y, color, shadow);
    if (gender != MON_GENDERLESS)
        PrintColoredText(FONT_SMALL, gender == MON_MALE ? gText_MaleSymbol : gText_FemaleSymbol, x + GetStringWidth(font, name, 0) + 1, y + 1, genderColor, shadow);
}

// Right-aligned. Returns the position of the text
static u32 PrintLevel(enum BattlerId battler, u32 right, u32 y)
{
    u8 text[8];

    ConvertIntToDecimalStringN(StringCopy(text, COMPOUND_STRING("Lv. ")), gBattleMons[battler].level, STR_CONV_MODE_LEFT_ALIGN, 3);
    u32 x = right - GetStringWidth(FONT_NARROW, text, 0);
    PrintPageText(WIN_PAGE, FONT_NARROW, text, x, y);
    return x;
}

static bool32 ShouldShowTrainerNames(void)
{
    switch (B_INFO_SHOW_TRAINER_NAMES)
    {
    case B_INFO_SHOW_TRAINER_NAMES_BLANK:  return FALSE;
    case B_INFO_SHOW_TRAINER_NAMES_LINK:   return HasAnyBattleFlags(BATTLE_TYPE_LINK);
    case B_INFO_SHOW_TRAINER_NAMES_ALWAYS: return TRUE;
    }

    return FALSE;
}

static u32 GetOpponentTrainerCount(void)
{
    if (!IsTrainerBattle())
        return 0;

    if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS | BATTLE_TYPE_MULTI) && !IsMultiVsOneOpponentBattle())
        return 2;

    return 1;
}

static const u8 *GetTrainerNameForBattler(enum BattlerId battler)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK))
    {
        return gLinkPlayers[GetBattlerMultiplayerId(battler)].name;
    }

    if (IsOnPlayerSide(battler))
    {
        if (GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT && (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER)))
        {
            static u8 trainerName[TRAINER_NAME_LENGTH + 1];
            GetFrontierTrainerName(trainerName, gPartnerTrainerId);
            return trainerName;
        }

        return gSaveBlock2Ptr->playerName;
    }

    u32 trainerId = (GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT && GetOpponentTrainerCount() >= 2)
                   ? TRAINER_BATTLE_PARAM.opponentB
                   : TRAINER_BATTLE_PARAM.opponentA;

    return GetTrainerNameFromId(trainerId);
}

static u32 GetCardX(u32 slot)
{
    if (!IsDoubleBattle())
        return CARD_CENTER_X;
    return (slot & 1) ? CARD_RIGHT_X : CARD_LEFT_X;
}

static u32 GetCardY(u32 slot)
{
    return (slot < GetCardCount() / 2) ? CARD_OPPONENT_Y : CARD_PLAYER_Y;
}

// Without its sprites. Returns the position of the level
static u32 Overview_DrawCard(u32 slot)
{
    enum BattlerId battler = GetBattlerFromSlot(slot);
    u32 x = GetCardX(slot), y = GetCardY(slot);
    u32 fill = (slot == sData->selectedCard) ? PIXEL_FILL(MENU_COLOR_SELECTED) : PIXEL_FILL(MENU_COLOR_PANEL);

    DrawPagePanel(WIN_PAGE, x, y, CARD_WIDTH, CARD_HEIGHT);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_LABEL), x + 3, y + 2, CARD_WIDTH - 6, 1);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_LABEL), x + 2, y + 3, CARD_WIDTH - 4, CARD_STRIP_HEIGHT - 4);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_OUTLINE), x + 1, y + CARD_STRIP_HEIGHT - 1, CARD_WIDTH - 2, 1);
    FillWindowPixelRect(WIN_PAGE, fill, x + 2, y + CARD_STRIP_HEIGHT, CARD_WIDTH - 4, CARD_HEIGHT - CARD_STRIP_HEIGHT - 3);
    FillWindowPixelRect(WIN_PAGE, fill, x + 3, y + CARD_HEIGHT - 3, CARD_WIDTH - 6, 1);

    PrintNameAndGender(battler, x + 7, y, CARD_WIDTH - 24, MENU_COLOR_PANEL, MENU_COLOR_OUTLINE,
                       GetMonGender(GetBattlerMon(battler)) == MON_MALE ? MENU_COLOR_MALE : MENU_COLOR_FEMALE);
    DrawHpBarEnd(x + 31, y + 37);
    return PrintLevel(battler, x + 94, y + 18);
}

// The name of the Trainer of each Pokémon, if it's not the same as that of the one to its left
static void Overview_PrintTrainerNames(void)
{
    for (u32 slot = 0; slot < GetCardCount(); slot++)
    {
        enum BattlerId battler = GetBattlerFromSlot(slot);
        bool32 isPlayerSide = IsOnPlayerSide(battler);
        bool32 hasTwoTrainers = isPlayerSide ? HasPartnerTrainer(B_BATTLER_0) : GetOpponentTrainerCount() >= 2;

        if (!isPlayerSide && GetOpponentTrainerCount() == 0)
            continue;
        if (IsDoubleBattle() && (slot & 1) && !hasTwoTrainers)
            continue;

        PrintColoredText(FONT_NARROW, GetTrainerNameForBattler(battler), GetCardX(slot), GetCardY(slot) + (isPlayerSide ? CARD_HEIGHT : -15),
                         MENU_COLOR_PANEL, MENU_COLOR_OUTLINE);
    }
}

static void Overview_Draw(void)
{
    static const u16 sStripGenderColors[] = {RGB(16, 25, 31), RGB(31, 20, 21)}; // light, for the names on the green strips

    LoadEmeraldPagePalette(PAGE_PAL);
    LoadPalette(sStripGenderColors, BG_PLTT_ID(PAGE_PAL) + MENU_COLOR_MALE, sizeof(sStripGenderColors));
    DrawPageBarWithHelp(WIN_BAR, COMPOUND_STRING("BATTLE STATUS"), COMPOUND_STRING("{A_BUTTON}CHECK {B_BUTTON}EXIT"));
    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));

    if (ShouldShowTrainerNames())
        Overview_PrintTrainerNames();

    for (u32 i = 0; i < GetCardCount(); i++)
    {
        enum BattlerId battler = GetBattlerFromSlot(i);
        u32 x = GetCardX(i), y = GetCardY(i);

        if (!CanViewCard(i))
            continue;
        CreateGimmickIcon(i, battler, Overview_DrawCard(i) - 6, y + 23);
        CreateIcon(i, battler, x + 19, y + 28);
        CreateStatusIcon(i, battler, x + 53, y + 27);
        CreateHpBar(i, battler, x + 31, y + 37);
    }

    CopyWindowToVram(WIN_BAR, COPYWIN_GFX);
    CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
}

static void Overview_SelectCard(u32 slot)
{
    u32 oldSlot = sData->selectedCard;

    if (slot == oldSlot || !CanViewCard(slot))
        return;

    PlaySE(SE_SELECT);
    sData->selectedCard = slot;
    Overview_DrawCard(oldSlot);
    Overview_DrawCard(slot);
    CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
}

static void Overview_MoveCursor(bool32 vertical)
{
    u32 slot = sData->selectedCard;

    if (!IsDoubleBattle())
    {
        if (vertical)
            Overview_SelectCard(slot ^ 1);
    }
    else if (!vertical)
    {
        Overview_SelectCard(slot ^ 1);
    }
    else
    {
        // If the Pokémon in front is not there, the other one of its side
        Overview_SelectCard(CanViewCard(slot ^ 2) ? slot ^ 2 : slot ^ 3);
    }
}

static void Detail_BuildActiveEffectsForBattler(void)
{
    enum BattlerId battler = GetSelectedBattler();
    enum BattleSide side = GetBattlerSide(battler);

    struct FieldTimer *fieldStatus = &gFieldTimers;
    struct SideTimer *sideStatus = &gSideTimers[side];
    struct Volatiles *vol = &gBattleMons[battler].volatiles;

    TryAddActiveWeather(GetStatusEffectFromWeather(), side);
    TryAddActiveTerrain(GetStatusEffectFromTerrain(), side);
    TryAddActiveFieldStatus(INFO_TRICK_ROOM, STATUS_FIELD_TRICK_ROOM, fieldStatus->trickRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MAGIC_ROOM, STATUS_FIELD_MAGIC_ROOM, fieldStatus->magicRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WONDER_ROOM, STATUS_FIELD_WONDER_ROOM, fieldStatus->wonderRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_GRAVITY, STATUS_FIELD_GRAVITY, fieldStatus->gravityTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MUD_SPORT, STATUS_FIELD_MUDSPORT, fieldStatus->mudSportTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WATER_SPORT, STATUS_FIELD_WATERSPORT, fieldStatus->waterSportTimer, 5, side);
    TryAddActiveFieldStatus(INFO_FAIRY_LOCK, STATUS_FIELD_FAIRY_LOCK, fieldStatus->fairyLockTimer, 2, side);

    #define SIDE_STATUS(s) (gSideStatuses[side] & s) != 0
    TryAddActiveScreen(INFO_LIGHT_SCREEN, SIDE_STATUS(SIDE_STATUS_LIGHTSCREEN), sideStatus->lightscreenTimer, sideStatus->lightscreenTimerTotal, side);
    TryAddActiveScreen(INFO_REFLECT, SIDE_STATUS(SIDE_STATUS_REFLECT), sideStatus->reflectTimer, sideStatus->reflectTimerTotal, side);
    TryAddActiveScreen(INFO_AURORA_VEIL, SIDE_STATUS(SIDE_STATUS_AURORA_VEIL), sideStatus->auroraVeilTimer, sideStatus->auroraVeilTimerTotal, side);
    TryAddActiveSideStatus(INFO_MIST, SIDE_STATUS(SIDE_STATUS_MIST), sideStatus->mistTimer, 5, side);
    TryAddActiveSideStatus(INFO_SAFEGUARD, SIDE_STATUS(SIDE_STATUS_SAFEGUARD), sideStatus->safeguardTimer, 5, side);
    TryAddActiveSideStatus(INFO_LUCKY_CHANT, SIDE_STATUS(SIDE_STATUS_LUCKY_CHANT), sideStatus->luckyChantTimer, 5, side);
    TryAddActiveSideStatus(INFO_TAILWIND, SIDE_STATUS(SIDE_STATUS_TAILWIND), sideStatus->tailwindTimer, (GetConfig(B_TAILWIND_TURNS) >= GEN_5 ? 4 : 3), side);
    TryAddActiveSideStatus(INFO_RAINBOW, SIDE_STATUS(SIDE_STATUS_RAINBOW), sideStatus->rainbowTimer, 4, side);
    TryAddActiveSideStatus(INFO_SWAMP, SIDE_STATUS(SIDE_STATUS_SWAMP), sideStatus->swampTimer, 4, side);
    TryAddActiveSideStatus(INFO_SEA_OF_FIRE, SIDE_STATUS(SIDE_STATUS_SEA_OF_FIRE), sideStatus->seaOfFireTimer, 4, side);
    #undef SIDE_STATUS
    TryAddActiveSideStatus(INFO_STEALTH_ROCK, IsHazardOnSide(side, HAZARDS_STEALTH_ROCK), 0, 0, side);
    TryAddActiveSideStatus(INFO_SPIKES, IsHazardOnSide(side, HAZARDS_SPIKES), sideStatus->spikesAmount, 0, side);
    TryAddActiveSideStatus(INFO_TOXIC_SPIKES, IsHazardOnSide(side, HAZARDS_TOXIC_SPIKES), sideStatus->toxicSpikesAmount, 0, side);
    TryAddActiveSideStatus(INFO_STICKY_WEB, IsHazardOnSide(side, HAZARDS_STICKY_WEB), 0, 0, side);
    TryAddActiveSideStatus(INFO_G_MAX_STEELSURGE, IsHazardOnSide(side, HAZARDS_STEELSURGE), 0, 0, side);
    TryAddActiveDamageNonTypes(side);

    TryAddActiveStatus(GetInfoFromSemiInvulnerableState(vol->semiInvulnerable), vol->semiInvulnerable, side);
    TryAddActiveStatus(INFO_INFATUATION, vol->infatuation, side);
    TryAddActiveStatus(INFO_NIGHTMARE, vol->nightmare, side);
    TryAddActiveStatus(INFO_TORMENT, vol->torment, side);
    TryAddActiveStatus(INFO_GRUDGE, vol->grudge, side);
    TryAddActiveStatus(INFO_LOCK_ON, vol->lockOn, side);
    TryAddActiveStatus(INFO_INGRAIN, vol->root, side);
    TryAddActiveStatus(INFO_AQUA_RING, vol->aquaRing, side);
    TryAddActiveStatus(INFO_CURSE, vol->cursed, side);
    TryAddActiveStatus(INFO_DESTINY_BOND, vol->destinyBond, side);
    TryAddActiveStatus(INFO_AUTOTOMIZE, vol->autotomizeCount, side);
    TryAddActiveStatus(INFO_TAR_SHOT, vol->tarShot, side);
    TryAddActiveStatus(INFO_OCTOLOCK, vol->octolock, side);
    TryAddActiveStatus(INFO_WIDE_OPEN, vol->glaiveRush, side);
    TryAddActiveStatus(INFO_ATK_DEF_SWAPPED, vol->powerTrick, side);
    TryAddActiveStatus(INFO_SMACK_DOWN, vol->smackDown, side);
    TryAddActiveStatus(INFO_SALT_CURE, vol->saltCure, side);
    TryAddActiveStatus(INFO_TAUNT, vol->tauntTimer, side);
    TryAddActiveStatus(INFO_CHARGE, vol->chargeTimer, side);
    TryAddActiveStatus(INFO_BOUND, vol->wrapTurns, side);
    TryAddActiveStatus(INFO_RAMPAGING, vol->rampageTurns, side);
    TryAddActiveStatus(INFO_CONFUSION, vol->confusionTimer, side);
    TryAddActiveStatus(INFO_CANT_ESCAPE, vol->escapePrevention, side);
    TryAddActiveStatus(INFO_CRITICAL_HIT_BOOST, vol->criticalHitBoost, side);
    TryAddActiveStatus(INFO_IDENTIFIED, vol->foresight, side);
    TryAddActiveStatus(INFO_IDENTIFIED, vol->miracleEye, side);
    TryAddActiveStatus(INFO_NO_ABILITY, vol->gastroAcid, side);
    TryAddActiveStatus(INFO_IMPRISON, vol->imprison, side);
    TryAddActiveStatus(INFO_LEECH_SEED, vol->leechSeed, side);
    TryAddActiveStatus(INFO_MINIMIZED, vol->minimize, side);
    TryAddActiveStatus(INFO_RECHARGING, vol->rechargeTimer, side);
    TryAddActiveStatus(INFO_FLASH_FIRE, vol->flashFireBoosted, side);
    TryAddActiveStatus(INFO_CHARGING, gBattleMons[battler].volatiles.chargeTurn, side);
    TryAddActiveStatus(INFO_MICLE_BERRY, gBattleStruct->battlerState[battler].usedMicleBerry, side);
    TryAddActiveStatusTimer(INFO_DROWSY, vol->yawn, 2, side);
    TryAddActiveStatusTimer(INFO_HEALING_PREVENTED, vol->healBlockTimer, B_HEAL_BLOCK_TIMER, side);
    TryAddActiveStatusTimer(INFO_EMBARGO, vol->embargoTimer, B_EMBARGO_TIMER, side);
    TryAddActiveStatusTimer(INFO_TELEKINESIS, vol->telekinesisTimer, B_TELEKINESIS_TIMER, side);
    TryAddActiveStatusTimer(INFO_MAGNET_RISE, vol->magnetRiseTimer, B_MAGNET_RISE_TIMER, side);
    TryAddActiveStatusTimer(INFO_BIDE, vol->bideTurns, 2, side);
    TryAddActiveStatusTimer(INFO_FUTURE_ATTACK, gBattleStruct->futureSight[battler].counter, 3, side);
    TryAddActiveStatusTimer(INFO_THROAT_CHOP, vol->throatChopTimer, B_THROAT_CHOP_TIMER, side);
    TryAddActiveStatusTimer(INFO_LASER_FOCUS, vol->laserFocusTimer, B_LASER_FOCUS_TIMER, side);
    TryAddActiveStatusTimer(INFO_SLOW_START, vol->slowStartTimer, B_SLOW_START_TIMER, side);
    TryAddActiveStatusTimer(INFO_SYRUPY, vol->syrupBombTimer, B_SYRUP_BOMB_TIMER, side);
    TryAddActiveStatusTimer(INFO_WISH, gBattleStruct->wish[battler].counter, 2, side);
    TryAddActiveStatusTimer(INFO_PERISHING, vol->perishSongTimer, 3, side);
    TryAddActiveStatusTimer(INFO_STOCKPILING, vol->stockpileCounter, 3, side);

    TryAddActiveThirdType(battler, side);

    if (B_DISABLE_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_MOVE_DISABLED, vol->disableTimer, B_DISABLE_TIMER, side);
    else
        TryAddActiveStatus(INFO_MOVE_DISABLED, vol->disableTimer, side);

    if (B_UPROAR_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_UPROAR, vol->uproarTurns, B_UPROAR_TURN_COUNT - 2, side);
    else
        TryAddActiveStatus(INFO_UPROAR, vol->uproarTurns, side);

    if (B_ENCORE_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_ENCORE, vol->encoreTimer, B_ENCORE_TIMER, side);
    else
        TryAddActiveStatus(INFO_ENCORE, vol->encoreTimer, side);
}

static void TryAddActiveWeather(enum BattleInfoLabels label, enum BattleSide side)
{
    if (gBattleStruct->weatherDuration > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gBattleStruct->weatherDurationTotal,
            .remaining = gBattleStruct->weatherDuration,
        };

        if (ShouldShowIncreasedDuration(gBattleStruct->weatherSide))
        {
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(label, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveTerrain(enum BattleInfoLabels status, enum BattleSide side)
{
    if (gFieldTimers.terrainTimer > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gFieldTimers.terrainTimerTotal,
            .remaining = gFieldTimers.terrainTimer,
        };

        if (ShouldShowIncreasedDuration(gFieldTimers.terrainSide))
        {
            TryAddActiveStatusTimer(status, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(status, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveStatus(status, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveScreen(enum BattleInfoLabels label, u32 sideStatus, u32 remaining, u32 extendedTotal, enum BattleSide side)
{
    if (remaining > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = extendedTotal,
            .remaining = remaining,
        };

        if (ShouldShowIncreasedDuration(side))
        {
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveSideStatus(label, sideStatus, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveSideStatus(label, sideStatus, PERMANENT_STATUS, 0, side);
    }
}

static bool32 ShouldShowIncreasedDuration(enum BattleSide side)
{
    if (side == B_SIDE_PLAYER)
        return TRUE;

    if (B_INFO_ALWAYS_SHOW_ACCURATE_DURATION)
        return TRUE;

    return FALSE;
}

static void SetRemainingDuration(struct DisplayTimer *timer)
{
    if (timer->extendedTotal == timer->baseTotal)
        return;

    s32 durationDifference = timer->extendedTotal - timer->baseTotal;

    if (timer->remaining == durationDifference)
        timer->baseTotal = timer->extendedTotal;
    else
        timer->remaining = timer->remaining - durationDifference;
}

static void TryAddActiveFieldStatus(enum BattleInfoLabels label, u32 fieldStatus, u32 timer, u32 totalTimer, enum BattleSide side)
{
    if ((gFieldStatuses & fieldStatus) == 0)
        return;

    if (timer > 0)
        TryAddActiveStatusTimer(label, timer, totalTimer, side);
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static void TryAddActiveSideStatus(enum BattleInfoLabels label, u32 sideStatus, u32 timer, u32 totalTimer, enum BattleSide side)
{
    if (!sideStatus)
        return;

    if (timer > 0)
        TryAddActiveStatusTimer(label, timer, totalTimer, side);
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static void TryAddActiveStatus(enum BattleInfoLabels label, u32 timerOrFlag, enum BattleSide side)
{
    bool32 isNotTimer = FALSE;
    TryAddActiveStatusInternal(label, timerOrFlag, 0, side, isNotTimer);
}

static void TryAddActiveStatusTimer(enum BattleInfoLabels label, u32 remaining, u32 baseTotal, enum BattleSide side)
{
    bool32 isTimer = TRUE;
    TryAddActiveStatusInternal(label, remaining, baseTotal, side, isTimer);
}

static void TryAddActiveStatusInternal(enum BattleInfoLabels label, u32 timerOrFlag, u32 baseTotal, enum BattleSide side, bool32 isTimer)
{
    if (label == INFO_NONE)
        return;

    if (timerOrFlag == 0)
        return;

    if (baseTotal == 0)
        baseTotal = timerOrFlag;

    struct BattleInfo entry = {0};

    if (isTimer)
    {
        entry.durationRemaining = timerOrFlag;
        entry.baseTotalDuration = baseTotal;
        entry.durationKnown = TRUE;
    }

    entry.label = label;
    entry.setterSide = side;

    sData->activeEffects[sData->activeEffectsCount++] = entry;
}

static enum BattleInfoLabels GetStatusEffectFromWeather(void)
{
    switch (GetBattleWeather(gBattleWeather))
    {
    case BATTLE_WEATHER_NONE:          return INFO_NONE;
    case BATTLE_WEATHER_RAIN:          return INFO_RAIN;
    case BATTLE_WEATHER_RAIN_DOWNPOUR: return INFO_RAIN;
    case BATTLE_WEATHER_RAIN_PRIMAL:   return INFO_HEAVY_RAIN;
    case BATTLE_WEATHER_SUN:           return INFO_HARSH_SUNLIGHT;
    case BATTLE_WEATHER_SUN_PRIMAL:    return INFO_EXTREMELY_HARSH_SUNLIGHT;
    case BATTLE_WEATHER_SANDSTORM:     return INFO_SANDSTORM;
    case BATTLE_WEATHER_HAIL:          return INFO_SNOW;
    case BATTLE_WEATHER_SNOW:          return INFO_SNOW;
    case BATTLE_WEATHER_FOG:           return INFO_FOG;
    case BATTLE_WEATHER_STRONG_WINDS:  return INFO_STRONG_WINDS;
    case BATTLE_WEATHER_COUNT:         return INFO_NONE;
    }

    return INFO_NONE;
}

static enum BattleInfoLabels GetStatusEffectFromTerrain(void)
{
    switch (gFieldTimers.terrain)
    {
    case B_TERRAIN_ELECTRIC: return INFO_ELECTRIC_TERRAIN;
    case B_TERRAIN_GRASSY:   return INFO_GRASSY_TERRAIN;
    case B_TERRAIN_MISTY:    return INFO_MISTY_TERRAIN;
    case B_TERRAIN_PSYCHIC:  return INFO_PSYCHIC_TERRAIN;
    case B_TERRAIN_NONE:     return INFO_NONE;
    case B_TERRAIN_COUNT:    return INFO_NONE;
    }

    return INFO_NONE;
}

static enum BattleInfoLabels GetInfoFromSemiInvulnerableState(u32 semiInvulnerable)
{
    switch (semiInvulnerable)
    {
    case STATE_UNDERGROUND:       return INFO_UNDERGROUND;
    case STATE_UNDERWATER:        return INFO_SUBMERGED;
    case STATE_ON_AIR:            return INFO_SKY_HIGH;
    case STATE_PHANTOM_FORCE:     return INFO_CONCEALED;
    case STATE_SKY_DROP_ATTACKER: return INFO_SKY_HIGH;
    case STATE_SKY_DROP_TARGET:   return INFO_SKY_HIGH;
    }

    return INFO_NONE;
}

static void TryAddActiveDamageNonTypes(enum BattleSide side)
{
    if (!(gSideStatuses[side] & SIDE_STATUS_DAMAGE_NON_TYPES))
        return;

    switch (gSideTimers[side].damageNonTypesType)
    {
    case TYPE_FIRE:
        TryAddActiveStatus(INFO_G_MAX_WILDFIRE, PERMANENT_STATUS, side);
        break;
    case TYPE_ROCK:
        TryAddActiveStatus(INFO_G_MAX_VOLCALITH, PERMANENT_STATUS, side);
        break;
    case TYPE_GRASS:
        TryAddActiveStatus(INFO_G_MAX_VINE_LASH, PERMANENT_STATUS, side);
        break;
    case TYPE_WATER:
        TryAddActiveStatus(INFO_G_MAX_CANNONADE, PERMANENT_STATUS, side);
        break;
    default:
        break;
    }
}

static void TryAddActiveThirdType(enum BattlerId battler, enum BattleSide side)
{
    enum Type types[3];
    GetBattlerTypes(battler, FALSE, types);
    switch (types[2])
    {
    case TYPE_GHOST:
        TryAddActiveStatus(INFO_TRICK_OR_TREAT, TRUE, side);
        break;
    case TYPE_GRASS:
        TryAddActiveStatus(INFO_FORESTS_CURSE, TRUE, side);
        break;
    default:
        break;
    }
}

static void Detail_BuildTurnFractionText(u8 *dst, u32 remaining, u32 total)
{
    u8 *str = dst;

    str = ConvertIntToDecimalStringN(str, remaining, STR_CONV_MODE_LEFT_ALIGN, 2);
    *(str++) = CHAR_SLASH;
    str = ConvertIntToDecimalStringN(str, total, STR_CONV_MODE_LEFT_ALIGN, 2);
    *str = EOS;
}

static void Detail_SetDescriptionPlaceholder(enum BattleInfoLabels label)
{
    gStringVar1[0] = EOS;
    switch (label)
    {
    case INFO_ENCORE:
        StringCopy(gStringVar1, COMPOUND_STRING("its last move"));
        break;
    case INFO_MOVE_DISABLED:
        StringCopy(gStringVar1, COMPOUND_STRING("A move"));
        break;
    case INFO_G_MAX_WILDFIRE:
        StringCopy(gStringVar1, COMPOUND_STRING("Fire"));
        break;
    case INFO_G_MAX_VOLCALITH:
        StringCopy(gStringVar1, COMPOUND_STRING("Rock"));
        break;
    case INFO_G_MAX_VINE_LASH:
        StringCopy(gStringVar1, COMPOUND_STRING("Grass"));
        break;
    case INFO_G_MAX_CANNONADE:
        StringCopy(gStringVar1, COMPOUND_STRING("Water"));
        break;
    default:
        StringCopy(gStringVar1, COMPOUND_STRING(""));
        break;
    }
}

// A long description uses a smaller font
static void Detail_GetEffectDescription(struct EffectDescription *description, enum BattleInfoLabels label)
{
    static const struct {u8 font; u8 lineSpacing;} sFonts[] = {{FONT_SMALL, 0}, {FONT_SMALL_NARROWER, 1}};

    Detail_SetDescriptionPlaceholder(label);
    for (u32 i = 0; i < ARRAY_COUNT(sFonts); i++)
    {
        description->font = sFonts[i].font;
        description->lineSpacing = sFonts[i].lineSpacing;
        StringExpandPlaceholders(description->text, sBattleInfoEffects[label].description);
        BreakStringAutomatic(description->text, EFFECTS_WIDTH - 3, 255, description->font, HIDE_SCROLL_PROMPT);

        u32 lines = CountLineBreaks(description->text) + 1;
        description->height = lines * (GetFontAttribute(description->font, FONTATTR_MAX_LETTER_HEIGHT) + description->lineSpacing);
        if (lines <= EFFECT_MAX_LINES)
            break;
    }
}

// The turns left or the layers of an effect, or an empty text
static void Detail_GetEffectValueText(u8 *dst, const struct BattleInfo *entry)
{
    bool32 hasDuration = entry->durationKnown && entry->baseTotalDuration != 0;

    *dst = EOS;
    if (!hasDuration && entry->stackCount == 0)
        return;

    switch (entry->label)
    {
    case INFO_PERISHING:
        dst = ConvertIntToDecimalStringN(dst, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(dst, COMPOUND_STRING(" turns"));
        break;
    case INFO_STOCKPILING:
    case INFO_TOXIC_SPIKES:
    case INFO_SPIKES:
        *(dst++) = CHAR_PLUS;
        ConvertIntToDecimalStringN(dst, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 1);
        break;
    default:
        if (hasDuration)
        {
            Detail_BuildTurnFractionText(dst, entry->durationRemaining, entry->baseTotalDuration);
        }
        else
        {
            *(dst++) = CHAR_PLUS;
            ConvertIntToDecimalStringN(dst, entry->stackCount, STR_CONV_MODE_LEFT_ALIGN, 1);
        }
        break;
    }
}

static void Detail_DrawEffectRow(u32 index, u32 y)
{
    const struct BattleInfo *entry = &sData->activeEffects[index];
    const u8 *name = sBattleInfoEffects[entry->label].name;
    bool32 isSelected = index == sData->effectsCursor;
    u32 color = isSelected ? MENU_COLOR_PANEL : MENU_COLOR_INACTIVE;
    u32 shadow = isSelected ? MENU_COLOR_OUTLINE : MENU_COLOR_PALE;
    u8 value[24];

    assertf(name != NULL, "missing info label name/description for %d", entry->label)
    {
        return;
    }

    Detail_GetEffectValueText(value, entry);
    u32 valueWidth = GetStringWidth(FONT_NARROW, value, 0);
    FillWindowPixelRect(WIN_PAGE, isSelected ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(MENU_COLOR_PALE), EFFECTS_X, y + 1, EFFECTS_WIDTH, 13);
    PrintColoredText(GetFontIdToFit(name, FONT_NARROW, 0, EFFECTS_WIDTH - 9 - valueWidth), name, EFFECTS_X + 3, y, color, shadow);
    PrintColoredText(FONT_NARROW, value, EFFECTS_X + EFFECTS_WIDTH - 2 - valueWidth, y, color, shadow);
}

// A list with the description of the selected effect under its row
static void Detail_DrawEffects(void)
{
    u32 y = EFFECTS_TOP;

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), EFFECTS_X - 1, 5, EFFECTS_WIDTH + 1, EFFECTS_BOTTOM - 5);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PALE), EFFECTS_X - 1, 19, EFFECTS_WIDTH + 1, 1);
    PrintPageText(WIN_PAGE, FONT_NARROW, COMPOUND_STRING("EFFECTS"), EFFECTS_X + 2, 4);

    if (sData->activeEffectsCount == 0)
    {
        PrintInactivePageText(WIN_PAGE, FONT_SMALL, COMPOUND_STRING("None"), EFFECTS_X + 2, y, MENU_COLOR_PALE);
    }
    else
    {
        struct EffectDescription *description = Alloc(sizeof(*description));
        u8 text[8];

        Detail_BuildTurnFractionText(text, sData->effectsCursor + 1, sData->activeEffectsCount);
        PrintInactivePageText(WIN_PAGE, FONT_NARROW, text, EFFECTS_X + EFFECTS_WIDTH - 2 - GetStringWidth(FONT_NARROW, text, 0), 4, MENU_COLOR_PALE);

        Detail_GetEffectDescription(description, sData->activeEffects[sData->effectsCursor].label);

        // The selected effect always shows with its whole description
        if (sData->effectsScroll > sData->effectsCursor)
            sData->effectsScroll = sData->effectsCursor;
        while (sData->effectsScroll < sData->effectsCursor
            && EFFECTS_TOP + (sData->effectsCursor - sData->effectsScroll + 1) * EFFECT_ROW_HEIGHT + description->height > EFFECTS_BOTTOM)
            sData->effectsScroll++;

        for (u32 i = sData->effectsScroll; i < sData->activeEffectsCount && y + EFFECT_ROW_HEIGHT - 2 <= EFFECTS_BOTTOM; i++)
        {
            Detail_DrawEffectRow(i, y);
            y += EFFECT_ROW_HEIGHT;
            if (i == sData->effectsCursor)
            {
                static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_TEXT, MENU_COLOR_SHADOW};

                AddTextPrinterParameterized4(WIN_PAGE, description->font, EFFECTS_X + 2, y - 2, 0, description->lineSpacing, sColors, TEXT_SKIP_DRAW, description->text);
                y += description->height;
            }
        }
        Free(description);
    }

    CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
}

static void Detail_CreateTypeIcons(enum BattlerId battler)
{
    for (u32 i = 0; i < ARRAY_COUNT(sData->typeIconSpriteIds); i++)
    {
        enum Type type = gBattleMons[battler].types[i];

        if (i > 0 && type == gBattleMons[battler].types[0])
            continue;

        u32 spriteId = CreateSprite(&gSpriteTemplate_MoveTypes, 67 + i * 33, PAGE_TOP + 29, 0);
        if (spriteId != SPRITE_NONE)
        {
            StartSpriteAnim(&gSprites[spriteId], type);
            gSprites[spriteId].oam.paletteNum = gTypesInfo[type].palette;
            gSprites[spriteId].oam.priority = 0;
        }
        sData->typeIconSpriteIds[i] = spriteId;
    }
}

static void Detail_PrintAbilityAndItem(enum BattlerId battler)
{
    const u8 *ability = gAbilitiesInfo[gBattleMons[battler].ability].name;
    const u8 *item = (gBattleMons[battler].item != ITEM_NONE) ? GetItemName(gBattleMons[battler].item) : COMPOUND_STRING("No item");

    if (!IsOnPlayerSide(battler) && !B_INFO_OPPOSING_INFORMATION)
        return;

    PrintPageText(WIN_PAGE, GetFontIdToFit(ability, FONT_SMALL, 0, 76), ability, 51, 43);
    PrintPageText(WIN_PAGE, GetFontIdToFit(item, FONT_SMALL, 0, 76), item, 51, 54);
}

static void Detail_DrawStats(enum BattlerId battler)
{
    for (u32 row = 0; row < STAT_ROW_COUNT; row++)
    {
        s32 stage = gBattleMons[battler].statStages[sStatIds[row]] - DEFAULT_STAT_STAGE;
        u32 y = STAT_ROWS_Y + row * STAT_ROW_HEIGHT;

        PrintPageText(WIN_PAGE, FONT_SMALL, sStatLabels[row], 8, y);
        for (u32 i = 0; i < MAX_STAT_STAGE - DEFAULT_STAT_STAGE; i++)
        {
            u32 color = PIXEL_FILL(MENU_COLOR_PALE);

            if (i < abs(stage))
                color = (stage > 0) ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(COLOR_STAT_DROP);
            FillWindowPixelRect(WIN_PAGE, color, 64 + i * 10, y + 4, 7, 6);
        }
    }
}

static void Detail_Draw(void)
{
    static const u16 sStatDropColor = RGB(27, 12, 9);
    enum BattlerId battler = GetSelectedBattler();

    LoadEmeraldPagePalette(PAGE_PAL);
    LoadPageGenderColor(PAGE_PAL, GetMonGender(GetBattlerMon(battler)));
    LoadPalette(&sStatDropColor, BG_PLTT_ID(PAGE_PAL) + COLOR_STAT_DROP, sizeof(sStatDropColor));
    DrawPageBarWithHelp(WIN_BAR, IsOnPlayerSide(battler) ? COMPOUND_STRING("ALLY STATUS") : COMPOUND_STRING("OPPONENT STATUS"),
                        COMPOUND_STRING("{L_BUTTON}{R_BUTTON}NEXT {B_BUTTON}BACK"));
    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    DrawPagePanel(WIN_PAGE, 1, 2, 130, 141);
    DrawPagePanel(WIN_PAGE, 133, 2, 106, 141);

    PrintNameAndGender(battler, 7, 4, 66, MENU_COLOR_TEXT, MENU_COLOR_SHADOW, COLOR_GENDER);
    CreateGimmickIcon(0, battler, PrintLevel(battler, 125, 4) - 6, 9);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_SELECTED), 7, 21, 40, 43);
    CreateIcon(0, battler, 27, 35);
    CreateStatusIcon(0, battler, 27, 58);
    Detail_CreateTypeIcons(battler);
    CreateHpBar(0, battler, 51, 37);
    DrawHpBarEnd(51, 37);
    Detail_PrintAbilityAndItem(battler);
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PALE), 4, 67, 124, 1);
    Detail_DrawStats(battler);

    sData->activeEffectsCount = 0;
    sData->effectsCursor = 0;
    sData->effectsScroll = 0;
    Detail_BuildActiveEffectsForBattler();
    Detail_DrawEffects();
    CopyWindowToVram(WIN_BAR, COPYWIN_GFX);
}

static void Detail_CycleBattler(s32 direction)
{
    u32 slot = sData->selectedCard;

    do {
        slot = (slot + GetCardCount() + direction) % GetCardCount();
    } while (!CanViewCard(slot));

    if (slot == sData->selectedCard)
        return;

    PlaySE(SE_SELECT);
    sData->selectedCard = slot;
    DestroyPageSprites();
    Detail_Draw();
}

static void Overview_HandleInput(u8 taskId)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        Overview_MoveCursor(FALSE);
    }
    else if (JOY_NEW(DPAD_UP | DPAD_DOWN))
    {
        Overview_MoveCursor(TRUE);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sData->menuState = B_INFO_STATE_ENTER_PAGE;
        sData->page = B_INFO_PAGE_DETAIL;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sData->menuState = B_INFO_STATE_EXIT;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
}

static void Detail_HandleInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sData->menuState = B_INFO_STATE_ENTER_PAGE;
        sData->page = B_INFO_PAGE_OVERVIEW;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(L_BUTTON))
    {
        Detail_CycleBattler(-1);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        Detail_CycleBattler(1);
    }
    else if (JOY_REPEAT(DPAD_UP) && sData->effectsCursor > 0)
    {
        PlaySE(SE_SELECT);
        sData->effectsCursor--;
        Detail_DrawEffects();
    }
    else if (JOY_REPEAT(DPAD_DOWN) && sData->effectsCursor + 1 < sData->activeEffectsCount)
    {
        PlaySE(SE_SELECT);
        sData->effectsCursor++;
        Detail_DrawEffects();
    }
}

static void Task_BattleMenuStatus_HandleInput(u8 taskId)
{
    if (sData->page == B_INFO_PAGE_OVERVIEW)
        Overview_HandleInput(taskId);
    else
        Detail_HandleInput(taskId);
}

static u32 GetCardCount(void)
{
    return gBattlersCount;
}

static bool32 CanViewCard(u32 slot)
{
    return IsBattlerAlive(GetBattlerFromSlot(slot));
}

static enum BattlerId GetSelectedBattler(void)
{
    return GetBattlerFromSlot(sData->selectedCard);
}

static enum BattlerId GetBattlerFromSlot(u32 slot)
{
    if (IsDoubleBattle())
    {
        switch (slot)
        {
        case 0: return B_BATTLER_3;
        case 1: return B_BATTLER_1;
        case 2: return B_BATTLER_0;
        case 3: return B_BATTLER_2;
        }
    }
    else
    {
        switch (slot)
        {
        case 0: return B_BATTLER_1;
        case 1: return B_BATTLER_0;
        }
    }

    return B_BATTLER_1;
}
