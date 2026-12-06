// ============================================================================
// Robotic Arm 3-Axis — ESP32-C3 Optimized Parametric 3D Models (OpenSCAD)
// ============================================================================
// Designed for support-free FDM 3D printing (0.2mm layer height, 20% infill).
// Select which part to export by setting `PART` via CLI: -D 'PART="base"'
//
// Parts:
//   "base"       -> 01_base_housing.stl       (Base + ESP32-C3 + DC Jack + Cap bay)
//   "turntable"  -> 02_turntable_plate.stl    (Rotating plate + Joint 1 servo tower)
//   "arm1"       -> 03_arm_link1.stl          (Lower arm link + Joint 2 servo mount)
//   "arm2"       -> 04_arm_link2.stl          (Upper arm link + Claw servo mount)
//   "claw"       -> 05_claw_jaw.stl           (Gripper finger for Servo 4)
//   "magnet"     -> 06_magnet_holder.stl      (Interchangeable 10x3mm magnet head)
//   "cover"      -> 07_base_bottom_cover.stl  (Bottom lid + counterweight pocket)
//   "assembly"   -> Preview all parts assembled
// ============================================================================

PART = "assembly";
$fn = 72;

// FDM print clearance
TOL = 0.3;

// SG90 / MG90S Servo dimensions (mm)
SERVO_L = 22.8 + TOL * 2;     // 23.4
SERVO_W = 12.2 + TOL * 2;     // 12.8
SERVO_H = 22.5;
SERVO_FLANGE_L = 32.5;
SERVO_SCREW_DIST = 27.8;
SERVO_SCREW_D = 1.9;          // M2 self-tapping pilot hole
HORN_SHAFT_D = 5.4;
HORN_ARM_L = 18.5;
HORN_ARM_W = 5.4;
HORN_DEPTH = 2.2;

// Base dimensions
BASE_OD = 96;
BASE_WALL = 3.2;
BASE_ID = BASE_OD - BASE_WALL * 2;
BASE_H = 38;

// Arm dimensions
ARM_LEN = 95;                 // Center-to-center pivot distance
ARM_W = 26;
ARM_T = 10;

// ============================================================================
// Helper Modules
// ============================================================================
module sg90_cutout(depth = 26) {
    // Main rectangular body cutout
    cube([SERVO_L, SERVO_W, depth], center = true);
    // Two M2 mounting screw pilot holes
    for (sx = [-1, 1]) {
        translate([sx * SERVO_SCREW_DIST / 2, 0, 0])
            cylinder(d = SERVO_SCREW_D, h = depth, center = true);
    }
}

module servo_horn_recess(depth = HORN_DEPTH) {
    // Center shaft hole through full part
    cylinder(d = HORN_SHAFT_D, h = 40, center = true);
    // Recessed horn pocket on bottom face (z = 0..depth)
    translate([0, 0, depth / 2 - 0.05]) {
        cylinder(d = 7.4, h = depth + 0.1, center = true);
        translate([HORN_ARM_L / 2 - 2.5, 0, 0])
            hull() {
                cylinder(d = HORN_ARM_W, h = depth + 0.1, center = true);
                translate([HORN_ARM_L - 6, 0, 0])
                    cylinder(d = 3.8, h = depth + 0.1, center = true);
            }
    }
}

module rounded_bar(len, w, t) {
    hull() {
        cylinder(d = w, h = t);
        translate([len, 0, 0])
            cylinder(d = w, h = t);
    }
}

// ============================================================================
// Part 1: Base Housing (Optimized for ESP32-C3 + External 5V DC Jack + Cap)
// ============================================================================
module base_housing() {
    difference() {
        union() {
            // Outer cylindrical shell
            cylinder(d = BASE_OD, h = BASE_H);

            // Top chamfered lip
            translate([0, 0, BASE_H - 2])
                cylinder(d1 = BASE_OD, d2 = BASE_OD - 1.6, h = 2);
        }

        // Hollow interior cavity (open at bottom for easy wiring, top deck closed)
        translate([0, 0, -0.1])
            cylinder(d = BASE_ID, h = BASE_H - 3.2 + 0.1);

        // Top deck recessed seat for turntable rim
        translate([0, 0, BASE_H - 1.5])
            cylinder(d = BASE_ID + 1.5, h = 2);

        // Center Servo 1 (Base) cutout through top deck
        translate([0, 0, BASE_H - 4])
            sg90_cutout(16);

        // Wire pass-through slot next to Base Servo
        translate([0, -16, BASE_H - 4])
            hull() {
                translate([-6, 0, 0]) cylinder(d = 6, h = 12, center = true);
                translate([6, 0, 0])  cylinder(d = 6, h = 12, center = true);
            }

        // Rear cutout: 5.5x2.1mm DC Barrel Jack (external 5V power supply)
        translate([0, -BASE_OD / 2, 13])
            rotate([90, 0, 0])
                cylinder(d = 8.4, h = 12, center = true);

        // Side cutout: ESP32-C3 SuperMini USB-C programming port
        translate([BASE_OD / 2, 0, 9.5])
            rotate([0, 90, 0])
                hull() {
                    translate([0, -3.5, 0]) cylinder(d = 5.5, h = 12, center = true);
                    translate([0,  3.5, 0]) cylinder(d = 5.5, h = 12, center = true);
                }

        // Bottom rim M3 screw holes (4x)
        for (a = [45, 135, 225, 315]) {
            rotate([0, 0, a])
                translate([BASE_ID / 2 - 4, 0, -0.1])
                    cylinder(d = 2.8, h = 10);
        }
    }

