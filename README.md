# B0004 · Connect Four Robot

A gantry robot that plays Connect Four against a human. Fall 2024.

- **Vision** — `BoardProcessing.m` grabs webcam frames, converts to HSV and thresholds orange vs. purple chips to read board state
- **Solver** — a negamax + alpha-beta engine for a 5 × 4 board (`Position.m`, `Solver.m`, `MoveSorter.m`), based on Pascal Pons' [Connect 4 solver](https://github.com/PascalPons/connect4)
- **UI** — nine MATLAB App Designer iterations (`GUI.mlapp` → `GUI_V21.mlapp`)
- **Firmware** — four Arduino sketches, ending at `FinalNonCalibrated`
- `Model/` — 40 printed parts: cartridge plates, belt clamps and tensioners, gantry holders, idler mounts, cable-chain fittings, camera holder foot, chip disk

<sub>MATLAB · Arduino · SketchUp · DRV8825 drivers · Oct 2024 – Mar 2025</sub>

## Credits and license

The solver is based on Pascal Pons' [Connect 4 solver](https://github.com/PascalPons/connect4)
(Copyright (C) 2017-2019 Pascal Pons), rewritten in MATLAB for a smaller board. The original
is licensed under the AGPL-3.0, so this project is too. See [LICENSE](LICENSE).
