# Graphite-Based Flex Sensors for a Robotic Hand

Academic project in biomechanics, Yachay Tech University, Ecuador.

The project investigates homemade piezoresistive flex sensors made with 8B pencil graphite deposited on fine sandpaper and their integration into a tendon-driven, 3D-printed robotic hand.

**Authors (as listed in the supplied manuscript):** Dennis Benavides, Eduardo Armas and Steeven Eugenio. Confirm the final author list before submission.

## Current implementation

Arduino UNO, PCA9685, five SG90 servomotors, four active analog flex sensor inputs, PLA structure and nylon tendons. The supplied firmware couples two servo commands to one input. It does **not** yet implement five independent finger commands as required by the assignment. The supplied circuit drawing depicts five sensor symbols, so it is retained as a draft requiring reconciliation with the firmware.

| Input | PCA9685 channel |
| --- | --- |
| A0 | 5 |
| A1 | 6 |
| A2 | 7 |
| A3 | 4 and 8 |

Nominal sensor sampling: 100 Hz. PWM: 50 Hz. Two-point calibration: 100 samples per endpoint per input. Exponential filter: alpha = 0.2. Command update interval: 20 ms. Nominal command slew: 50 degrees/s. These are code parameters, not measured performance.

## Software and calibration

Open `Firmware/RoboticHand/RoboticHand.ino` in Arduino IDE with the Arduino UNO board selected. The external dependency is the Adafruit PWM Servo Driver Library (and its dependencies); Wire is part of the Arduino core. Use Serial Monitor at 9600 baud with newline termination. `R` captures the straight endpoint; `C` captures the bent endpoint. See [firmware notes](Firmware/README.md) for limitations. The firmware must be compiled and verified against the physical prototype before use; ensure safe mechanical limits and adequate servo power under instructor supervision. No feedback from the robotic joints is implemented.

## Repository structure

- [Firmware](Firmware/): commented source and control notes.
- [CAD](CAD/): four supplied STL exports; original editable CAD files are still pending.
- [Electronics](Electronics/): supplied circuit drawing and functional architecture.
- [Documentation](Documentation/): reported materials/costs, sensor fabrication notes, biomechanical model, printing parameters template, and original LaTeX manuscript draft.
- [Experimental_Data](Experimental_Data/): empty measurement templates and validation protocol.
- [Media](Media/): location for actual photos and demonstration video (not supplied).

## Validation and limitations

Assignment targets: latency <150 ms, mean absolute angular error <10 degrees, at least three gestures and ten repeatability trials. No measured results were supplied for this package; blank CSV entries are not results. See [validation protocol](Experimental_Data/README.md). The current prototype is a teaching/research demonstrator, not a clinically validated medical device.

Reported material cost: USD 66.86 (sensor materials and tools: 6.35; robotic hand: 60.51). See [BOM](Documentation/Bill_of_Materials.csv).

Before final submission: add the missing editable CAD sources and confirm the STL set is complete, reconcile the wiring, verify the fifth independent input or disclose the limitation, add real measurements and the final paper PDF. See [submission checklist](SUBMISSION_CHECKLIST.md). Confirm permission and attribution for third-party CAD assets before public upload.
