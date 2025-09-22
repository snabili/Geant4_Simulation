#include "event.hh"

MyEventAction::MyEventAction(MyRunAction*)
{
	fEdep = 0;
}

MyEventAction::~MyEventAction()
{}

void MyEventAction::BeginOfEventAction(const G4Event* event)
{
	fEdep = 0;
	deuterons.clear();
	tritons.clear();
	fTotalNeutronEnergy = 0.0; // Reset for each event
	fNeutronCount = 0;
	G4cout << "START" << G4endl;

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
void MyEventAction::EndOfEventAction(const G4Event* event)
{
	//G4cout << "Energy deposition: " << fEdep << G4endl;
	G4AnalysisManager *man = G4AnalysisManager::Instance();
	man->FillNtupleDColumn(2,0,fEdep);
	man->AddNtupleRow(2);
	// #ifndef G4MULTITHREADED
	// 	G4cout << "Neutrons produced: " << fNeutronCount << G4endl;
	// #endif
	auto analysisManager = G4AnalysisManager::Instance();
  	analysisManager->FillNtupleIColumn(4, 0, event->GetEventID());
  	analysisManager->FillNtupleDColumn(4, 1, fTotalNeutronEnergy);
	analysisManager->FillNtupleIColumn(4, 2, fNeutronCount);
  	analysisManager->AddNtupleRow(4);
}

void MyEventAction::AddNeutronEnergy(G4double energy)
{
  fTotalNeutronEnergy += energy;
  fNeutronCount += 1;
}
