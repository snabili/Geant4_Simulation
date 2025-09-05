#ifndef SCORINGSD_HH
#define SCORINGSD_HH

#include "G4VSensitiveDetector.hh"
#include "G4Step.hh"
#include "G4ThreeVector.hh"
#include "G4TouchableHistory.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"

class ScoringSD : public G4VSensitiveDetector
{
public:
    ScoringSD(const G4String& name);
    virtual ~ScoringSD();

    virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
};

#endif

