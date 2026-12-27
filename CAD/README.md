> **Latest enclosure · [V7.2 print files, STEP assembly and interactive viewer](V7.2/README.md)**

> Use both V7.2 shells for the updated USB opening and front latch. The files below are the original V7 revision.

# V7 PLA enclosure

The assembled case measures **135.8 × 39.6 × 37.8 mm**. It fits the measured 128.6 × 31.13 × 14.65 mm matrix, including its solder points. The ESP32-C3 sits behind the display. The USB opening measures 8 × 4.6 mm.

![Parts in assembly order, with the five-hole bracket in amber](../docs/exploded.png)

Download [V7_Viewer.html](V7_Viewer.html) and open it locally in a WebGL-enabled browser. Select **Cross-section → Screw 5 + clip** to see both sides of the USB end. **ESP32 tabs** shows how the board fits. The [assembly STEP](V7_Assembly.step) includes the housing, diffuser, bracket and hardware. The viewer adds simplified electronics for reference.

## Four parts to print

| Part | STL | STEP | Orientation |
| --- | --- | --- | --- |
| Front with integrated clip | [Print](V7_Front.stl) | [CAD](V7_Front.step) | Display face down |
| Rear with two ESP32 tabs | [Print](V7_Rear.stl) | [CAD](V7_Rear.step) | Flat back down |
| Five-hole matrix bracket | [Print](Matrix_bracket.stl) | [CAD](Matrix_bracket.step) | Flat side down, collars up |
| White 0.6 mm diffuser | [Print](Diffuser_0.6_guided.stl) | [CAD](Diffuser_0.6_guided.step) | Smooth face down, guides up |

Print one diffuser. The [0.4 mm alternatives](Optional/Diffusers/) include plain and gridded designs. The 128.50 mm end guides are a snug fit on a 128.60 mm panel. See the [fit guide](Optional/Diffusers/Print_guide.md) before choosing one.

### Check screw five before slicing

The four original positions take M3 nuts. The fifth is a round insert pocket near USB, centred **14.50 mm from the bracket's USB end** and **4.845 mm from the outer tip of the adjacent tab**. Its centre in the supplied print orientation is X 102.000, Y 4.845 mm. The matching rear screw sits 18.50 mm from the USB end of the case.

The supplied bracket reproduces the installed geometry from the V7 assembly. Its Ø4.12 mm recess is 2.88 mm deep with a Ø3.50 mm through opening. **The 4.12 mm dimension is the insert's outside diameter.** A printed hole of that size may be too loose to hold a heat-set insert. Check your insert manufacturer's pilot diameter, depth and required wall thickness. Adapt the bracket STEP if needed. The rail is only 3.30 mm thick. Check the insert cannot turn or protrude toward the LED board.

## Slicer starting points

For PLA and a 0.4 mm nozzle, use the supplied orientations at 100% scale. Start with fixed 0.20 mm layers including the first layer, four walls, five top and bottom layers, 20% gyroid infill and variable-width perimeters. Start with supports off. Inspect the USB bridge, screw recesses and thin snap arms in the slicer preview. An outer brim can help keep the front frame flat. Use white filament and a smooth build surface for the diffuser.

The snap arms flex across printed layers. Holding force and fatigue life depend on filament and print quality. Optional [case clip](Optional/Clip_test_only.stl) and [board tab](Optional/ESP32_tab_test.stl) samples are available for checking fit. Neither sample is installed in the case.

## Assembly

1. Disconnect USB. Seat the diffuser inside the front with the guides facing inward. Fit the matrix with the LEDs toward the diffuser. Route the low-profile leads through the wire opening opposite USB.
2. Fit four M3 nuts and the fifth insert in the bracket. Keep the four collars toward the rear. Engage all six tabs and slide the bracket 9 mm toward USB.
3. Rest the rear tray flat. Centre the ESP32 and press evenly until both tabs return over the PCB edges. The nominal overlap is 0.48 mm with 0.30 mm above the board. Check that the tips clear the solder joints and the USB socket lines up.
4. Keep wires clear of the posts and front clip. Bring the two shells together straight. If the seam stays open, stop and check for trapped wires or interference.
5. Once the seam is seated, hand-tighten five M3 × 16 mm socket-head screws evenly from the rear. Stop if the insert turns. Reconnect USB and check the display.
