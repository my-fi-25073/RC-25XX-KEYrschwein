# RC-25XX-KEYrschwein

A PMW3360 trackball, a numpad and two rows of function keys. The default keymap places F13–F24 above F1–F12.

[QMK](FirmwareFiles/keyrschwein/readme.md) · [VIA](FirmwareFiles/keyrschwein/via.json)

## PCBs

| Board | Role | KiCad |
| --- | --- | --- |
| RC-2XXA | Main keyboard and trackball | [Project](KiCadFiles/RC-2XXA/RC-2XXA.kicad_pro) · [Schematic](KiCadFiles/RC-2XXA/RC-2XXA.kicad_sch) · [PCB](KiCadFiles/RC-2XXA/RC-2XXA.kicad_pcb) |
| GRAPPA-LEAF20 | 24-key function strip | [Project](KiCadFiles/GRAPPA-LEAF20/LEAF20.kicad_pro) · [Schematic](KiCadFiles/GRAPPA-LEAF20/LEAF20.kicad_sch) · [PCB](KiCadFiles/GRAPPA-LEAF20/LEAF20.kicad_pcb) |

**LEAF20 cables** — Pin order is reversed between the two PCBs on both J4 (8 pins) and J5 (7 pins).

## 3D models

Trackball holder and covers: [MF-Trackball](https://github.com/my-fi-25073/MF-Trackball)

## Licenses

- Original hardware designs by MYFI — [MIT](LICENSE)
- QMK firmware — [GNU GPL and file notices](FirmwareFiles/LICENSE.md)

Third-party materials retain their own licenses.
