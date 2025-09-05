#include "ScoringSD.hh"
#include "G4StepPoint.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"

ScoringSD::ScoringSD(const G4String& name)
    : G4VSensitiveDetector(name) {}

ScoringSD::~ScoringSD() {}

G4bool ScoringSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    G4Track* track = step->GetTrack();
    G4String particleName = track->GetDefinition()->GetParticleName();

    if (particleName == "neutron") {
        G4ThreeVector pos = step->GetPreStepPoint()->GetPosition();
        G4double energy = track->GetKineticEnergy();

        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->FillNtupleDColumn(3, 0, pos.x());
        analysisManager->FillNtupleDColumn(3, 1, pos.y());
        analysisManager->FillNtupleDColumn(3, 2, pos.z());
        analysisManager->FillNtupleDColumn(3, 3, energy / MeV);
        analysisManager->AddNtupleRow(3);
    }

    return true;
}

