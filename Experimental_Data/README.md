# Experimental validation protocol — no recorded data supplied

All CSV files are empty templates, except for trial identifiers and suggested gesture labels. Replace blank fields with actual observations; never present blank or suggested values as measurements.

- Calibration: measure sensor ADC/resistance at multiple known angles within the actual motion range, during flexion and extension. Fit angle versus ADC on calibration observations and evaluate error on separate observations; report coefficients, R² and residuals. Record sensor identity and measurement method.
- Angular tracking: use synchronized video or a suitable angle measurement instrument on the human input and robotic output; compare corresponding joint angles using the same angle definition. Compute MAE = mean(abs(robot_angle - reference_angle)). Target <10 degrees. Also report sample size and per-joint results. Servo command is not a measured robotic joint angle.
- Latency: use synchronized recordings and a consistent movement-onset criterion. Record frame rate, input onset frame and output onset frame. Latency in ms = 1000*(output_frame-input_frame)/fps. Report mean, range and uncertainty; compare against <150 ms. Measure full gesture completion separately. Use a frame rate sufficient for the threshold; 300 ms serial reports cannot establish this latency.
- Gesture evaluation: suggested gestures are open hand, fist, and pointing; only report actual achieved gestures. Record independent finger motion and success criteria before testing.
- Repeatability: execute the same gesture and measure the same joint/metric for ten trials under consistent conditions. Calculate sample standard deviation and range. If several joints or gestures are evaluated, duplicate the trial rows for each condition.
- Geometry and ROM: obtain actual link lengths, effective moment arms and angles from the real CAD/model or direct measurements. Record method and uncertainty. Perform tests with the robot on a bench, clear of moving joints, under appropriate supervision; do not test loads against a person.

Add raw recordings, plots, and analysis output with clear units. No achievement of the assignment targets is asserted.
