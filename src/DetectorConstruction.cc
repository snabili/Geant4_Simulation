#include "construction.hh"


MyDetectorConstruction::MyDetectorConstruction()
{
    fMessenger = new G4GenericMessenger(this, "/detector/", "Detector Construction");

	world_size = 2.0 * m;
    chamber_radius = 0.7 * m;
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
    solidChamber = new G4Tubs("Chamber", 0, chamber_radius, chamber_length / 2, 0., 360. * deg);
    logicChamber = new G4LogicalVolume(solidChamber, vacuum, "Chamber");                                                                                                                                
    new G4PVPlacement(0, G4ThreeVector(), logicChamber, "Chamber", logicWorld, false, 0);
    //logicChamber->SetVisAttributes(cylinderVisAtt);


    // Mirror Coils (simplified as steel rings) 
    G4VisAttributes* coilVisAtt = new G4VisAttributes(G4Colour::White());
    coilVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    coilVisAtt->SetForceSolid(true);   
    solidCoil = new G4Tubs("Coil", chamber_radius, chamber_radius + coil_thickness, coil_thickness / 2, 0., 360. * deg);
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


    // Scoring tube
    G4VisAttributes* foilVisAtt = new G4VisAttributes(G4Colour(0.0, 1.0, 0.0, 0.3));
    foilVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    foilVisAtt->SetForceSolid(true);
    solidFoil = new G4Tubs("Foil", chamber_radius - foil_thickness, chamber_radius, chamber_length / 2, 0., 360. * deg);
    logicFoil = new G4LogicalVolume(solidFoil, aluminum, "logicFoil");
    new G4PVPlacement(0, G4ThreeVector(0, 0, 0), logicFoil, "Foil", logicWorld, false, 0);
    logicFoil->SetVisAttributes(foilVisAtt);
    fScoringVolume = logicFoil;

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
    coreZoneLogic->SetVisAttributes(foilVisAtt);
    G4cout<<"done with geometry"<<G4endl;


    // // Scoring boxes
    // G4Box* scoringBox = new G4Box("ScoringVolume", 1*cm, 100*cm, 100*cm);
    // G4LogicalVolume* scoringLogic  = new G4LogicalVolume(scoringBox, vacuum, "ScoringLogic");
    // new G4PVPlacement(0, G4ThreeVector(chamber_radius - 5 * cm, 0, 0), scoringLogic, "ScoringVolumeRight", logicWorld, false, 0);
    // new G4PVPlacement(0, G4ThreeVector(-chamber_radius + 5 * cm, 0, 0),scoringLogic, "ScoringVolumeLeft", logicWorld, false, 1);
    // fScoringVolume = scoringLogic;
    
    //fFusionVolume = logicChamber;
    fFusionVolume = fusionZoneLogic;

    return physWorld;
}

// void MyDetectorConstruction::ConstructSDandField()
// {
//     // Create the magnetic field from the tabulated data file
//     G4String fieldMapFile = "cmfx_field_map_mm.txt";
//     G4MagneticField* myField = new MyField(fieldMapFile);

//     // G4ThreeVector uniformB(0.0, 0.0, 0.3);
//     // G4MagneticField* myField = new UniformedField(uniformB);

//     // Get the global field manager and set the field
//     G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
//     fieldManager->SetDetectorField(myField);
//     // Create a chord finder to optimize tracking in the field
//     fieldManager->CreateChordFinder(myField);
//     fieldManager->SetDeltaOneStep(1e1 * mm);
//     fieldManager->SetDeltaIntersection(1e1 * mm); // effective in reducing time to visualize; tried 1e-2
//     fieldManager->GetChordFinder()->SetDeltaChord(1e1 * mm);
//     // limit step size in sensitive volume
//     G4UserLimits* limits = new G4UserLimits(1.1 * mm);
//     logicChamber->SetUserLimits(limits);
//     logicChamber->SetFieldManager(fieldManager, true);
// }


// void MyDetectorConstruction::ConstructSDandField()
// {
//     G4String fieldMapFile = "cmfx_field_map_mm.txt";
//     G4MagneticField* myMagneticField = new MyField(fieldMapFile);
//     G4double E_max = 0.00001 * volt / m; // 4.54 * kilovolt / cm;
//     G4double r_max = 190.0 * mm;
//     auto* combinedField = new CMFXCombinedField(myMagneticField, E_max, r_max);
//     auto* equation = new G4EqMagElectricField(combinedField);
//     auto* stepper = new G4ClassicalRK4(equation);
//     G4double minStep = 0.01 * mm;
//     auto* driver = new G4MagInt_Driver(minStep, stepper, stepper->IntegratorOrder());
//     auto* chordFinder = new G4ChordFinder(driver);
//     auto* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
//     fieldManager->SetDetectorField(combinedField);
//     fieldManager->SetChordFinder(chordFinder);
//     chordFinder->SetDeltaChord(minStep);
//     fieldManager->SetDeltaOneStep(1e-0 * mm);
//     fieldManager->SetDeltaIntersection(1e-0 * mm);
//     G4UserLimits* limits = new G4UserLimits(10. * mm);
//     logicChamber->SetUserLimits(limits);
//     logicChamber->SetFieldManager(fieldManager, true);
// }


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
}


// void MyDetectorConstruction::ConstructSDandField() {
//     G4double B0 = 0.3 * tesla;
//     G4double mirror_ratio = 9.0;
//     G4double L = 1000.0 * mm;

//     magField = new MirrorMagneticField(B0, mirror_ratio, L);
//     G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
//     //auto fieldManager = new G4FieldManager();
//     fieldManager->SetDetectorField(magField);
//     fieldManager->CreateChordFinder(magField);
//     G4cout << " SetDetectorField + CreateChordFinder: " << G4endl;
//     G4TransportationManager::GetTransportationManager()->SetFieldManager(fieldManager);
//     logicChamber->SetFieldManager(fieldManager, true);
// }