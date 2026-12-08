#!/usr/bin/env bash
############################################################################
# boards/renesas/rx671/ek-rx671/tools/flash.sh
#
# SPDX-License-Identifier: Apache-2.0
#
# Licensed to the Apache Software Foundation (ASF) under one or more
# contributor license agreements.  See the NOTICE file distributed with
# this work for additional information regarding copyright ownership.  The
# ASF licenses this file to you under the Apache License, Version 2.0 (the
# "License"); you may not use this file except in compliance with the
# License.  You may obtain a copy of the License at
#
#   http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
# WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
# License for the specific language governing permissions and limitations
# under the License.
#
############################################################################

# Flash a NuttX image on the EK-RX671 through the on-board E2 emulator
# (E2 OB, FINE interface, USB DEBUG1 connector J25), with the Renesas
# e2-server-gdb and rx-elf-gdb that e2 studio installs.
#
# Usage: flash.sh [-n] [-o] [image.srec|image.mot|image.elf]
#
#   The default image is nuttx.srec in the top-level NuttX directory.
#
#   default  flash, start the CPU and stay connected until Ctrl-C (or for
#            RUN_SECONDS seconds).  With S4-2 OFF (debug on-board), the
#            E2 OB lets the RX671 run only while a debug session is open.
#   -n       flash only and exit.  To run stand-alone, set S4-2 ON and
#            press S3 (reset).
#   -o       also write the option-setting memory (OFS, 0xFE7F5D00 to
#            0xFE7F5D7F).  It is skipped by default: that area is rated
#            for 1000 program cycles and NuttX keeps the factory values.
#
# Environment: E2_SERVER (path to e2-server-gdb), RX_GDB (rx-elf-gdb),
#              RX_DEVICE (default R5F5671E), RUN_SECONDS.
#
# Tested with e2-server-gdb 10.7.0, rx-elf-gdb 16.2
# (Renesas RX GNU toolchain 14.2.0.202607), E2 Lite firmware 1.12, on
# Ubuntu 26.04.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TOPDIR="$(cd "${SCRIPT_DIR}/../../../../.." && pwd)"

RUN=1
WRITE_OFS=0
while [ $# -gt 0 ]; do
  case "$1" in
    -n) RUN=0; shift ;;
    -o) WRITE_OFS=1; shift ;;
    -h|--help) sed -n '24,46p' "${BASH_SOURCE[0]}"; exit 0 ;;
    *) break ;;
  esac
done

IMAGE=$(readlink -f "${1:-${TOPDIR}/nuttx.srec}")
[ -f "$IMAGE" ] || { echo "no such file: $IMAGE" >&2; exit 1; }
SRCIMAGE=$IMAGE

E2_SERVER=${E2_SERVER:-$(ls -d "$HOME"/.eclipse/com.renesas.platform_*/DebugComp/RX/e2-server-gdb 2>/dev/null | head -1)}

# GDB 16.2 (GCC 14.2 toolchain), as e2 studio uses: older rx-elf-gdb
# releases reject the target description that the server sends.

