#include "stepping.hh"

MySteppingAction::MySteppingAction(MyEventAction* eventAction)
{
    fEventAction = eventAction;
}

MySteppingAction::~MySteppingAction()
{}


void MySteppingAction::GenerateFusionProducts(const G4ThreeVector& pos, const G4String& name1, const G4String& name2, const G4Step* step)
{
    G4ParticleDefinition* product1 = G4ParticleTable::GetParticleTable()->FindParticle(name1);
    G4ParticleDefinition* product2 = G4ParticleTable::GetParticleTable()->FindParticle(name2);

    //G4cout << "name1: " << name1 << ", particleID: " << product1->GetPDGEncoding() << G4endl;
    //G4cout << "name2: " << name2 << ", particleID: " << product2->GetPDGEncoding() << G4endl;
    //G4cout << "particle1ID: " << product1->GetPDGEncoding() << ", name2: " << product2->GetPDGEncoding() << G4endl;

    G4ThreeVector dir = G4RandomDirection();
    G4double energy1 = (name1 == "He3") ? 0.87 * MeV : 1.01 * MeV;
    G4double energy2 = (name2 == "neutron") ? 2.45 * MeV : 3.02 * MeV;

    G4DynamicParticle* dyn1 = new G4DynamicParticle(product1, dir, energy1);
    G4DynamicParticle* dyn2 = new G4DynamicParticle(product2, -dir, energy2);

    G4Track* track = step->GetTrack();

    G4double globalTime = track->GetGlobalTime();

    G4Track* track1 = new G4Track(dyn1, globalTime, pos);
    G4Track* track2 = new G4Track(dyn2, globalTime, pos);

    // G4EventManager::GetEventManager()->GetTrackingManager()->ProcessOneTrack(track1);
    // G4EventManager::GetEventManager()->GetTrackingManager()->ProcessOneTrack(track2);

    G4TrackVector* secondaries = const_cast<G4TrackVector*>(step->GetSecondary());
    secondaries->push_back(track1);
    secondaries->push_back(track2);

}

void MySteppingAction::UserSteppingAction(const G4Step* step)
{
    G4Track* track = step->GetTrack();
    G4int trackID = track->GetTrackID();
    G4LogicalVolume* volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
    G4String physVolName = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetName();

    const MyDetectorConstruction* detectorConstruction =
        static_cast<const MyDetectorConstruction*>(G4RunManager::GetRunManager()->GetUserDetectorConstruction());

    /*G4cout << "Track at (" << track->GetPosition().x()
       << ", " << track->GetPosition().y()
       << ", " << track->GetPosition().z() << ")" << G4endl;*/


    G4LogicalVolume* fFusionVolume = detectorConstruction->GetFusionVolume();
    G4LogicalVolume* fScoringVolume = detectorConstruction->GetScoringVolume();

    // Energy deposition
    G4double edep = step->GetTotalEnergyDeposit();
    fEventAction->AddEdep(edep);

    // Neutron scoring
    if (track->GetDefinition() == G4ParticleTable::GetParticleTable()->FindParticle("neutron") && // volume == fScoringVolume)
        track->GetVolume()->GetLogicalVolume() == fScoringVolume)
    {
        G4double neutronEnergy = track->GetKineticEnergy();
        fEventAction->AddNeutronEnergy(neutronEnergy);
        G4ThreeVector pos = track->GetPosition();
        fEventAction->AddNeutronHit(pos);

    }

    /*if (track->GetDefinition() == G4Neutron::Definition()) {
    	G4double energy = track->GetKineticEnergy();

    	auto* eventAction = static_cast<MyEventAction*>(G4EventManager::GetEventManager()->GetUserEventAction());
	eventAction->AddNeutronEnergy(energy);
    }*/

    if (track->GetDefinition()->GetParticleName() == "deuteron"){
        // G4cout << "Killing track ID: " << track->GetTrackID() << " (" << name << ")" << G4endl;
        track->SetTrackStatus(fStopAndKill);
    }

    if (track->GetDefinition()->GetParticleName() == "deuteron") {
        G4String volumeName = track->GetVolume()->GetName();
        if (volumeName == "FusionZone") {
            if (G4UniformRand() < 0.5) {
                // D + D → He-3 + n
                //G4cout << "He3 and neuteron production " << G4endl;
                GenerateFusionProducts(track->GetPosition(), "He3", "neutron", step);
            } else {
                // D + D → T + p
                //G4cout << "triton and proton production " << G4endl;
                GenerateFusionProducts(track->GetPosition(), "triton", "proton", step);
            }
            //track->SetTrackStatus(fStopAndKill); // remove original deuteron
        }
    }
}


void MySteppingAction::TriggerFusion(const G4ThreeVector& position, const G4Step* step)
{
    const MyDetectorConstruction* detectorConstruction =
        static_cast<const MyDetectorConstruction*>(G4RunManager::GetRunManager()->GetUserDetectorConstruction());

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* neutron = particleTable->FindParticle("neutron");
    G4ParticleDefinition* alpha = particleTable->FindParticle("alpha");

    // // D-T interaction
    G4double neutronEnergy = 14.1 * MeV; // 80% of D-T energy goes to neutron (D-T produces 17.6 MeV)
    G4double alphaEnergy = 3.5 * MeV; // 20% of D-T energy goes to alpha

    // D-D interaction
    // G4double neutronEnergy = 2.45 * MeV
    // 

    G4ThreeVector dir1 = G4RandomDirection();
    G4ThreeVector dir2 = -dir1;

    G4Track* neutronTrack = new G4Track(new G4DynamicParticle(neutron, dir1, neutronEnergy), 0.0, position);
    G4Track* alphaTrack = new G4Track(new G4DynamicParticle(alpha, dir2, alphaEnergy), 0.0, position);

    G4TouchableHandle touchable = step->GetPreStepPoint()->GetTouchableHandle();
    neutronTrack->SetTouchableHandle(touchable);
    alphaTrack->SetTouchableHandle(touchable);

    // Add secondaries
    G4TrackVector* secondaries = const_cast<G4TrackVector*>(step->GetSecondary());
    secondaries->push_back(neutronTrack);
    secondaries->push_back(alphaTrack);
    

    // #ifndef G4MULTITHREADED
    //     G4cout << "Fusion triggered at " << position << G4endl;
    //     G4cout << " → Neutron created with energy " << neutronEnergy / MeV << " MeV" << G4endl;
    //     G4cout << " → Alpha created with energy " << alphaEnergy / MeV << " MeV" << G4endl;
    // #endif

    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->FillH2(0, position.y(), position.z());  // Histogram ID 0 for FusionMap
}

