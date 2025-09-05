#include "construction.hh"


MyDetectorConstruction::MyDetectorConstruction()
{
    fMessenger = new G4GenericMessenger(this, "/detector/", "Detector Construction");

	world_size = 2.0 * m;
    chamber_radius = 0.5 * m;
    chamber_length = 2.0 * m;
    coil_thickness = 5.0 * cm;
    foil_thickness = 2.0 * mm;

    fusionRadius = 5.0 * cm;
    fusionLength = 10.0 * cm; // Thin slice near midplane

    coreRadius = 5.0 * cm;
	
	DefineMaterials();
}

MyDetectorConstruction::~MyDetectorConstruction() {}

void MyDetectorConstruction::DefineMaterials()
{
    G4NistManager* nist = G4NistManager::Instance();
    // Materials
    vacuum = nist->FindOrBuildMaterial("G4_Galactic");
    steel = nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");
    aluminum = nist->FindOrBuildMaterial("G4_Al");
                                         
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
    fusionZoneSolid = new G4Tubs("FusionZone", (chamber_radius - fusionRadius) / 2, (chamber_radius + fusionRadius) / 2, fusionLength / 2, 0., 360. * deg);
    fusionZoneLogic = new G4LogicalVolume(fusionZoneSolid, vacuum, "FusionZone");
    new G4PVPlacement(0, G4ThreeVector(0, 0, 0), fusionZoneLogic, "FusionZone", logicChamber, false, 0);
    fusionZoneLogic->SetVisAttributes(foilVisAtt);

    // Core Zone
    G4VisAttributes* coreVisAtt = new G4VisAttributes(G4Colour::White());
    coreVisAtt->SetForceWireframe(false); // Explicitly disable wireframe
    coreVisAtt->SetForceSolid(true);
    coreZoneSolid = new G4Tubs("CoreZone", 0, coreRadius, chamber_length / 2, 0., 360. * deg);
    coreZoneLogic = new G4LogicalVolume(coreZoneSolid, steel, "CoreZone");
    new G4PVPlacement(0, G4ThreeVector(), coreZoneLogic, "CoreZone", logicChamber, false, 0);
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

void MyDetectorConstruction::ConstructSDandField()
{
    // Sensitive detector setup
    MySensitiveDetector *sensDet = new MySensitiveDetector("SensitiveDetector");
    //G4SDManager::GetSDManager()->AddNewDetector(sensDet);
    G4SDManager* sdManager = G4SDManager::GetSDMpointer();
    sdManager->AddNewDetector(sensDet);
    logicFoil->SetSensitiveDetector(sensDet);

    // // ONLY Axial + Radial Magnetic field
    G4double B0 = 5.0 * tesla;
    G4double mirrorRatio = 1.0;
    G4double Lz = 1.0 * m;
    G4double R0 = 0.5 * m;
    //auto* magField = new MirrorMagneticField(B0, mirrorRatio, Lz, R0);
    magField = new MirrorMagneticField(B0, mirrorRatio, Lz, R0);
    G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
    fieldManager->SetDetectorField(magField);
    fieldManager->CreateChordFinder(magField);
    G4TransportationManager::GetTransportationManager()->SetFieldManager(fieldManager);
    logicChamber->SetFieldManager(fieldManager, true);

    // // ONLY Axial Magnetic field:
    // G4double B0 = 5.0 * tesla;
    // G4double mirrorRatio = 1.0; // original value used: mirrorRatio = 0.5
    // G4double Lz = 1.0 * m;
    // magField = new MirrorMagneticField(B0, mirrorRatio, Lz);
    // G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
    // fieldManager->SetDetectorField(magField);
    // fieldManager->CreateChordFinder(magField);
    // G4TransportationManager::GetTransportationManager()->SetFieldManager(fieldManager);
    // logicChamber->SetFieldManager(fieldManager, true);


    // // // ONLY Radial Electric field:
    // G4ThreeVector eFieldVector(1000.0 * volt/cm, 0.0, 0.0); // adjust direction and strength
    // auto* eleField = new G4UniformElectricField(eFieldVector);
    // G4FieldManager* fieldManager = G4TransportationManager::GetTransportationManager()->GetFieldManager();
    // fieldManager->SetDetectorField(eleField);
    // fieldManager->CreateChordFinder(eleField);
    // G4TransportationManager::GetTransportationManager()->SetFieldManager(fieldManager);
    // logicChamber->SetFieldManager(fieldManager, true);


    // // Electric+Magnetic fields
    // G4ThreeVector eFieldVector(1000.0 * volt/cm, 0.0, 0.0); // adjust direction and strength
    // G4ThreeVector bFieldVector(0.0, 0.0, 5.0 * tesla);
    // // Combine E and B vector fields
    // auto* combinedField = new CMFXField(eFieldVector, bFieldVector);
    // auto* equation = new G4EqMagElectricField(combinedField);
    // // Integrator and chord finder: 
    // // Numerically solve the equation of motion for charged particles
    // //throught the electric and magnetic fields
    // auto* stepper = new G4ClassicalRK4(equation);
    // G4double minStep = 1e-2 * mm;
    // auto* driver = new G4MagInt_Driver(minStep, stepper, stepper->GetNumberOfVariables());
    // auto* chordFinder = new G4ChordFinder(driver);
    // // Field manager
    // auto* fieldManager = new G4FieldManager(combinedField, chordFinder); // eField used for propagation
    // //fusionZoneLogic->SetFieldManager(fieldManager, true);
    // logicChamber->SetFieldManager(fieldManager, true);

    
    // // Magnetic (axial + radial) + Electric Fields
    // G4double B0 = 5.0 * tesla;
    // G4double mirrorRatio = 1.0;
    // G4double Lz = 1.0 * m;
    // G4double R0 = 0.5 * m;
    // //auto* magField = new MirrorMagneticField(B0, mirrorRatio, Lz, R0);
    // magField = new MirrorMagneticField(B0, mirrorRatio, Lz, R0);

    // G4ThreeVector eFieldVector(10000.0 * volt/cm, 0.0, 0.0); // magnitude only
    // //auto* combinedField = new CMFXField(eFieldVector, magField);
    // auto* combinedField = new CMFXField(eFieldVector, static_cast<MirrorMagneticField*>(magField));

    // auto* equation = new G4EqMagElectricField(combinedField);
    // auto* stepper = new G4ClassicalRK4(equation);
    // G4double minStep = 1e-2 * mm;
    // auto* driver = new G4MagInt_Driver(minStep, stepper, stepper->GetNumberOfVariables());
    // auto* chordFinder = new G4ChordFinder(driver);
    // auto* fieldManager = new G4FieldManager(combinedField, chordFinder);

    // logicChamber->SetFieldManager(fieldManager, true);
}