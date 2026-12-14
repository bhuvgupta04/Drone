// Original parametric F450-style layout concept for the Drone project.
// Units: mm. This is a layout/proportion model, NOT a structural or flight-certified frame.
// Review motor/propeller clearances, material strength, fasteners and vibration before fabrication.
$fn=48;
arm_span=450; arm_width=18; arm_height=8;
center_plate=110; plate_thickness=3; motor_mount_d=28; motor_hole_spacing=16;
motor_radius=arm_span/2-25;
module arm(angle){
  rotate([0,0,angle]) translate([center_plate/2,-arm_width/2,0])
    cube([motor_radius-center_plate/2,arm_width,arm_height]);
}
module motor_mount(angle){
  rotate([0,0,angle]) translate([motor_radius,0,arm_height])
    difference(){
      cylinder(h=3,d=motor_mount_d);
      for(x=[-motor_hole_spacing/2,motor_hole_spacing/2])
        for(y=[-motor_hole_spacing/2,motor_hole_spacing/2])
          translate([x,y,-1]) cylinder(h=5,d=3.2);
      translate([0,0,-1]) cylinder(h=5,d=8);
    }
}
module center_plate(z){
  translate([0,0,z]) difference(){
    cube([center_plate,center_plate,plate_thickness],center=true);
    for(x=[-35,35],y=[-35,35]) translate([x,y,0]) cylinder(h=8,d=3.2,center=true);
    cylinder(h=8,d=30,center=true);
  }
}
color("silver") for(a=[0:90:270]) { arm(a); motor_mount(a); }
color("dimgray") { center_plate(arm_height/2); center_plate(arm_height/2+12); }
color("orange") translate([0,0,arm_height+22]) cube([36,36,8],center=true); // FC envelope
color("royalblue") translate([0,0,arm_height+34]) cube([45,35,20],center=true); // battery envelope
color("black") for(a=[0:90:270]) rotate([0,0,a]) translate([motor_radius,0,arm_height+5]) cylinder(h=24,d=5);
