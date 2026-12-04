# Controls and tuning

- W / S: forward and reverse force
- A / D: yaw torque; steering is speed-scaled
- Hold Space: lid sealed, higher mass and lower drag
- Release Space: lid open, lower mass, increased drag and lift
- Left Shift: brake
- R: reset to run start

Tune the pawn through the exposed properties on `ACoffinPawn` or its Blueprint child. Start with DriveForce 220000, SteeringTorque 1050000, MaxSpeed 5200, ClosedMass 280, OpenMass 125, OpenDrag 1.25 and OpenLift 65000. These are first-pass tuning values, not final handling.
