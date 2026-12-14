# CUDA N-Body Simulation

This simulation will eventually become part of [PhysicsForge](https://github.com/OpenForge-Foundation/physicsforge).

## Test formats

Each `.txt` file in [tests/inputs](tests/inputs/) starts with the number of
bodies, `N`.

| Column | Field | Meaning |
| --- | --- | --- |
| 1 | `mass` | Mass of the body |
| 2 | `x` | Initial x-coordinate |
| 3 | `y` | Initial y-coordinate |
| 4 | `z` | Initial z-coordinate |
| 5 | `vx` | Initial velocity along the x-axis |
| 6 | `vy` | Initial velocity along the y-axis |
| 7 | `vz` | Initial velocity along the z-axis |
