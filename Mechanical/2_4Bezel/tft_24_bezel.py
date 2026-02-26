"""
FreeCAD Python Script: Bezel for 2.4" TFT LCD (CH240QV68A-T-PA)
=========================================================================
Based on: 3.2" TFT bezel from "FreeCAD bezel for LCD and switches" chat

Design: Flat front plate + perimeter standoff wall
- No switch holes
- No indent
- 4x TFT mounting standoffs (matched to module hole pattern)
- 4x corner mounting bosses with #6 screw through-holes

Module: CH240QV68A-T-PA 2.4" TFT, 240xRGBx320 dots
- PCB: 42.72 x 77.18 mm
- LCD Active Area: 36.72 x 48.96 mm (offset from center)
- Mounting holes: 4x dia 3.2, spacing 36.72 x 70.56 mm

Structure (front to back):
- 3mm front plate (viewing side)
- 3mm perimeter standoff wall, 17mm tall
- TFT mounting standoffs: 6mm dia, 4mm tall (inside cavity)
- Corner mounting bosses: 8mm dia, 17mm tall, 3.5mm through-holes

To use in FreeCAD:
  1. View > Panels > Python Console
  2. Paste this entire script
  3. Press Enter

Author: Generated for Charlie @ Craasch Electric
"""

import FreeCAD as App
import Part
from FreeCAD import Vector

# ============================================================================
# MODULE DIMENSIONS - CH240QV68A-T-PA 2.4" TFT (240xRGBx320)
# ============================================================================

# PCB outline
lcd_width = 42.72           # mm (PCB width)
lcd_height = 77.18          # mm (PCB height)

# LCD Active Area: 36.72 x 48.96 mm
# A.A. is centered horizontally (3.0mm from each PCB edge)
# A.A. vertical position: bottom of A.A. is 18.36mm from PCB bottom
#   (9.21mm TFT offset + 9.15mm from TFT bottom to A.A. bottom)
# A.A. center Y = 18.36 + 48.96/2 = 42.84mm from PCB bottom
# PCB center Y = 77.18/2 = 38.59mm
# A.A. offset from PCB center = 42.84 - 38.59 = +4.25mm (toward top)
lcd_aa_width = 36.72        # mm
lcd_aa_height = 48.96       # mm
lcd_aa_offset_y = 4.25      # mm (A.A. center is this far above PCB center)

# LCD cutout (active area + 1mm clearance per side)
lcd_cutout_width = lcd_aa_width + 2.0     # 38.72 mm
lcd_cutout_height = lcd_aa_height + 2.0   # 50.96 mm

# Mounting holes: 4x dia 3.2mm
# From drawing: 3.0mm from left/right edges on both ends
# TOP (J4 side): 3.0mm from top edge
# BOTTOM (J2 side): 6.92mm from bottom edge
# Spacing X = 42.72 - 2*3.0 = 36.72mm
# Spacing Y = 77.18 - 3.0 - 6.92 = 67.26mm
# Hole pattern center Y = 6.92 + 67.26/2 = 40.55mm from PCB bottom
# PCB center Y = 77.18/2 = 38.59mm
# Hole pattern offset = 40.55 - 38.59 = +1.96mm (toward top/J4 end)
tft_mount_hole_spacing_x = 36.72   # mm
tft_mount_hole_spacing_y = 67.26   # mm
tft_mount_hole_offset_y = 1.96     # mm (hole pattern center above PCB center)
tft_mount_hole_diameter = 2.5      # mm (pilot for M3 tap into 3.2mm holes)
tft_standoff_height = 4            # mm (PCB sits this far behind front plate)
tft_standoff_diameter = 6          # mm
tft_hole_depth = 5.5               # mm (pilot hole depth)

# ============================================================================
# BEZEL DESIGN PARAMETERS
# ============================================================================

# Front plate
bezel_thickness = 3         # mm

# Border around LCD module area
bezel_border_x = 7.5        # mm (per side, gives 5mm extra total width)
bezel_border_y = 7.0         # mm (per side, gives 4mm extra total height)

