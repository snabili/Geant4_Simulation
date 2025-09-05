#include <iostream>
#include "G4RunManager.hh"
#include "G4MTRunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"
#include "QGSP_BERT_HP.hh"
#include "FTFP_BERT_HP.hh"

#include "G4TrajectoryDrawByParticleID.hh"
#include "G4VTrajectoryModel.hh"

#include "construction.hh"
#include "physics.hh"
#include "action.hh"


int main(int argc, char** argv)
{
	G4UIExecutive *ui = 0;

	#ifdef G4MULTITHREADED
		G4MTRunManager *runManager = new G4MTRunManager();
	#else
		G4RunManager *runManager = new G4RunManager();
	#endif

	runManager->SetUserInitialization(new MyDetectorConstruction());
	runManager->SetUserInitialization(new MyPhysicsList());
	runManager->SetUserInitialization(new MyActionInitialization());
	
	G4VModularPhysicsList* physics = new QGSP_BERT_HP();
	physics->RegisterPhysics(new G4DecayPhysics());
	runManager->SetUserInitialization(physics);
	
	if(argc == 1)
	{
		ui = new G4UIExecutive(argc, argv);
	}
	G4VisManager *visManager = new G4VisExecutive();
	visManager->Initialize();
	G4UImanager *UImanager = G4UImanager::GetUIpointer();
	if(ui)
	{
		//G4UImanager *UImanager = G4UImanager::GetUIpointer();
		//UImanager->ApplyCommand("/control/macroPath /Users/saranabili/Desktop/jobHunts/fusion-geant4/macro");
		UImanager->ApplyCommand("/control/macroPath ../macro");
		UImanager->ApplyCommand("/control/execute vis.mac");
		ui->SessionStart();
	}
	else
	{
		G4String command = "/control/execute ";
		G4String fileName = argv[1];
		UImanager->ApplyCommand(command+fileName);
	}

	// G4TrajectoryDrawByParticleID* colorModel = new G4TrajectoryDrawByParticleID;
	// colorModel->Set("triton", G4Colour(1.0, 1.0, 0.0));   // Yellow
	// colorModel->Set("deuteron", G4Colour(0.0, 1.0, 1.0)); // Cyan
	// G4VTrajectoryModel::SetDefaultModel(colorModel);

	// G4TrajectoryDrawByParticleID* model = new G4TrajectoryDrawByParticleID;
	// model->Set("triton", G4Colour(1.0, 1.0, 0.0));   // Yellow
	// model->Set("deuteron", G4Colour(0.0, 1.0, 1.0)); // Cyan

	// // Register the model
	// visManager->RegisterModel(model);
	// visManager->SelectTrajectoryModel("drawByParticleID");	

	auto model = new G4TrajectoryDrawByParticleID("drawByParticleID");
	//model->Set("GenericIon", G4Colour(0.0, 1.0, 1.0)); // Cyan for all ions

	model->Set("deuteron", G4Colour(0.0, 1.0, 1.0)); // Cyan
	model->Set("triton", G4Colour(1.0, 1.0, 0.0));   // Yellow
	model->SetDefault(G4Colour(0.0, 0.0, 1.0));      // Blue for others

	visManager->RegisterModel(model);
	visManager->SelectTrajectoryModel("drawByParticleID");

        G4SDManager::GetSDMpointer()->SetVerboseLevel(1);


	return 0;
}