    // Internal stiffening ribs + turntable support pads (8x)
    for (a = [0:45:315]) {
        rotate([0, 0, a])
            translate([BASE_ID / 2 - 3.5, -2, 0])
                cube([4, 4, BASE_H - 3.2]);
    }

    // 4x M3 bottom-cover screw bosses
    for (a = [45, 135, 225, 315]) {
        rotate([0, 0, a])
            translate([BASE_ID / 2 - 4, 0, 0])
                difference() {
                    cylinder(d = 7.5, h = 10);
                    translate([0, 0, -0.1]) cylinder(d = 2.7, h = 10.2);
                }
    }

    // Reinforced Servo 1 top mounting boss (fused flush to underside of top deck)
    translate([0, 0, BASE_H - 5.2])
        difference() {
            cube([36, 18, 5.4], center = true);
            sg90_cutout(12);
        }
}

// ============================================================================
// Part 2: Turntable Plate + Joint 1 Servo Tower
// ============================================================================
module turntable_plate() {
    DISC_D = 92;
    DISC_H = 4.2;
    TOWER_H = 34;

    difference() {
        union() {
            // Main rotating disc
            cylinder(d = DISC_D, h = DISC_H);

            // Joint 1 Servo housing tower (centered X, offset slightly for balance)
            translate([-14, -10, DISC_H - 0.1])
                cube([28, 22, TOWER_H]);

            // Fillet gussets reinforcing the tower-to-disc junction
            for (sx = [-14, 10]) {
                translate([sx, -18, DISC_H - 0.1])
                    cube([4, 8, 12]);
                translate([sx, 12, DISC_H - 0.1])
                    cube([4, 8, 12]);
            }
        }

        // Bottom SG90 servo horn recess (mounts onto Base Servo)
        servo_horn_recess(HORN_DEPTH);

        // Joint 1 Servo pocket (horizontal shaft pointing +Y)
        translate([0, 1, DISC_H + TOWER_H - 12])
            rotate([90, 0, 0])
                sg90_cutout(28);

        // Cable routing slot behind tower down into base
        translate([0, -24, -0.1])
            hull() {
                translate([-7, 0, 0]) cylinder(d = 6, h = DISC_H + 1);
                translate([7, 0, 0])  cylinder(d = 6, h = DISC_H + 1);
            }
    }
}

// ============================================================================
// Part 3: First Arm Link (Joint 1 -> Joint 2)
// ============================================================================
module arm_link1() {
    difference() {
        union() {
            // Main reinforced link body
            rounded_bar(ARM_LEN, ARM_W, ARM_T);

            // Integrated Servo 3 (Joint 2) mounting cradle at far end
            translate([ARM_LEN, 0, ARM_T / 2])
                cube([36, 20, ARM_T], center = true);
        }

        // Weight-reduction slot in the middle (leaves 5mm top/bottom structural walls)
        translate([22, 0, -0.1])
            hull() {
                cylinder(d = 12, h = ARM_T + 1);
                translate([ARM_LEN - 46, 0, 0])
                    cylinder(d = 12, h = ARM_T + 1);
            }

        // Bottom pivot: SG90 horn recess (connects to Joint 1 Servo)
        servo_horn_recess(HORN_DEPTH);

        // Top end: Servo 3 (Joint 2) cutout
        translate([ARM_LEN, 0, ARM_T / 2])
            sg90_cutout(ARM_T + 4);

        // Wire guide notch along top edge
        translate([ARM_LEN / 2, ARM_W / 2 - 1.2, ARM_T - 2])
            cube([ARM_LEN - 36, 3.2, 4.5], center = true);
    }
}

