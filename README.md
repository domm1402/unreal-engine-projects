# COFFIN RUNAWAY

Low-poly gothic arcade physics prototype for **Unreal Engine 5.8.3**.

## Playable foundation
- Physics-driven coffin pawn with follow camera, speed-sensitive steering and speed FOV.
- Hold Space to close/seal the lid: heavier, lower drag, faster downhill.
- Release Space to open the lid: lighter, air-brake drag and upward lift.
- WASD drive/steer, Left Shift brake, R restart.
- In-game speed/lid HUD.
- Runtime-generated long red-carpet staircase course, stone rails, pillars, physics barricades, gap, landing and finish arch.
- Hand-authored low-poly OBJ coffin body and separate lid source meshes, imported by the editor setup script.
- Handling values editable in Blueprint defaults; lid and restart functions Blueprint-callable.

## Setup
1. Install Unreal Engine **5.8.3** from the Epic Games Launcher.
2. Install the C++ desktop development components for your IDE (the engine's C++ toolchain is required; the Editor cannot compile this module by itself).
3. Clone/download this repository and keep the `.uproject` in the project root.
4. Run `Build-CoffinRunaway-UE5.8.3.bat` from the project folder. If your engine is installed somewhere else, set `UE_58_ROOT` to its install folder first.
5. If the build succeeds, open `CoffinRunaway.uproject`.
6. In Unreal Editor, enable the **Python Editor Script Plugin**, restart if prompted.
7. Run `Scripts/BuildStarterContent.py` from Tools > Execute Python Script.
8. Open `/Game/CoffinRunaway/Maps/Runaway` and press Play.

If the build fails, open `Saved/Logs/CoffinRunawayEditor.log` or the command window output and copy the **first compiler error** (the first `error C...` or `error:` line), not the final “module could not be found” message.

The script creates native Blueprint child assets and the map. The GameMode constructs the greybox course at runtime, so no prebuilt binary assets are required in Git.

## Controls
| Key | Action |
|---|---|
| W / S | Accelerate / reverse |
| A / D | Steer |
| Hold Space | Seal lid (heavy / low drag) |
| Release Space | Open lid (air brake / lift) |
| Left Shift | Brake |
| R | Restart |

## Blueprint workflow
Open `BP_CoffinPawn` and tune the inherited handling/lid properties in Class Defaults. The parent class exposes `SetLidClosed`, `IsLidClosed`, and `RestartRun`. The script imports the supplied coffin body/lid meshes and attempts to assign them to the visual-only components. The hidden physics hull remains separate.

## Honest scope
This is a source starter / playable greybox, not a finished commercial game. The course is runtime-spawned primitive geometry. Barricades use rigid-body blocks, not Chaos fracture. The lid is a visual rotating panel, not a physically hinged simulation. Skeleton/gargoyle actors, Niagara sparks, audio, checkpoints, spiral/chandelier modules, polished materials and a packaged build remain future passes. Compile and test with your installed UE 5.8.3 toolchain; this hosted workflow cannot run Unreal Editor or certify a successful build.

## Repository layout
- `CoffinRunaway.uproject`
- `Config/` input and game defaults
- `Source/CoffinRunaway/` gameplay C++ and HUD
- `SourceArt/OBJ/` low-poly coffin mesh sources
- `Scripts/BuildStarterContent.py` native Blueprint/map setup
- `Docs/` implementation notes
