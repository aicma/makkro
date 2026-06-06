# makkro firmware — setup & build instructions

## 1. Install QMK

```sh
brew install qmk/qmk/qmk
qmk setup
```

Accept the defaults. QMK clones into `~/qmk_firmware` by default.

## 2. Copy keyboard files

```sh
cp -r /path/to/makkro/qmk/makkro ~/qmk_firmware/keyboards/makkro
```

## 3. Verify pin assignments

Open `keyboards/makkro/info.json` and confirm every `GP*` number matches your PCB routing:

| Signal | Default pin | Schematic net |
|---|---|---|
| ROW1 | GP4 | ROW1 |
| ROW2 | GP5 | ROW2 |
| ROW3 | GP6 | ROW3 |
| ROW4 | GP7 | ROW4 |
| COL1 | GP8 | COL1 |
| COL2 | GP9 | COL2 |
| COL3 | GP10 | COL3 |
| ENC1 A | GP0 | RE1A |
| ENC1 B | GP1 | RE1B |
| ENC2 A | GP2 | RE2A |
| ENC2 B | GP3 | RE2B |
| ENC3 A | GP26 | RE3A |
| ENC3 B | GP27 | RE3B |
| LED data | GP28 | LED_CTRL |

> Cross-reference with the KiCAD PCB (`4x4makro.kicad_pcb`) to get the actual net → pad → MCU-pin mapping.

## 4. Build

```sh
cd ~/qmk_firmware
qmk compile -kb makkro -km default
```

The output `.uf2` file will appear in `~/qmk_firmware/.build/`.

## 5. Flash

1. Hold the **BOOT** button on the RP2040 while plugging in USB (or double-tap reset).
2. A `RPI-RP2` drive mounts on your Mac.
3. Drag the `.uf2` file onto the drive — it reboots automatically.

## 6. Tune encoder resolution

If the encoders skip steps or fire twice per click, edit `config.h`:

```c
#define ENCODER_RESOLUTION 4  // try 2 if it doubles, 1 if it misses
```

## 7. Optional: enable Via

Uncomment in `rules.mk`:

```makefile
VIA_ENABLE = yes
```

Then load the keyboard in [Via](https://usevia.app) to remap keys without reflashing.

## 8. Customise the keymap

Edit `keymaps/default/keymap.c`:

- Change `KC_1`–`KC_9` to any [QMK keycodes](https://docs.qmk.fm/keycodes).
- Add layers with `MO(n)`, `TG(n)`, or `DF(n)`.
- The `encoder_update_user` function controls what each encoder does per layer.
