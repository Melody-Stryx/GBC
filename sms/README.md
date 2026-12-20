# Sega Master System port

This is the Master System target of the AQWorlds single-player demake. The original Game Boy Color prototype remains in the repository root as `hello.c`.

## Build

The SMS target uses **devkitSMS / SMSlib** with SDCC.

1. Install **SDCC 4.2 or newer**.
2. Clone [devkitSMS](https://github.com/sverx/devkitSMS) into the project root, next to the `sms/` directory. The build uses `SMSlib/src/SMSlib.h`, `SMSlib/src/peep-rules.txt`, `SMSlib/SMSlib.lib` and `crt0/crt0_sms.rel`.
3. Put devkitSMS's `makesms` utility on PATH.
4. On Windows, run `build.bat` from this directory. If devkitSMS is elsewhere, set the `SMSLIB` and `CRT0` environment variables first.
5. On systems with GNU Make, run:

```sh
make SMSLIB=/path/to/devkitSMS/SMSlib CRT0=/path/to/devkitSMS/crt0/crt0_sms.rel
```

The build produces `aqworlds.sms`. If SDCC or makesms is not on PATH, set `SDCC` or `MAKESMS` in the make command.

## Controls

- D-pad: move one tile at a time.
- Button 1: skip the intro, interact with Dogear, select a nearby Slime.
- Button 2: Warrior skill (20 mana, cooldown).
- The Master System controller has no dedicated Start button, so Button 1 replaces Start for skipping the opening.

## Current port status

- 256×192 Master System playfield, 32×24 background tiles.
- Separate Master System background and sprite palettes.
- Rebuilt tile and sprite graphics in the Master System 4bpp format.
- Opening narration remains in two separate sequences and retains the supplied spelling.
- Swordhaven title sequence, lightning strike, fall, rock impact and dust landing.
- Newbie forest map, player movement, Dogear interaction and the Jars of Slime quest.
- Real-time combat: both player and Slimes auto-attack on a two-second cadence. Button 2 uses the prototype Warrior skill.
- PAL timing is used (50 Hz). Set `ATTACK_TICKS` to 120 for a 60 Hz NTSC build.

## Accuracy notes

The story order, narration and Dogear quest requirements follow the AQW references linked in the source. The pixel art, exact scene timing, map layout, combat damage, HP, respawn delay and guaranteed quest drop are demake implementation choices. The prototype quest reward is 50 Gold and 50 XP.

This is a first hardware port, not a finished recreation. It has not yet been compiled or run in a Master System emulator.
