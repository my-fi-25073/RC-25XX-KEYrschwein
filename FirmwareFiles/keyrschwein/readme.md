# RC-25XX-KEYrschwein firmware

[VIA · Keyrschwein](via.json) · [Default keymap](keymaps/default/keymap.c)

Only the RC-2XXA board needs flashing. It also scans the LEAF20 function keys.

## Trackball

- **Hold Wheel** — scroll while held
- **Hold Snipe** — slow the pointer for precise movement
- **Set Pointer** — return to pointer mode

VIA’s **Trackball** menu sets the mode for each layer. Horizontal and vertical scrolling have independent direction settings.

## QMK

`qmk_firmware/keyboards/myfi/keyrschwein/`

```sh
qmk compile -kb myfi/keyrschwein -km default
```
