# Family entertainment hall audio

Replaced the previous eight generated WAVs on December 12, 2026. These 18 files
are downloaded CC0 music/effects, converted or edited for the existing Windows
PCM mixer: 44,100 Hz, stereo, 16-bit PCM WAV. No new runtime library is needed.

## Downloaded sources and licenses

| Source | Creator | Download page | License |
| --- | --- | --- | --- |
| Carnival Rides | Écrivain | https://opengameart.org/content/carnival-rides | CC0 |
| Menu Music | wipics | https://opengameart.org/content/menu-music-1 | CC0 / public domain |
| Ambient horror | techiew | https://opengameart.org/content/ambient-horror | CC0 |
| Impact Sounds 1.0 | Kenney | https://kenney.nl/assets/impact-sounds | CC0 |
| Sci-fi Sounds 1.0 | Kenney | https://kenney.nl/assets/sci-fi-sounds | CC0 |
| Interface Sounds 1.0 | Kenney | https://kenney.nl/assets/interface-sounds | CC0 |
| Digital Audio | Kenney | https://kenney.nl/assets/digital-audio | CC0 |
| RPG Audio 1.0 | Kenney | https://kenney.nl/assets/rpg-audio | CC0 |

Kenney's original license files are in `licenses/`. CC0 dedication:
https://creativecommons.org/publicdomain/zero/1.0/
`sources.json` records the original file names and SHA-256 hashes.

## Game cues

| WAV | Use and source edits |
| --- | --- |
| hall_carnival_loop.wav | Scene 1: Carnival Rides, converted and joined at the loop seam |
| arcade_music_loop.wav | Scene 2: Menu Music, converted and joined at the loop seam |
| horror_room_loop.wav | Horror mode: Ambient horror, resampled and looped |
| tile_step.wav | Kenney Impact concrete footstep, short fades and level adjustment |
| soft_bump.wav | Kenney Impact soft collision, level adjustment |
| ui_click.wav | Kenney Interface click, level adjustment |
| scene_chime.wav | Kenney Interface confirmation, level adjustment |
| horror_transition.wav | Lower-pitched Interface glitch and Impact bell |
| ferris_motor.wav | 10 s: low circular motor and RPG latches |
| drop_tower.wav | 6 s: motor during the 3.6 s rise, pause, descent rush from 4.8 s and soft landing |
| swings_motor.wav | 8 s: circular motor and quiet metal rattles |
| popcorn_machine.wav | 4.5 s: RPG pot/lid sounds and edited dry Impact pops; stylized kernel effects, not a popcorn field recording |
| candy_spinner.wav | 6 s: circular spinner and quiet confirmation |
| ticket_shutter.wav | 4.5 s: motor, sliding-door and latch edits during opening (0–1.8 s) and closing (3.24–4.5 s) |
| arcade_play.wav | 3 s: layered Digital Audio game tones |
| claw_lift.wav | 3 s: small motor and latch during lift (0–1.2 s) and return (2.16–3 s) |
| prize_spin.wav | 3 s: Digital power-up and Interface glass/confirmation chimes |
| statue_magic.wav | 3 s: Digital power-up/down and Interface glass shimmer |

Music crossfades on scene/horror changes and becomes quieter during an
interaction. Each of the ten successful interactions chooses its own effect by object ID.
Effects stop on completion, when C cancels the animation, or when Tab changes scenes. Rejected E presses
do not play a cue. M still mutes every channel. The sound panel provides clickable minus, plus and
mute/unmute controls. Keyboard -/+ (also = without Shift) and numpad -/+ change
master volume in 10% steps, clamped to 0–100%. The selected percentage is shown
on screen, and mute/unmute preserves it. These controls also work during focus
animations. The bumper-car interaction and its cue were removed.

## Re-preparing the WAVs

Use `tools/prepare_game_audio.py` from the repository root. Python, NumPy and
SoundFile are needed only to prepare assets; normal builds use the committed WAVs.

Download the five Kenney ZIPs from the pages above and extract each under
`build/audio-sources/<pack-name>/`, preserving its `Audio` directory. Download the
three OpenGameArt source files into `build/audio-sources/`:

- `carnivalrides.ogg`: https://opengameart.org/sites/default/files/carnivalrides.ogg
- Save `menu_0.wav` as `menu.wav`: https://opengameart.org/sites/default/files/menu_0.wav
- Save `ambient_horror.wav` as `horror_source.wav`: https://opengameart.org/sites/default/files/ambient_horror.wav

The script resamples, layers, fades and balances these sources. It stages and
checks all 18 replacements before removing the old WAVs. Sources and staging
stay under ignored `build/` and are unnecessary for compiling/running the game.
