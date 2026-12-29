# B0004 Connect Four Robot

A gantry that plays Connect Four. MATLAB reads the board from a webcam and picks a move. An Arduino moves the gantry and drops the chip. Built Fall 2024.

## Vision

`Code/BoardProcessing.m` takes a webcam frame, converts it to HSV, and thresholds the orange and purple chips. A checkerboard pattern maps pixel positions to a 6 x 7 board matrix.

## Solver

- `Position.m`, `Solver.m`: negamax with alpha-beta pruning on a 5 x 4 board. MATLAB port of Pascal Pons' solver.
- `PirateTest.m`: plays the 5 x 4 solver against itself.
- `MoveSorter.m`: bitmask move generation. Not used by the solver.
- The GUIs do not use this solver. They have their own move search, on a 6 x 7 board in the later versions.

## GUI

The `.mlapp` files are MATLAB App Designer versions of the interface. `GUI4.mlapp` is the most recent. `GUIMock.mlapp` and `GUI3T.mlapp` are the versions that send moves to the Arduino.

## Firmware

`Code/FinalNonCalibrated/` is the final sketch. It uses Timer4, so it needs an Arduino Mega.

- Two steppers, driven together from a timer interrupt
- One DC motor with an encoder, position controlled with PID
- One servo that releases the chip

Moves are sent at 9600 baud as `(col,row)`. After a move the servo drops the chip and both axes return to zero. The `IDEAttempt` folders are earlier versions.

## Requirements

- MATLAB with the Image Processing and Computer Vision toolboxes and USB webcam support
- Arduino IDE with the `PID_v1` library

## Other files

| Path | Contents |
|---|---|
| `Model/Model.skp` | Full assembly |
| `Model/*.stl` | Printed parts |
| `Reports/` | Screenshots of the vision tests |

## License

AGPL-3.0. See [LICENSE](LICENSE).

The solver is based on Pascal Pons' [Connect 4 solver](https://github.com/PascalPons/connect4), Copyright (C) 2017-2019 Pascal Pons, which is licensed under the AGPL-3.0.
