# Unleashed + background Countdown Timer

Builds Unleashed firmware with a countdown timer that runs from boot, so it keeps
counting and rings no matter which app is open.

It adds the **Countdown Timer** app (SD card, Apps > Tools) plus a boot-time service.

## Repo layout (all in the repo root, except the workflow)

    countdown.h
    countdown_service.c
    countdown_settings.c
    countdown.fam.in
    patch_firmware.py
    README.md
    .github/workflows/build-firmware.yml

Do NOT add a file called `application.fam` to the repo root.

## Build (from your phone)

1. Repo > **Actions** tab > enable workflows if asked.
2. **Build Unleashed + Countdown Timer** > **Run workflow**.
3. Tag box: type `unlshd-097` (or leave blank for the newest release). Run.
4. Takes roughly 10 to 20 minutes. Open the finished run and download the artifact.
   It contains a `.tgz` (for qFlipper) and a `.zip` of the update folder.

The workflow builds plain Unleashed and the countdown version, then reports the
actual flash-space cost of the timer.

If the run fails, open the failed step and send me the log text.

## Flash

- qFlipper: **Install from file** and pick the `.tgz`.
- Back up your SD card first.
- If it ever fails to boot, qFlipper > Repair restores the firmware.

## Using it

- Apps > Tools > Countdown Timer. Up/Down is 5 min, Left/Right is 1 hour (5 min to 10 h). OK starts.
- You can leave the screen. The timer keeps running and shows e.g. `42m` in the status bar.
- Reopen it to pause/resume (OK) or stop (hold OK).
- At 0 a full screen alarm appears over any app, with one ascending chime and screen wake.
  The chime repeats at a steady speed. The screen shows how long it has been sounding.
  Only OK stops it.

Keep **Settings > System > Auto Power Off** off for long timers.