// ============================================================================
// Part 4: Second Arm Link (Joint 2 -> Claw / Magnet Head)
// ============================================================================
module arm_link2() {
    difference() {
        union() {
            // Main reinforced link body
            rounded_bar(ARM_LEN, ARM_W, ARM_T);

            // Front Servo 4 (Claw) mounting flange
            translate([ARM_LEN, 0, ARM_T / 2])
                cube([36, 20, ARM_T], center = true);

            // Lower bracket lip for fixed jaw / magnet attachment
            translate([ARM_LEN - 6, -ARM_W / 2 - 4, 0])
                cube([24, 6, ARM_T]);
        }

        // Weight-reduction cutout
        translate([22, 0, -0.1])
            hull() {
                cylinder(d = 12, h = ARM_T + 1);
                translate([ARM_LEN - 46, 0, 0])
                    cylinder(d = 12, h = ARM_T + 1);
            }

        // Elbow pivot: SG90 horn recess (connects to Joint 2 Servo)
        servo_horn_recess(HORN_DEPTH);

        // Tip: Servo 4 (Claw) cutout
        translate([ARM_LEN, 0, ARM_T / 2])
            sg90_cutout(ARM_T + 4);

        // Mounting hole on lower bracket lip (M3)
        translate([ARM_LEN + 6, -ARM_W / 2 - 1, ARM_T / 2])
            rotate([90, 0, 0])
                cylinder(d = 3.2, h = 10, center = true);
    }
}

// ============================================================================
// Part 5: Parallel Geared Gripper Jaw (Print x2 — Flat + V-groove multi-grip)
// ============================================================================
module claw_jaw() {
    JAW_L = 44;
    JAW_H = 7;
    difference() {
        union() {
            // Pivot hub with integrated gear teeth sector for synchronized dual-jaw grip
            cylinder(d = 16, h = JAW_H);
            for (a = [-55:22:55]) {
                rotate([0, 0, a])
                    translate([8.2, 0, JAW_H / 2])
                        cube([2.6, 2.2, JAW_H], center = true);
            }
            // Offset parallel arm
            translate([0, -2, 0])
                rounded_bar(JAW_L - 10, 10, JAW_H);
            // Wide flat + V-groove gripping pad (keeps contact parallel on cubes & cylinders)
            translate([JAW_L - 10, -7, 0])
                cube([18, 12, JAW_H + 3]);
        }
        // SG90 horn recess at pivot
        servo_horn_recess(HORN_DEPTH);
        // Anti-slip serrations + V-groove for round objects on inner pad face
        for (i = [0:4]) {
            translate([JAW_L - 8 + i * 3.5, -7.2, -0.1])
                cylinder(d = 2.0, h = JAW_H + 3.5);
        }
        translate([JAW_L - 1, -7.2, (JAW_H + 3) / 2])
            rotate([0, 0, 45])
                cube([4.5, 4.5, JAW_H + 4], center = true);
    }
}

// ============================================================================
// Part 6: Quick-Swap Magnet Holder Head (Ø10x3mm Neodymium Magnet)
// ============================================================================
module magnet_holder() {
    difference() {
        union() {
            // Universal quick-swap mounting flange
            rounded_bar(38, 14, 6);
            // Rounded magnet housing block
            translate([38, 0, 0])
                cylinder(d = 22, h = 12);
        }
        // Dual M3 quick-swap holes
        cylinder(d = 3.2, h = 20, center = true);
        translate([12, 0, 0]) cylinder(d = 3.2, h = 20, center = true);
        // Recessed Ø10.4 x 3.5mm neodymium magnet pocket on bottom
        translate([38, 0, -0.1])
            cylinder(d = 10.4, h = 3.6);
    }
}

// ============================================================================
// Part 8: Curved Cylinder / Bottle Gripper Jaw (Print x2)
// ============================================================================
module curved_jaw() {
    JAW_H = 8;
    difference() {
        union() {
            cylinder(d = 16, h = JAW_H);
            // Curved crescent finger for gripping cylindrical/spherical objects (Ø15-45mm)
            translate([26, 12, 0])
                difference() {
                    cylinder(d = 54, h = JAW_H);
                    translate([0, 0, -0.1]) cylinder(d = 40, h = JAW_H + 1);
                    translate([-30, 6, -0.1]) cube([60, 30, JAW_H + 1]);
                    translate([16, -30, -0.1]) cube([20, 60, JAW_H + 1]);
                }
        }
        servo_horn_recess(HORN_DEPTH);
    }
}

