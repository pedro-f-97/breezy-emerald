#!/usr/bin/env bash
# Build the ROM, regenerate the world viewer and open it in the browser.
#
# Usage (from anywhere): tools/breezy/build_and_view.sh [port]
# The local web server keeps running until this script is stopped (Ctrl+C
# or closing its window). If the port is already in use (for example by an
# earlier run that is still open), the existing server is reused.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
VIEWER_DIR="$ROOT/build/world_viewer"
PORT="${1:-8765}"
URL="http://localhost:$PORT/"

cd "$ROOT"

echo "== Building pokeemerald-release.gba"
make -j"$(nproc)"

echo "== Generating the world viewer"
if ! python3 -c "import PIL" 2>/dev/null; then
    echo "Pillow is missing. Install it with: sudo apt install python3-pil" >&2
    exit 1
fi
python3 tools/breezy/world_viewer/generate.py

port_in_use() {
    python3 - "$PORT" <<'EOF'
import socket, sys
s = socket.socket()
sys.exit(0 if s.connect_ex(("127.0.0.1", int(sys.argv[1]))) == 0 else 1)
EOF
}

open_browser() {
    if command -v explorer.exe >/dev/null 2>&1; then
        explorer.exe "$URL" || true    # explorer.exe exits with 1 even on success
    elif command -v xdg-open >/dev/null 2>&1; then
        xdg-open "$URL" >/dev/null 2>&1 || true
    else
        echo "Open $URL in a browser."
    fi
}

if port_in_use; then
    echo "== Port $PORT already in use: reusing the running server"
    open_browser
    exit 0
fi

echo "== Serving $VIEWER_DIR at $URL (Ctrl+C to stop)"
python3 -m http.server "$PORT" --bind 127.0.0.1 --directory "$VIEWER_DIR" &
SERVER_PID=$!
trap 'kill "$SERVER_PID" 2>/dev/null || true' EXIT INT TERM

for _ in $(seq 1 50); do
    port_in_use && break
    sleep 0.1
done
open_browser
wait "$SERVER_PID"
