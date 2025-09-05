#ifndef STEPPING_HH
#define STEPPING_HH

#include "G4UserSteppingAction.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "G4RandomDirection.hh"
#include "G4Colour.hh"
#include "G4VisAttributes.hh"

#include "construction.hh"
#include "event.hh"
#include "trackingaction.hh"
#include "G4AnalysisManager.hh"

#include "G4Polyline.hh"
#include "G4VisAttributes.hh"
#include "G4VisManager.hh"


// #include "G4Text.hh"
// #include "G4VisManager.hh"
// #include "G4VVisManager.hh"


//#include "run.hh"

#include <vector>
#include <cmath>

class MySteppingAction : public G4UserSteppingAction
{
public:
    MySteppingAction(MyEventAction* MyEventAction);
    ~MySteppingAction();

    virtual void UserSteppingAction(const G4Step*);
    virtual void TriggerFusion(const G4ThreeVector& position, const G4Step* step);
    virtual void GenerateFusionProducts(const G4ThreeVector& pos, const G4String& name1, const G4String& name2, const G4Step* step);
    


private:
    MyEventAction *fEventAction;
    

    // const MyDetectorConstruction* fDetectorConstruction = nullptr;
    // G4LogicalVolume* fFusionVolume = nullptr;
    // G4LogicalVolume* fScoringVolume = nullptr;

};

#endif
