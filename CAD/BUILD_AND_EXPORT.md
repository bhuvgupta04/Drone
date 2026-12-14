# Editable CAD and STEP export

Run `build_f450_assembly.FCMacro` in FreeCAD. The macro creates separate editable Part Design feature objects for the arms, plates, motor pads/envelopes, standoffs, and electronics envelopes, then saves a FreeCAD document and exports a STEP concept assembly.

Output paths are printed by FreeCAD and placed in the FreeCAD user data directory. Copy the generated `.FCStd` and `.step` into this repository after reviewing them.

**This is not a final manufacturable frame.** Motor, battery, camera and GNSS blocks are placeholders. Before submission, replace each envelope with the exact supplier CAD model, add fasteners/ESCs/wiring/propellers/landing gear, check propeller clearance, CG and structural loads, then regenerate and inspect the STEP.