# Perimeter standoff wall
standoff_width = 3          # mm (wall thickness)
standoff_height = 19        # mm (wall height behind front plate)

# Corner mounting bosses
boss_diameter = 8           # mm
boss_height = 19            # mm (same as standoff height)
boss_hole_diameter = 3.5    # mm (clearance for #6 screw)
boss_inset = 5              # mm (distance from corner)

# ============================================================================
# CALCULATED DIMENSIONS
# ============================================================================

total_width = lcd_width + (2 * bezel_border_x)
total_height = lcd_height + (2 * bezel_border_y)

# ============================================================================
# BUILD THE BEZEL
# ============================================================================

doc = App.newDocument("TFT_24_Bezel")

# --- 1. Front plate ---
front_plate = Part.makeBox(total_width, total_height, bezel_thickness)
front_plate.translate(Vector(-total_width / 2, -total_height / 2, 0))

bezel = front_plate

# --- 2. LCD cutout through front plate (offset for A.A. position) ---
lcd_cutout = Part.makeBox(lcd_cutout_width, lcd_cutout_height, bezel_thickness + 2)
lcd_cutout.translate(Vector(-lcd_cutout_width / 2, -lcd_cutout_height / 2 + lcd_aa_offset_y, -1))

bezel = bezel.cut(lcd_cutout)

# --- 3. Perimeter standoff wall ---
# Outer wall box
outer_wall = Part.makeBox(total_width, total_height, standoff_height)
outer_wall.translate(Vector(-total_width / 2, -total_height / 2, bezel_thickness))

# Inner cutout (hollow it out)
inner_width = total_width - (2 * standoff_width)
inner_height = total_height - (2 * standoff_width)
inner_cutout = Part.makeBox(inner_width, inner_height, standoff_height + 2)
inner_cutout.translate(Vector(-inner_width / 2, -inner_height / 2, bezel_thickness - 1))



wall = outer_wall.cut(inner_cutout)
bezel = bezel.fuse(wall)

# --- 4. TFT mounting standoffs (offset for asymmetric hole pattern) ---
tft_mount_positions = [
    (-tft_mount_hole_spacing_x / 2, -tft_mount_hole_spacing_y / 2 + tft_mount_hole_offset_y),
    ( tft_mount_hole_spacing_x / 2, -tft_mount_hole_spacing_y / 2 + tft_mount_hole_offset_y),
    (-tft_mount_hole_spacing_x / 2,  tft_mount_hole_spacing_y / 2 + tft_mount_hole_offset_y),
    ( tft_mount_hole_spacing_x / 2,  tft_mount_hole_spacing_y / 2 + tft_mount_hole_offset_y),
]

for x, y in tft_mount_positions:
    # Standoff cylinder
    standoff = Part.makeCylinder(tft_standoff_diameter / 2, tft_standoff_height)
    standoff.translate(Vector(x, y, bezel_thickness))
    bezel = bezel.fuse(standoff)

    # Pilot hole (from back, into standoff and front plate)
    pilot = Part.makeCylinder(tft_mount_hole_diameter / 2, tft_hole_depth)
    pilot.translate(Vector(x, y, bezel_thickness + tft_standoff_height - tft_hole_depth))
    bezel = bezel.cut(pilot)

# --- 5. Corner mounting bosses ---
boss_positions = [
    (-total_width / 2 + boss_diameter / 2,
     -total_height / 2 + boss_diameter / 2),
    ( total_width / 2 - boss_diameter / 2,
     -total_height / 2 + boss_diameter / 2),
    (-total_width / 2 + boss_diameter / 2,
      total_height / 2 - boss_diameter / 2),
    ( total_width / 2 - boss_diameter / 2,
      total_height / 2 - boss_diameter / 2),
]

for x, y in boss_positions:
    # Boss cylinder
    boss = Part.makeCylinder(boss_diameter / 2, boss_height)
    boss.translate(Vector(x, y, bezel_thickness))
    bezel = bezel.fuse(boss)

    # Through-hole for mounting screw (all the way through)
    boss_hole = Part.makeCylinder(boss_hole_diameter / 2, boss_height + bezel_thickness + 2)
    boss_hole.translate(Vector(x, y, -1))
    bezel = bezel.cut(boss_hole)

