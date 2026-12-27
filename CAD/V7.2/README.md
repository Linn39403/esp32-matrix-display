# V7.2 · ESP32 Matrix Display enclosure

**Print the V7.2 front and rear together.** The new hook and receiver form a matched pair. If you already have the five-hole bracket, diffuser and hardware, reuse them. Earlier shells do not have the matching latch profiles.

Download [the interactive viewer](V7.2_Viewer.html) and open the HTML file locally. It starts at **Front clip → Catch detail**. Choose **Old clip** to compare V7.1, then **Approach**, **Flex** and **Seated** to see how the hook moves. The exploded view and all sections work from the same file.

| Part | Print file | Editable geometry | Print orientation |
| --- | --- | --- | --- |
| Front with longer hook | [STL](V7.2_Front.stl) | [STEP](V7.2_Front.step) | Display face down |
| Rear with matching pocket | [STL](V7.2_Rear.stl) | [STEP](V7.2_Rear.step) | Flat back down |
| Five-hole matrix bracket, unchanged | [STL](Matrix_bracket.stl) | [STEP](Matrix_bracket.step) | Flat side down, collars up |
| Guided white 0.60 mm diffuser, unchanged | [STL](Diffuser_0.6_guided.stl) | [STEP](Diffuser_0.6_guided.step) | Smooth face down |

[Complete mechanical assembly STEP](V7.2_Assembly.step) · 135.8 × 39.6 × 37.8 mm

The standalone front files show the spring at rest for printing. The assembly shows the spring in its seated position. Use the individual STL files for slicing. The viewer adds simplified electronic parts to the mechanical assembly.

## How the latch fits

The longer front arm flexes inward as it passes the rear lip opposite screw five. Its angled shoulder springs behind the lip and stays slightly deflected to help keep the seam closed. The redesigned entrance gives the arm room near its root. The USB opening remains 8.60 × 4.60 mm with the lowered V7.1 sill. The ESP32 supports, retention tabs, screw positions and exterior dimensions are unchanged.

| Centred CAD position | V7.1 | V7.2 |
| --- | ---: | ---: |
| Hook overlap behind the lip | 0.35 mm | 0.56 mm |
| Return face angle from insertion direction | 45° | 55° |
| Lateral spring deflection while seated | 0.00 mm | 0.10 mm |
| Lateral spring travel to pass the lip | 0.35 mm | 0.66 mm |

These are nominal dimensions. The model checks geometry only. Printed holding force, release force and repeated use have not been tested. At 0.25 mm of sideways misalignment the seam may move about 0.11 mm before the catch takes load.

## PLA with a 0.4 mm nozzle

- Use the supplied orientation, 100% scale, four walls and variable line width. Start with 0.16 mm layers. For finer shoulder detail, use 0.12 mm layers around the rear lip (5–6 mm above the bed) and the front hook (31.5–33 mm above the bed).
- Check the slicer preview for two continuous extrusion lines through the spring. Start with supports off. Inspect the short overhangs at both shoulders and the USB bridge. Clear loose strands from the pocket before assembly.
- Keep the mating faces clean. A brim can help the frame stay flat. Leave the clip free of brim or support debris.

## Assembly

1. Disconnect USB. Seat the diffuser and LED matrix. Route the five leads clear of the bracket, latch and screw posts.
2. Fit the original four M3 nuts and the fifth M3 insert in the bracket. Check the insert fit before assembly. The 4.12 mm recess matches the measured insert diameter and may need adjustment for your insert. Engage all six bracket tabs and slide the bracket 9 mm toward USB.
3. Seat the ESP32 under both rear tabs. Check that its socket is centred and no solder touches the fifth screw boss.
4. Align the long outside edges of the shells. Press the halves straight together near the catch opposite screw five. Check that the seam stays seated when you let go. If it binds, check alignment and clear the pocket. Do not draw a blocked seam closed with screws.
5. Keep the edges aligned and tighten the five M3 × 16 mm screws evenly by hand. Check the plug fit before applying power.
6. To open, unplug USB and remove all five screws. Apply gentle, even separation at the USB end. Stop if the hook resists or the PLA whitens. Avoid twisting the arm or levering against the USB socket.
