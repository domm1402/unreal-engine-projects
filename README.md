# COFFIN RUNAWAY

Low-poly gothic arcade physics prototype for **Unreal Engine 5.8.4**.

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
1. Install Unreal Engine **5.8.4** from the Epic Games Launcher.
2. Clone/download this repository.
3. Right-click `CoffinRunaway.uproject` and generate IDE project files.
4. Build the `CoffinRunawayEditor` target in Development Editor configuration, or open the project and accept the module build prompt.
5. In Unreal Editor, enable the **Python Editor Script Plugin**, restart if prompted.
6. Run `Scripts/BuildStarterContent.py` from Tools > Execute Python Script.
7. Open `/Game/CoffinRunaway/Maps/Runaway` and press Play.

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
This is a source starter / playable greybox, not a finished commercial game. The course is runtime-spawned primitive geometry. Barricades use rigid-body blocks, not Chaos fracture. The lid is a visual rotating panel, not a physically hinged simulation. Skeleton/gargoyle actors, Niagara sparks, audio, checkpoints, spiral/chandelier modules, polished materials and a packaged build remain future passes. Compile and test with your installed UE 5.8.4 toolchain; this hosted workflow cannot run Unreal Editor or certify a successful build.

## Repository layout
- `CoffinRunaway.uproject`
- `Config/` input and game defaults
- `Source/CoffinRunaway/` gameplay C++ and HUD
- `SourceArt/OBJ/` low-poly coffin mesh sources
- `Scripts/BuildStarterContent.py` native Blueprint/map setup
- `Docs/` implementation notes