RX_GDB=${RX_GDB:-$(ls "$HOME"/.local/share/renesas/e2_studio/toolchains/gcc-14.2.0.*-GNURX-ELF/*/bin/rx-elf-gdb 2>/dev/null | head -1)}
RX_DEVICE=${RX_DEVICE:-R5F5671E}

[ -x "$E2_SERVER" ] || { echo "e2-server-gdb not found (run one e2 studio debug session, or set E2_SERVER)" >&2; exit 1; }
[ -x "$RX_GDB" ] || { echo "rx-elf-gdb not found (set RX_GDB)" >&2; exit 1; }
if pgrep -x e2-server-gdb >/dev/null; then
  echo "an e2-server-gdb is already running (e2 studio session?); stop it first" >&2
  exit 1
fi

# The Renesas USB library keeps a named semaphore per emulator in
# /dev/shm.  A server that was killed leaves it taken, and every later
# connection fails with "can not connect to the emulator".  No server is
# running at this point, so any such semaphore is stale.

clear_stale_sem() {
  pgrep -x e2-server-gdb >/dev/null && return 0
  rm -f /dev/shm/sem.CommuniDLL_USB_Semaphore*
}
clear_stale_sem

LOG=$(mktemp -t e2-server-gdb.XXXXXX.log)
SERVER_DIR=$(dirname "$E2_SERVER")

# Settings of the e2 studio debug launch for this board: 24 MHz main
# clock, FINE at 1.5 Mbps, no power from the emulator (-w 0), run the
# program when the session ends, ID code all FF, reset after reload.

(
  cd "$SERVER_DIR"
  exec "$E2_SERVER" -g E2LITE -t "$RX_DEVICE" \
    -uConnectionTimeout= 30 -uClockSrcHoco= 0 -uInputClock= 24 \
    -uAllowClockSourceInternal= 1 -uUseFine= 1 -uFineBaudRate= 1.50 \
    -w 0 -z 0 -uRegisterSetting= 0 -uModePin= 0 \
    -uChangeStartupBank= 0 -uStartupBank= 0 -uDebugMode= 0 \
    -uExecuteProgram= 1 -uIdCode= FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF \
    -uresetOnReload= 1 -n 0 -uWorkRamAddress= 1000 \
    -uverifyOnWritingMemory= 0 -uProgReWriteIRom= 0 -uProgReWriteDFlash= 0 \
    -uOSRestriction= 0 -l \
    "-uCore= SINGLE_CORE|enabled|1|main" -uSyncMode= async -uFirstGDB= main \
    --english "--gdbVersion= 16.2"
) >"$LOG" 2>&1 &
SERVER_PID=$!

# Stop the server gently (it exits by itself once GDB has gone; SIGINT
# next, SIGTERM last), then drop the semaphore if it was left behind.

TMPIMG=
stop_server() {
  [ -n "$TMPIMG" ] && rm -rf "$TMPIMG"
  for sig in NONE INT TERM; do
    [ "$sig" != NONE ] && kill -s "$sig" "$SERVER_PID" 2>/dev/null
    for _ in $(seq 1 20); do
      if ! kill -0 "$SERVER_PID" 2>/dev/null; then
        wait "$SERVER_PID" 2>/dev/null || true
        clear_stale_sem
        return 0
      fi
      sleep 0.25
    done
  done
  kill -s KILL "$SERVER_PID" 2>/dev/null || true
  wait "$SERVER_PID" 2>/dev/null || true
  clear_stale_sem
}
trap stop_server EXIT

# Wait until the server has connected to the target and prints the GDB
# port it chose ("GDB: <port>").

GDB_PORT=
for _ in $(seq 1 120); do
  if ! kill -0 "$SERVER_PID" 2>/dev/null; then
    echo "e2-server-gdb exited; log: $LOG" >&2
    tail -20 "$LOG" >&2
    exit 1
  fi
  GDB_PORT=$(sed -n 's/^GDB: \([0-9][0-9]*\).*/\1/p' "$LOG" | head -1)
  [ -n "$GDB_PORT" ] && break
  sleep 0.5
done
if [ -z "$GDB_PORT" ]; then
  echo "e2-server-gdb did not report a GDB port in 60 s; log: $LOG" >&2
  tail -20 "$LOG" >&2
  exit 1
fi

# Leave out the option-setting memory unless -o was given.

if [ "$WRITE_OFS" = 0 ]; then
  TMPIMG=$(mktemp -d)
  case "$IMAGE" in
    *.elf|*.out)
      OBJCOPY=${RX_OBJCOPY:-$(dirname "$RX_GDB")/rx-elf-objcopy}
      "$OBJCOPY" -R '.ofs*' "$IMAGE" "$TMPIMG/image.elf"
      IMAGE="$TMPIMG/image.elf" ;;
    *.srec|*.mot|*.s19|*.s28|*.s37)
      # Drop the S3 data records in 0xFE7F5D00-0xFE7F5D7F (S1 and S2
      # records cannot reach that address).
      awk '{ if (substr($0,1,2) == "S3") {
               a = toupper(substr($0,5,8))
               if (substr(a,1,6) == "FE7F5D" && substr(a,7,1) ~ /[0-7]/) next
             }
             print }' "$IMAGE" > "$TMPIMG/image.srec"
      IMAGE="$TMPIMG/image.srec" ;;
    *)
      echo "cannot leave out the OFS area of $IMAGE; use .elf or .srec, or -o" >&2
      exit 1 ;;
  esac
fi

# An ELF file loads directly; the other formats are loaded without one.

case "$IMAGE" in
  *.elf|*.out) FILECMD=(-ex "file $IMAGE"); LOADCMD=(-ex "load") ;;
  *) FILECMD=(); LOADCMD=(-ex "load $IMAGE") ;;
esac

RUNCMD=()
if [ "$RUN" = 1 ]; then
  if [ -n "${RUN_SECONDS:-}" ]; then
    WAIT="sleep $RUN_SECONDS"
  else
    WAIT="echo 'running; press Ctrl-C to stop (the CPU halts when the session ends)'; sleep infinity"
  fi
  RUNCMD=(-ex "monitor enable_execute_on_connect"
          -ex "maint packet vCont;c:p1.1"
          -ex "monitor is_target_stopped,main"
          -ex "shell $WAIT")
fi

# The command sequence follows an e2 studio session:
# - non-stop mode: in all-stop mode the server answers E01 on connect;
# - prg_download_start_on_connect and prg_download_end bracket the flash
#   writes (the server commits them at prg_download_end);
# - the server sends the stop notification only after
#   enable_stopped_notify_on_connect, and GDB in batch mode handles it too
#   late for "continue", so the resume is sent as a raw vCont;c packet;
# - the server serves one GDB session and closes the connection when it
#   ends, so GDB disconnects instead of detaching.

"$RX_GDB" -rx-force-isa=v3 -rx-force-double-fpu -batch -nx \
  -ex "set confirm off" \
  -ex "set non-stop on" \
  "${FILECMD[@]}" \
  -ex "target extended-remote localhost:$GDB_PORT" \
  -ex "monitor set_target,$RX_DEVICE" \
  -ex "monitor configuration_complete" \
  -ex "monitor prg_download_start_on_connect" \
  "${LOADCMD[@]}" \
  -ex "monitor prg_download_end" \
  -ex "monitor reset" \
  -ex "monitor enable_stopped_notify_on_connect" \
  "${RUNCMD[@]}" \
  -ex "disconnect"

echo "flashed $SRCIMAGE (server log: $LOG)"
