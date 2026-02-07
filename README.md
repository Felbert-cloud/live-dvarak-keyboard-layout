# Prime Dvorak Live (Windows)

This tool is useful for Dvorak users who want to use Prime-style Dvorak on other Windows computers **without changing Windows keyboard settings**.

## What it does

- Runs as a temporary keyboard remapper.
- Prime Dvorak mapping is active **only while `prime-dvorak-live.exe` is running**.
- Closing the app (or pressing `Ctrl+C` in its console) restores normal QWERTY immediately.
- No AutoHotkey required.

## Run (no `.bat`)

1. Copy `prime-dvorak-live.exe` to a Windows machine.
2. Double-click `prime-dvorak-live.exe`.
3. Keep the window open while you want Prime Dvorak.
4. Close the window to return to QWERTY.

## Modify mapping

- Edit `prime_dvorak_live.cpp`.
- Rebuild the executable to apply changes.

## Rebuild on Linux

1. Download Zig `0.13.0` and extract it in this folder as:
   `zig-linux-x86_64-0.13.0`
2. Run:

```bash
./build-windows-exe.sh
```

## Notes

- Target: 64-bit Windows.
- Common shortcuts with `Ctrl`/`Alt`/`Win` are passed through unchanged.
