# CAD design

The initial original CAD work is a parametric OpenSCAD F450-style layout in `f450_parametric_frame.scad`.

It is a geometry concept, not a complete assembly or structural design. The orange and blue blocks are placeholder flight-controller and battery envelopes. Replace these with dimensionally accurate models for the selected components.

## Required next CAD work
- Select exact frame material, thickness, arm section and fasteners.
- Add real motor, ESC, propeller, battery, GPS, camera and custom PCB models.
- Add mounting holes from component datasheets.
- Check propeller-to-frame and propeller-to-propeller clearances.
- Validate center of gravity and vibration isolation.
- Export a complete assembly STEP and editable native CAD file after verification.

Open with OpenSCAD. Render with F6. Export STL for a concept preview only. STEP export requires a CAD tool/workflow such as FreeCAD; do not submit this SCAD file as the required STEP assembly.