# ============================================================================
# CREATE THE FREECAD PART - BEZEL
# ============================================================================

bezel_obj = doc.addObject("Part::Feature", "TFT_24_Bezel")
bezel_obj.Shape = bezel

# Set bezel color (dark gray)
if hasattr(bezel_obj, 'ViewObject'):
    bezel_obj.ViewObject.ShapeColor = (0.15, 0.15, 0.15)
    bezel_obj.ViewObject.Transparency = 0

# ============================================================================
# REFERENCE MODEL - PCB (separate layer)
# ============================================================================
# PCB sits on top of the standoffs, face down (display faces front plate)
# PCB bottom (component side) faces outward at Z = bezel_thickness + tft_standoff_height
# PCB top (display side) faces the front plate

pcb_thickness = 1.6  # mm
pcb_z = bezel_thickness + tft_standoff_height  # Where PCB bottom meets standoffs

# PCB slab
pcb = Part.makeBox(lcd_width, lcd_height, pcb_thickness)
pcb.translate(Vector(-lcd_width / 2, -lcd_height / 2, pcb_z))

# Subtract mounting holes (4x dia 3.2mm through PCB)
pcb_hole_dia = 3.2  # mm (actual hole size on module)

for x, y in tft_mount_positions:
    hole = Part.makeCylinder(pcb_hole_dia / 2, pcb_thickness + 2)
    hole.translate(Vector(x, y, pcb_z - 1))
    pcb = pcb.cut(hole)

pcb_obj = doc.addObject("Part::Feature", "TFT_Module_PCB")
pcb_obj.Shape = pcb

# Set PCB color (green, semi-transparent so you can see standoff alignment)
if hasattr(pcb_obj, 'ViewObject'):
    pcb_obj.ViewObject.ShapeColor = (0.0, 0.5, 0.0)
    pcb_obj.ViewObject.Transparency = 50

doc.recompute()

try:
    import FreeCADGui
    FreeCADGui.ActiveDocument.ActiveView.fitAll()
except Exception:
    pass

# ============================================================================
# PRINT SUMMARY
# ============================================================================

print(f"\nBezel dimensions: {total_width:.2f}mm x {total_height:.2f}mm x {bezel_thickness}mm")
print(f"Perimeter standoff: {standoff_width}mm wall thickness x {standoff_height}mm height")
print(f"Total depth: {bezel_thickness + standoff_height}mm")
print(f"Mounting bosses: {boss_diameter}mm diameter x {boss_height}mm height at 4 corners")
print(f"Boss mounting holes: {boss_hole_diameter}mm diameter (through-hole for #6 screws)")
print(f"TFT cutout: {lcd_cutout_width:.2f}mm x {lcd_cutout_height:.2f}mm")
print(f"  Cutout offset Y: {lcd_aa_offset_y:.2f}mm (active area not centered on PCB)")
print(f"TFT PCB size: {lcd_width}mm x {lcd_height}mm")
print(f"TFT mounting standoffs: {tft_standoff_diameter}mm diameter x {tft_standoff_height}mm height")
print(f"TFT mounting holes: {tft_mount_hole_diameter}mm dia x {tft_hole_depth}mm deep")
print(f"  Spacing: {tft_mount_hole_spacing_x:.2f}mm x {tft_mount_hole_spacing_y:.2f}mm")
print(f"  Hole pattern offset Y: {tft_mount_hole_offset_y:.2f}mm (3mm from top, 6.92mm from bottom)")
print(f"\nDimensions based on CH240QV68A-T-PA datasheet:")
print(f"  - PCB: {lcd_width}mm x {lcd_height}mm")
print(f"  - LCD A.A.: {lcd_aa_width}mm x {lcd_aa_height}mm")
print(f"  - Mounting holes: 4x dia 3.2, 3mm from top/sides, 6.92mm from bottom")
print("2.4\" TFT bezel created successfully!")
