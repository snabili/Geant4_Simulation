#include "physics.hh"

MyPhysicsList::MyPhysicsList()
{
	RegisterPhysics (new G4EmStandardPhysics()); // scintillation light
	RegisterPhysics (new G4OpticalPhysics()); // cerenkov light
	RegisterPhysics (new G4DecayPhysics());
	RegisterPhysics (new G4RadioactiveDecayPhysics());
	RegisterPhysics(new G4IonPhysics()); // to include deutrons and tritons
	RegisterPhysics(new G4HadronPhysicsQGSP_BIC_AllHP());

}

MyPhysicsList::~MyPhysicsList()
{}

void MyPhysicsList::ConstructParticle()
{
    // Define all standard particles
    G4LeptonConstructor leptonConstructor;
    leptonConstructor.ConstructParticle();

    G4BosonConstructor bosonConstructor;
    bosonConstructor.ConstructParticle();

    G4MesonConstructor mesonConstructor;
    mesonConstructor.ConstructParticle();

    G4BaryonConstructor baryonConstructor;
    baryonConstructor.ConstructParticle();

    G4IonConstructor ionConstructor;
    ionConstructor.ConstructParticle();  // Includes deuteron, triton, alpha, etc.
}
