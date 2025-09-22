#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH
#include "G4VUserDetectorConstruction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4GenericMessenger.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"

#include "G4FieldManager.hh"
#include "G4UniformMagField.hh"

#include "G4UserLimits.hh"
#include "ScoringSD.hh"
#include "G4SDManager.hh"
#include "G4Colour.hh"
#include "G4VisAttributes.hh"
#include "G4MagIntegratorDriver.hh"


#include "detector.hh"
#include "magfield.hh"
#include "mirrormagfield.hh"
#include "cmfxfield.hh"
#include "elefield.hh"
#include "cmfx_magfield.hh"

#include "G4EqMagElectricField.hh"
#include "G4ClassicalRK4.hh"

#include "G4UniformElectricField.hh"

#include "G4EqMagElectricField.hh"
#include "G4ClassicalRK4.hh"

#include "G4FieldManager.hh"
#include "G4MagIntegratorStepper.hh"
#include "TabulatedMagneticField.hh"
#include "MyField.hh"
#include "CMFXCombinedField.hh"
#include "G4Mag_UsualEqRhs.hh"
#include "MyField.hh"

#include "G4EqMagElectricField.hh"
#include "G4ClassicalRK4.hh"
#include "G4MagIntegratorStepper.hh"



#include "G4FieldManager.hh"
#include "G4TransportationManager.hh"
#include "G4ChordFinder.hh"
#include "G4RunManager.hh"
#include "UniformedField.hh"

#include "CompositeField.hh"


class MyDetectorConstruction : public G4VUserDetectorConstruction
{
public:
	MyDetectorConstruction();
	~MyDetectorConstruction();
	//G4LogicalVolume *GetScoringVolume() const {return fScoringVolume;}
	G4LogicalVolume *GetFusionVolume() const { return fFusionVolume; }
	G4LogicalVolume *GetScoringVolume() const { return fScoringVolume; }
	G4MagneticField* GetMagneticField() const { return magField; }


	virtual G4VPhysicalVolume *Construct();
	
private:
 	virtual void ConstructSDandField();

	G4int nCols, nRows;
	G4double xWorld, yWorld, zWorld;
	G4double world_size, chamber_radius, chamber_length, coil_thickness, foil_thickness;

	G4double fusionThickness, fusionLength, fusionDiameter;
	G4double coreRadius;
    G4double limiterLength, limiterRadius, limiterthickness, limiterDistance;

	G4bool isCherenkov, isScintillator, isTOF, isAtmosphere;
	G4Box *solidWorld, *solidRadiator, *solidDetector, *solidAtmosphere;
	G4Box *solidScintillator;
	G4Box *scoringBox;
	//G4Tubs *solidScintillator;
	G4Tubs *plasmaVolume, *solidChamber, *solidCoil, *solidFoil, *fusionZoneSolid, *coreZoneSolid, *solidlimiter;
	G4LogicalVolume *logicWorld, *logicRadiator, *logicDetector, *logicScintillator, *logicAtmosphere[10];
	G4LogicalVolume *logicChamber, *logicCoil, *logicFoil, *fusionZoneLogic, *coreZoneLogic;
	G4LogicalVolume *logiclimiter;
	G4VPhysicalVolume *physWorld, *physRadiator, *physDetector, *physScintillator, *physAtmosphere[10];
	G4Material *SiO2, *H2O, *Aerogel, *worldMat, *NaI, *Air[10];
	G4Material *vacuum, *steel, *aluminum, *tungsten; 

	G4Element *C, *Na, *I, *N, *O;

	G4MagneticField* magField;

	G4OpticalSurface *mirrorSurface;

	G4GenericMessenger *fMessenger;
	G4LogicalVolume *fScoringVolume, *fFusionVolume;
	void DefineMaterials();
	void ConstructCherenkov();
	void ConstructScintillator();
	void ConstructTOF();
	void ConstructAtmosphere();
};
#endif