// ============================================================================
// Part 9: Universal Pen / Marker / Stylus Holder (Ø8-12mm + M3 clamp screw)
// ============================================================================
module pen_holder() {
    H = 22;
    difference() {
        union() {
            // Quick-swap mounting bar
            rounded_bar(32, 14, 7);
            // Vertical pen clamp barrel
            translate([34, 0, 0])
                cylinder(d = 20, h = H);
            // Clamp screw boss
            translate([44, 0, H / 2])
                cube([8, 10, 12], center = true);
        }
        // Dual M3 quick-swap holes
        cylinder(d = 3.2, h = 20, center = true);
        translate([12, 0, 0]) cylinder(d = 3.2, h = 20, center = true);
        // Through-hole for pen / stylus (Ø12.6mm)
        translate([34, 0, -0.1])
            cylinder(d = 12.6, h = H + 1);
        // Side M3 thumbscrew hole to lock pen tightly
        translate([44, 0, H / 2])
            rotate([0, 90, 0])
                cylinder(d = 2.8, h = 16, center = true);
    }
}

// ============================================================================
// Part 10: Mini Camera / Ultrasonic Sensor / Laser Universal Mount
// ============================================================================
module sensor_mount() {
    difference() {
        union() {
            // Quick-swap mounting arm
            rounded_bar(28, 14, 6);
            // Universal L-bracket plate (36x24mm)
            translate([28, -18, 0])
                cube([5, 36, 24]);
        }
        // Dual M3 quick-swap holes
        cylinder(d = 3.2, h = 20, center = true);
        translate([12, 0, 0]) cylinder(d = 3.2, h = 20, center = true);
        // Universal M2/M3 mounting slots (fits HC-SR04, ESP32-CAM, laser diode)
        for (sy = [-11, 0, 11]) {
            translate([30.5, sy, 14])
                rotate([0, 90, 0])
                    cylinder(d = 3.2, h = 10, center = true);
        }
    }
}

// ============================================================================
// Part 7: Base Bottom Cover (with Counterweight Pocket & Ventilation)
// ============================================================================
module base_bottom_cover() {
    difference() {
        union() {
            cylinder(d = BASE_OD, h = 3.0);
            // Alignment ring that slips into base interior
            translate([0, 0, 2.9])
                difference() {
                    cylinder(d = BASE_ID - TOL * 2, h = 2.5);
                    translate([0, 0, -0.1])
                        cylinder(d = BASE_ID - 5, h = 3);
                }
        }
        // 4x M3 countersunk screw holes
        for (a = [45, 135, 225, 315]) {
            rotate([0, 0, a])
                translate([BASE_ID / 2 - 4, 0, -0.1]) {
                    cylinder(d = 3.3, h = 8);
                    cylinder(d1 = 6.2, d2 = 3.3, h = 1.8);
                }
        }
        // Center counterweight pocket (Ø34mm for coins/steel washers)
        translate([0, 0, 1.4])
            cylinder(d = 34, h = 4);

        // Ventilation slots
        for (a = [0, 90, 180, 270]) {
            rotate([0, 0, a])
                translate([28, 0, -0.1])
                    hull() {
                        translate([0, -5, 0]) cylinder(d = 3, h = 6);
                        translate([0,  5, 0]) cylinder(d = 3, h = 6);
                    }
        }
    }

    // ESP32-C3 SuperMini snap-in rails fused to cover floor (aligns with USB-C cutout at +X)
    translate([BASE_ID / 2 - 14, 0, 2.8]) {
        for (sy = [-1, 1]) {
            translate([0, sy * 9.8, 3])
                cube([23, 2.2, 6.2], center = true);
        }
    }

    // 470-1000uF Capacitor C-clip holder fused to cover floor (next to DC jack at -Y)
    translate([-18, -BASE_ID / 2 + 14, 2.8])
        difference() {
            cylinder(d = 14.5, h = 12);
            translate([0, 0, -0.1]) cylinder(d = 10.8, h = 12.5);
            translate([0, 7, 6]) cube([8, 10, 13], center = true);
        }
}

// ============================================================================
// Export Dispatcher
// ============================================================================
if (PART == "base")           base_housing();
else if (PART == "turntable") turntable_plate();
else if (PART == "arm1")      arm_link1();
else if (PART == "arm2")      arm_link2();
else if (PART == "claw")      claw_jaw();
else if (PART == "magnet")    magnet_holder();
else if (PART == "cover")     base_bottom_cover();
else if (PART == "curved")    curved_jaw();
else if (PART == "pen")       pen_holder();
else if (PART == "sensor")    sensor_mount();
else {
    // Assembled visual preview
    color("SlateGray") base_housing();
    translate([0, 0, BASE_H + 1]) color("SteelBlue") turntable_plate();
    translate([0, 14, BASE_H + 26]) rotate([90, -70, 0]) color("SteelBlue") arm_link1();
    translate([32, 24, BASE_H + 115]) rotate([90, 10, 0]) color("SteelBlue") arm_link2();
    translate([125, 18, BASE_H + 92]) color("Goldenrod") magnet_holder();
}
