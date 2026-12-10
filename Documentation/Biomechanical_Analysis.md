# Biomechanical analysis — theoretical model

## Actuation and degrees of freedom

The reported hand uses five SG90 servomotors, PLA and nylon tendons. Four independent ADC signals are mapped to five servo channels: [u4,u1,u2,u3,u4]. This linear routing has rank four. It is a control-input count, not the mechanical joint mobility. A tendon can couple multiple joint rotations; confirm the actual mechanical joint geometry and constraints from CAD.

## Joint range and kinematics

For a conventional three-phalange finger, model planar flexion as three serial links of lengths L1, L2 and L3 and relative joint angles q1, q2 and q3. Fingertip coordinates are x = L1 cos(q1) + L2 cos(q1+q2) + L3 cos(q1+q2+q3); y = L1 sin(q1) + L2 sin(q1+q2) + L3 sin(q1+q2+q3). This model is not automatically applicable to the thumb or any non-planar geometry. Measure actual lengths and joint angles before calculating trajectories and ranges. The 0–180 degree software command is not anatomical range of motion.

## Tendon transmission and torque

For an ideal constant-radius spool, tendon displacement is delta_l = r_s * theta_s (theta_s in radians). Ideal tendon tension F_t = tau_s / r_s, and joint moment tau_j = F_t * r_j, using effective moment arms in metres. A servo horn may have variable transmission geometry; friction, slack, elastic deformation and joint constraints affect performance. No measured force, effective lever arm or operating torque was supplied. Do not equate stall torque with continuous torque or use the ideal model as proof of actual grip force.

## Angular calibration and dynamics

The software maps filtered ADC reading S to a command using u = 180 * clip((S-S_straight)/(S_bent-S_straight),0,1). This is two-point interpolation. A separate multipoint calibration is necessary to validate a linear regression of angle versus sensor reading. The filter is y[n]=0.8*y[n-1]+0.2*x[n]. Nominal command slew = 1 degree / 20 ms = 50 degrees/s, giving 1.8 s for a 90-degree command change if all scheduled updates occur. This is not measured latency or physical speed. Validate motion onset latency separately from movement completion time.

## Measurements required

Use the blank geometry and joint-ROM tables in Experimental_Data. Record angle definitions, instrument and uncertainty. No joint ranges, geometric lengths, tracking errors or torque measurements are claimed here.
