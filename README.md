# The Legend of Edgar for ArcaOS / OS/2

A 2D platform game: Edgar, a young knight, sets out to find his missing father.
By Parallel Realities; upstream source: https://github.com/riksweeney/edgar (version 1.38).
This is an SDL 3 port for ArcaOS.

## Controls

| Key | Action |
|---|---|
| Left / Right | walk |
| Up / Down | climb, choose |
| Space | jump, next dialog |
| Left Ctrl | attack |
| Left Alt | block |
| C | interact |
| A | use item |
| Z | inventory |
| , / . | previous / next item |
| P or Esc | pause and menu |
| Enter | choose in menus |
| Alt+Enter (or F12) | full screen / window |
| F10 | screenshot |
| Ctrl+X | quit |

## Where your files are kept

* Saved games and medals: `%HOME%\.local\share\edgar`
* Settings: `%HOME%\.config\edgar`

Updating or removing the game does not touch them.

## Running

Run `edgar.exe` from its own folder. Needs the kLIBC runtime (`libcn0`, `libgcc1`) and zlib.
The SDL 3 DLLs are in the release zip.

## Building

Needs GCC for OS/2 and the SDL3 tree in `LIBs/LIB-SDL3` next to this repository
(see `SDL3DIR` in `Makefile.os2`). Check out the `data` folder with Unix line endings.

    compile.cmd     builds edgar.exe and pak.exe, log in compile.log
    makepak.cmd     packs the game data into edgar.pak, log in pak.log

## Status

Tried only in an ArcaOS virtual machine: start, tutorial map, menu, Alt+Enter and Ctrl+X.
A full play-through, sound output, joystick and saved games have not been tested.
English only: the translations in `locale` are not compiled.
SDL 3 for OS/2 is still an alpha port.

## Licence

Code: GNU GPL version 2 or later, see `doc/license`. Music and sounds have their own
licences, see `doc/music_and_sound_licences`.
