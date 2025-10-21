#include "construction.hh"


MyDetectorConstruction::MyDetectorConstruction()
{
    fMessenger = new G4GenericMessenger(this, "/detector/", "Detector Construction");

	world_size = 2.2 * m;
    chamber_diameter = 0.7 * m;
    chamber_length = 2.0 * m;
    coil_thickness = 5.0 * cm;
    foil_thickness = 7 *cm;

    // fusion enclosed within: 12.5 cm tp 17.5 cm
    fusionThickness = 5.0 * cm; // is this a good number ???
    fusionLength = 3.0 * cm; // Thin slice near midplane
    fusionDiameter = 30.0 * cm;

    coreRadius = 3.81 * cm;

    // limiter extended 20.5 cm < r < 21.5 cm
    limiterLength = 3.0 * cm; // is this correct ???
    limiterRadius = 42.0 / 2 * cm;
    limiterthickness = 1.0 * cm; // is this correct??
    limiterDistance = 29.75 * cm;	
	DefineMaterials();
}

MyDetectorConstruction::~MyDetectorConstruction() {}

void MyDetectorConstruction::DefineMaterials()
{
    G4NistManager* nist = G4NistManager::Instance();
    // Materials
    vacuum = nist->FindOrBuildMaterial("G4_Galactic"); // material selected for fusion area and chamber
    steel = nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");
    aluminum = nist->FindOrBuildMaterial("G4_Al");
    tungsten = nist->FindOrBuildMaterial("G4_W"); // for limiter material
}

