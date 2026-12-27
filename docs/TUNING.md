# Tuning the controllers

Start with BasicFollower. On a simple track, adjust BASE_PWM for speed and the two corrections (35 and 85) for turning strength. Keep BASE_PWM and MAX_PWM in the 0–255 range.

For PIDFollower, position comes from three digital sensors, so it is a coarse estimate. The sample period is 10 ms. The controller computes:

- P = KP × error
- I = KI × accumulated error (limited)
- D = KD × change in error / elapsed seconds

Start with KI and KD set to zero. Increase KP gradually until the robot follows the line, without excessive oscillation. Add a little KD to damp oscillation. Only add KI if the robot has a persistent offset. The included gains are starting guesses, not universal calibration values. A motor's dead zone, sensor spacing and floor conditions affect performance.

## Bench checklist

With the wheels raised, cover the sensors with line-colored material (for the configured polarity). L/C/R = 1 means line detected:

| L/C/R | Expected behavior |
|---|---|
| 000 at startup | stopped |
| 010 | both wheels forward |
| 100 or 110 | left wheel slower |
| 001 or 011 | right wheel slower |
| 101 or 111 | centered position |
| 000 after a definite turn | brief search toward last side, then stop |

The PID derivative can briefly change the motor response as sensor patterns change. Check steering after it settles. Record your gains, track material, motor driver, sensors and power source when reporting a problem.

## Հայերեն ուղեցույց

1. Սկզբում փորձարկիր BasicFollower տարբերակը՝ անիվները գետնից բարձրացված։
2. Ստուգիր՝ սենսորները տարբերո՞ւմ են գիծը և հատակը։ Անհրաժեշտության դեպքում փոխիր LINE_LEVEL արժեքը։
3. Եթե շարժիչը հակառակ ուղղությամբ է պտտվում, փոխիր LEFT_REVERSED կամ RIGHT_REVERSED արժեքը։
4. PID տարբերակում սկզբում KI և KD գործակիցները դարձրու 0, աստիճանաբար կարգավորիր KP-ն։ Հետո անհրաժեշտության դեպքում ավելացրու KD-ն և KI-ն։
5. Իրական ուղու վրա փորձարկիր ցածր արագությամբ։ Գիծը կորցնելիս ռոբոտը կարճ որոնումից հետո կանգ է առնում։
