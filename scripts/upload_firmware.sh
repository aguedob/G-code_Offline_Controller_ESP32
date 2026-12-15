#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ENV_NAME="${PIO_ENV:-e32r28t_ota}"
UPLOAD_HOST="${1:-${OTA_HOST:-cnc-controller.local}}"

if ! command -v pio >/dev/null 2>&1; then
  echo "PlatformIO CLI ('pio') is required. Install PlatformIO Core and retry." >&2
  exit 1
fi

if [[ -z "$UPLOAD_HOST" ]]; then
  echo "Usage: $0 <controller-host-or-ip>" >&2
  exit 2
fi

cd "$ROOT_DIR"
echo "Building and uploading environment '$ENV_NAME' to '$UPLOAD_HOST'..."
pio run -e "$ENV_NAME" -t upload --upload-port "$UPLOAD_HOST"
