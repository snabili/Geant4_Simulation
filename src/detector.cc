#include "detector.hh"

MySensitiveDetector::MySensitiveDetector(G4String name) : G4VSensitiveDetector(name), neutronCount(0)
{
    quEff = new G4PhysicsFreeVector();
    std::ifstream datafile;
    datafile.open("eff.dat");
    while(1)
    {
        G4double wlen, queff;
        datafile >> wlen >> queff;
        if(datafile.eof())
            break;
        #ifndef G4MULTITHREADED
            //G4cout << wlen << " " << queff << G4endl;
        #endif
        quEff->InsertValues(wlen, queff/100.);
    }
    datafile.close();
    //quEff->SetSpline(false); // used linear interpolation
}

MySensitiveDetector::~MySensitiveDetector()
{}

G4bool MySensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist) //methods to process hits in the sensitive detector
{
    G4Track *track = aStep->GetTrack();
    //track->SetTrackStatus(fStopAndKill);
    if (track->GetDefinition()->GetParticleName() == "gamma") {
        track->SetTrackStatus(fStopAndKill);
    }


    G4StepPoint *preStepPoint = aStep->GetPreStepPoint();
    G4StepPoint *postStepPoint = aStep->GetPostStepPoint();

    G4ThreeVector posPhoton = preStepPoint->GetPosition();
    G4ThreeVector momPhoton = preStepPoint->GetMomentum();

    G4double time = preStepPoint->GetGlobalTime();

    G4double wlen = (1.239841939*eV/momPhoton.mag())*1E+03; //wavelength in nm

    //G4cout << "Photon position: " << posPhoton << G4endl; // not realistic
    const G4VTouchable *touchable = aStep->GetPreStepPoint()->GetTouchable();

    G4int copyNo = touchable->GetCopyNumber();
    //G4cout << "Copy Number: " << copyNo << G4endl; // better to get the position of the detector

    G4VPhysicalVolume *physVol = touchable->GetVolume();
    G4ThreeVector posDetector = physVol->GetTranslation();

    #ifndef G4MULTITHREADED
        //G4cout << "Detector position: " << posDetector << G4endl; 
    #endif

    G4int evt = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();

    G4AnalysisManager *man = G4AnalysisManager::Instance();

    man->FillNtupleIColumn(0, 0, evt);
    man->FillNtupleDColumn(0, 1, posPhoton[0]);
    man->FillNtupleDColumn(0, 2, posPhoton[1]);
    man->FillNtupleDColumn(0, 3, posPhoton[2]);
    man->FillNtupleDColumn(0, 4, wlen);
    man->FillNtupleDColumn(0, 5, time);
    man->AddNtupleRow(0);

    if(G4UniformRand() < quEff->Value(wlen))
    {
        man->FillNtupleIColumn(1, 0, evt);
        man->FillNtupleDColumn(1, 1, posDetector[0]);
        man->FillNtupleDColumn(1, 2, posDetector[1]);
        man->FillNtupleDColumn(1, 3, posDetector[2]);
        man->AddNtupleRow(1);
    }

    G4String particleName = track->GetDefinition()->GetParticleName();
    #ifndef G4MULTITHREADED
        //G4cout << "particleName:  " << particleName << G4endl;
    #endif

    if (particleName == "neutron") {
        G4ThreeVector pos = aStep->GetPreStepPoint()->GetPosition();
        G4double energy = track->GetKineticEnergy();

        neutronCount++;

        G4double r   = std::sqrt(pos.x()*pos.x() + pos.y()*pos.y());
        G4double phi = std::atan2(pos.y(), pos.x()); // radians

        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->FillNtupleDColumn(3, 0, pos.x());
        analysisManager->FillNtupleDColumn(3, 1, pos.y());
        analysisManager->FillNtupleDColumn(3, 2, pos.z());
        analysisManager->FillNtupleDColumn(3, 3, r);
        analysisManager->FillNtupleDColumn(3, 4, phi);
        analysisManager->FillNtupleDColumn(3, 5, energy / MeV);
        analysisManager->FillNtupleIColumn(3,6,neutronCount);
        analysisManager->AddNtupleRow(3);
    }

}
