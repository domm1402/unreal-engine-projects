# Production roadmap

## Prototype pass (in this branch)
- [x] Physics pawn and follow camera
- [x] Lid open/close handling modes
- [x] Keyboard input and restart
- [x] Procedural gothic stair greybox
- [x] Blueprint child/map creation script

## Next passes
1. Art: bevelled coffin body, hinged lid, brass handles, velvet material and decal details.
2. Feel: grounded steering assist, drift grip curve, slope-aware speed cap, collision shake and camera banking.
3. Course modules: spiral staircase, broken landing, chandelier swing, alternate routes and modular snap sockets.
4. Set dressing: low-poly skeleton crowd, gargoyles, candelabras, banners and destructible barricades.
5. Effects: Niagara sparks, dust, wood splinters, camera impulse and audio cues.
6. Game loop: checkpoints, medal times, restart flow, pause/options and finish screen.
7. QA: test 30/60/120 FPS, controller support, collision edge cases and packaged Windows build.

## Current limitations
The course is intentionally a greybox generated at runtime. Barricades use rigid-body cube actors, not Chaos fracture. The lid currently animates as a visual child panel rather than a physically hinged simulation. The project has not been compiled in this environment.
