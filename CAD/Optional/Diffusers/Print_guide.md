# Tape V6 · 0.4 mm diffuser with 128.50 mm end-guide spacing

Print **one** STL. The grid and plain versions are alternatives. Each STEP file contains the corresponding solid in print orientation.

- **Diffuser_0.4_grid_128.50.stl** adds 32 × 8 cells on the inside of the diffuser. Try this to reduce light spreading between LEDs.
- **Diffuser_0.4_plain_128.50.stl** has the same snug end guides and the original open back.

## Slicing

Keep the flat face down, guides up, scale 100%. Use a smooth plate compatible with the filament, a 0.4 mm nozzle, 0.20 mm first layer and 0.20 mm remaining layers. Disable supports, raft and ironing. Check that the first two layers form a continuous white sheet.

For the two-tone grid shown in Grid_preview.png, print layers 1 and 2 in white. Change to opaque black of the same polymer before layer 3, when the nozzle starts printing at Z = 0.60 mm. Purge away from the part. The ribs, rim and guides will all be black. The STL contains geometry only. For the plain version, keep white throughout.

The ribs are 0.45 mm wide and stand 1.20 mm above the sheet. Check the slicer preview for continuous single lines forming 32 columns and 8 rows on layers 3–8. Use variable-width walls if needed. No extra loose grid is required.

## Fit

The 128.60 × 31.13 mm face, front-panel seat and four long-edge guides are unchanged. On each short end, the contact area grows from 0.80 mm to 1.30 mm thick inward. The opening tapers from 129.30 mm at entry to 128.50 mm at the narrowest point. A 128.60 mm matrix needs each guide to move outward by about 0.05 mm. The guide bases retain the original thickness to allow some flex.

Unplug USB. Test the matrix and diffuser outside the case first. Seat both ends evenly without pressing on the wires. If the sheet bows or the guide roots whiten, stop. Lightly ease just the inner contact lands or return to the earlier guided version. Never use the enclosure bolts to force the matrix into place.

The grid follows the existing V6 model with 4.019 mm horizontal and 3.891 mm vertical spacing. It leaves a nominal 0.40 mm gap to the LED plane. Actual LED spacing and optical performance have not been measured. Check for shadows on the outer rows and across module joints before closing the case. The plain version is an alternative if the grid masks any pixels.
