#include "run.hh"

MyRunAction::MyRunAction()
{
	G4AnalysisManager *man = G4AnalysisManager::Instance();

	man->CreateNtuple("Photons","Photons");
	man->CreateNtupleIColumn("fEvent");
	man->CreateNtupleDColumn("fX");
	man->CreateNtupleDColumn("fY");
	man->CreateNtupleDColumn("fZ");
	man->CreateNtupleDColumn("fWlen");
	man->CreateNtupleDColumn("fT");
	man->FinishNtuple(0);

	man->CreateNtuple("Hits","Hits");
	man->CreateNtupleIColumn("fEvent");
	man->CreateNtupleDColumn("fX");
	man->CreateNtupleDColumn("fY");
	man->CreateNtupleDColumn("fZ");
	man->FinishNtuple(1);

	man->CreateNtuple("Scoring","Scoring");
	man->CreateNtupleDColumn("fEdep");
	man->FinishNtuple(2);

	// 🔥 Fusion heatmap histogram (XY plane)
    man->CreateH2("FusionMap", "Fusion Position XY", 100, -7.0, 7.0, 100, -7.0, 7.0);

	man->CreateNtuple("NeutronHits", "Neutron Hit Data");
	man->CreateNtupleDColumn("fX");
	man->CreateNtupleDColumn("fY");
	man->CreateNtupleDColumn("fZ");
	man->CreateNtupleDColumn("r");
	man->CreateNtupleDColumn("phi");
	man->CreateNtupleDColumn("fEnergy");
	man->CreateNtupleIColumn("Ncount");
	man->FinishNtuple(3);  // Make sure this matches the ntuple ID used in ScoringSD

	man->CreateNtuple("EventData", "Event-level data");
	man->CreateNtupleIColumn("fEventID");
	man->CreateNtupleDColumn("fTotalNeutronEnergy");
	man->CreateNtupleIColumn("fNeutronCount");
	man->FinishNtuple(4); // Use a new ntuple ID

}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run* run)
{
	G4AnalysisManager *man = G4AnalysisManager::Instance();

	G4int runID = run->GetRunID();

	std::stringstream strRunID;
	strRunID << runID;

	man->OpenFile("output"+strRunID.str()+".root");

	// G4VVisManager* visManager = G4VisManager::GetConcreteInstance();

    // const MyDetectorConstruction* detector =
    // static_cast<const MyDetectorConstruction*>(G4RunManager::GetRunManager()->GetUserDetectorConstruction());

    // G4MagneticField* magField = detector->GetMagneticField();

	
	// for (G4double z = -1.0*m; z <= 1.0*m; z += 0.2*m) {
	// 	for (G4double x = -0.5 * m; x <= 0.5 * m; x += 0.1*m){
	// 		for (G4double y = -0.5 * m; y <= 0.5 * m; y += 0.1*m){
	// 			G4ThreeVector posi(x, y, z);
	// 			G4double pos[4] = { posi.x(), posi.y(), posi.z(), 0.0 }; // time = 0.0
	// 			G4double fieldVal[3];
	// 			magField->GetFieldValue(pos, fieldVal);
	// 			G4ThreeVector B(fieldVal[0], fieldVal[1], fieldVal[2]);
	// 			G4ThreeVector start = posi;
	// 			G4double scaleFactor = B.mag() * 10.0*m;
	// 			G4ThreeVector end = posi + B.unit() * scaleFactor;
	// 			G4Polyline arrow;
	// 			arrow.push_back(start);
	// 			arrow.push_back(end);
	// 			G4VisAttributes* arrowAttrib = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
	// 			arrow.SetVisAttributes(arrowAttrib);
	// 			visManager->Draw(arrow);
	// 		}
	// 	}
	// }
}


void MyRunAction::EndOfRunAction(const G4Run*)
{
	G4AnalysisManager *man = G4AnalysisManager::Instance();
	//man->CreateH1("NeutronEnergy", "Neutron Energy (MeV)", 100, 0., 20.);
	man->Write();
    man->CloseFile();
	
}