G4VPhysicalVolume* MyDetectorConstruction::Construct() {
    // World
    solidWorld = new G4Box("World", world_size, world_size, world_size);
    logicWorld = new G4LogicalVolume(solidWorld, vacuum, "World");
    physWorld = new G4PVPlacement(0, G4ThreeVector(), logicWorld, "World", 0, false, 0);

    // Chamber
    G4VisAttributes* cylinderVisAtt = new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 0.1));
    cylinderVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    cylinderVisAtt->SetForceSolid(true);
    solidChamber = new G4Tubs("Chamber", 0, chamber_diameter/2, chamber_length / 2, 0., 360. * deg);
    logicChamber = new G4LogicalVolume(solidChamber, vacuum, "Chamber");                                                                                                                                
    new G4PVPlacement(0, G4ThreeVector(), logicChamber, "Chamber", logicWorld, false, 0);
    //logicChamber->SetVisAttributes(cylinderVisAtt);


    // Mirror Coils (simplified as steel rings) 
    G4VisAttributes* coilVisAtt = new G4VisAttributes(G4Colour::White());
    coilVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    coilVisAtt->SetForceSolid(true);   
    solidCoil = new G4Tubs("Coil", chamber_diameter/2, chamber_diameter/2 + coil_thickness, coil_thickness / 2, 0., 360. * deg);
    logicCoil = new G4LogicalVolume(solidCoil, steel, "Coil");
    // Place coils at both ends
    new G4PVPlacement(0, G4ThreeVector(0, 0, chamber_length / 2 + coil_thickness / 2), logicCoil, "Coil1", logicWorld, false, 0);
    new G4PVPlacement(0, G4ThreeVector(0, 0, -chamber_length / 2 - coil_thickness / 2), logicCoil, "Coil2", logicWorld, false, 1);
    logicCoil->SetVisAttributes(coilVisAtt);


    // // Limiters (2 x steel rings)
    G4VisAttributes* limiterVisAtt = new G4VisAttributes(G4Colour::White());
    limiterVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    limiterVisAtt->SetForceSolid(true);
    solidlimiter = new G4Tubs("Limiter", limiterRadius - limiterthickness, limiterRadius + limiterthickness, limiterLength / 2, 0., 360. * deg);
    logiclimiter = new G4LogicalVolume(solidlimiter, tungsten, "logiclimiter");
    new G4PVPlacement(0, G4ThreeVector(0, 0, -limiterDistance / 2), logiclimiter, "LimiterLeft", logicWorld, false, 0);
    new G4PVPlacement(0, G4ThreeVector(0, 0, limiterDistance / 2), logiclimiter, "LimiterRight", logicWorld, false, 1);
    logiclimiter->SetVisAttributes(limiterVisAtt);

    // Fusion Zone
    G4VisAttributes* fusionVisAtt = new G4VisAttributes(G4Colour::Green());
    fusionVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    fusionVisAtt->SetForceSolid(true);
    fusionZoneSolid = new G4Tubs("FusionZone", (fusionDiameter - fusionThickness) / 2, (fusionDiameter + fusionThickness) / 2, fusionLength / 2, 0., 360. * deg);
    fusionZoneLogic = new G4LogicalVolume(fusionZoneSolid, vacuum, "FusionZone");
    new G4PVPlacement(0, G4ThreeVector(0, 0, 0), fusionZoneLogic, "FusionZone", logicWorld, false, 0);
    fusionZoneLogic->SetVisAttributes(fusionVisAtt);

    // Core Zone
    G4VisAttributes* coreVisAtt = new G4VisAttributes(G4Colour::White());
    coreVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    coreVisAtt->SetForceSolid(true);
    coreZoneSolid = new G4Tubs("CoreZone", 0, coreRadius/2, chamber_length / 2, 0., 360. * deg);
    coreZoneLogic = new G4LogicalVolume(coreZoneSolid, steel, "CoreZone");
    new G4PVPlacement(0, G4ThreeVector(), coreZoneLogic, "CoreZone", logicWorld, false, 0);
    coreZoneLogic->SetVisAttributes(coreVisAtt);

    // --- Box dimensions and placement parameters ---
    G4double half_x = 2.0 * cm / 2.0;    // 1.0 cm (thickness facing the center)
    G4double half_y = 28.0 * cm / 2.0;   // 14.0 cm (long dimension, assumed along Z)
    G4double half_z = 50.0 * cm / 2.0;   // 10.0 cm (height)

    G4double chamberRadius = 70.0 / 2 * cm;  // Radius of the chamber
    G4int numberOfBoxes = 16;
    G4double totalAngle = 360.0 * deg;
    G4double dAngle = totalAngle / numberOfBoxes;

    // The center of the box should be placed at Radius + half_x (thickness)
    G4double placementRadius = chamberRadius + half_x; 

    // --- Define the G4Box Solid and Logical Volume (only once) ---
    G4Box* solidBox = new G4Box("BoxSolid", half_x, half_y, half_z);
    
    // Scoring box is defined such that its X-axis is its thinnest dimension (2 cm)
    // and its Y-axis is its intermediate dimension (28 cm).
    // The Z-axis is its variate dimension (from 10 to 50 cm).
    // Place the box such that its X-axis points radially outward from the center.

    scoringLogic = new G4LogicalVolume(
        solidBox,
        vacuum,
        "scoringLogic"
    );

    // --- Loop for Placement ---
    for (G4int i = 0; i < numberOfBoxes; ++i)
    {
        G4double angle = i * dAngle;

        // 1. Calculate the rotation for the box.
        // The rotation is applied to the box's *local* coordinate system.
        // Box's local X-axis is 2 cm thickness to point away from the center. 
        // The angle is relative w.r.t worldvolume X-axis.
        

        G4RotationMatrix rotMatrix;
        // Rotate around the World's Z-axis (assumed perp. to the ring plane)
        // by the placement angle.
        rotMatrix.rotateZ(angle);

        // 2. Calculate the translation vector.
        // The center of the box is at (R * cos(angle), R * sin(angle), 0) in the world volume.
        G4double xPos = placementRadius * std::cos(angle);
        G4double yPos = placementRadius * std::sin(angle);
        G4double zPos = 0.0 * cm; // Centered vertically (in Z) in the world volume

        G4ThreeVector position(xPos, yPos, zPos);

        // 3. Combine rotation and translation into a single transform.
        // This is often cleaner for complex rotations/translations.
        G4Transform3D transform(rotMatrix, position);

        // 4. Placing the physical volume.
        // Use a new unique name and copy number for each placement.
        new G4PVPlacement(
            transform,             // Rotation and translation
            scoringLogic,              // Logical volume to be placed
            "BoxPhysical_" + std::to_string(i), // Name of the physical volume
            logicWorld,           // Mother logical volume
            false,                 // No boolean operation
            i,                     // Copy number (unique identifier for this box)
            true                   // Check for overlaps (highly recommended)
        );
    }
    fScoringVolume = scoringLogic;
    G4cout<<"done with geometry"<<G4endl;
    fFusionVolume = fusionZoneLogic;
    G4cout << "scoringLogic created: " << scoringLogic << G4endl;
    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    G4double E0 = 4.54 * kilovolt / cm;
    G4double r_max = 190.0 * mm;
    G4double B0 = 0.3 * tesla;
    G4double mirror_ratio = 9.0;
    G4double L = 1000.0 * mm;

    CompositeField* compositeField = new CompositeField(E0, r_max, B0, mirror_ratio, L);

    // Equation of motion for E+B field
    G4EqMagElectricField* equation = new G4EqMagElectricField(compositeField);

    // Stepper
    G4MagIntegratorStepper* stepper = new G4ClassicalRK4(equation);

    // Integration driver
    G4double minStep = 1. * mm;
    G4MagInt_Driver* driver = new G4MagInt_Driver(minStep, stepper, stepper->GetNumberOfVariables());

    // Chord finder using driver
    G4ChordFinder* chordFinder = new G4ChordFinder(driver);
    chordFinder->SetDeltaChord(minStep);

    // Field manager
    G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
    fieldManager->SetDetectorField(compositeField);
    fieldManager->SetChordFinder(chordFinder);
    fieldManager->SetDeltaOneStep(1e-2 * mm);
    fieldManager->SetDeltaIntersection(1e-2 * mm);
    G4UserLimits* limits = new G4UserLimits(10. * mm);
    logicChamber->SetUserLimits(limits);

    logicChamber->SetFieldManager(fieldManager, true);
    G4TransportationManager::GetTransportationManager()->SetFieldManager(fieldManager);

    G4cout << "CompositeField with E and B applied successfully" << G4endl;
    G4cout << "scoringLogic created: " << scoringLogic << G4endl;

    auto* neutronSD = new NeutronSD("NeutronSD");
    G4SDManager::GetSDMpointer()->AddNewDetector(neutronSD);
    scoringLogic->SetSensitiveDetector(neutronSD);  // Replace with target volume
}