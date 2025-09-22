#include "generator.hh"

MyPrimaryGenerator::MyPrimaryGenerator()
{
    fParticleGun = new G4ParticleGun(1); // one particle per call
    G4ParticleDefinition* geantino = G4ParticleTable::GetParticleTable()->FindParticle("geantino");
    fParticleGun->SetParticleDefinition(geantino);
    fParticleGun->SetParticleEnergy(1 * eV);
}

MyPrimaryGenerator::~MyPrimaryGenerator()
{
    delete fParticleGun;
}

// Helper functions
G4ThreeVector RandomPositionInPlasma()
{
    const G4double pi = 3.141592653589793;
    
    // Define fusion ring parameters
    G4double innerRadius = 18.5 * cm;
    G4double outerRadius = 21.5 * cm;
    G4double length = 1.5 * cm; // axial extent along z


    // Sample radius uniformly in area (not linearly)
    G4double r = std::sqrt(G4UniformRand() * (outerRadius * outerRadius - innerRadius * innerRadius) + innerRadius * innerRadius);
    G4double theta = 2 * pi * G4UniformRand();

    // Convert to Cartesian coordinates in xy-plane
    G4double x = r * std::cos(theta);
    G4double y = r * std::sin(theta);
    G4double z = length * (G4UniformRand() - 0.5); // centered at z = 0

    return G4ThreeVector(x, y, z);
}


G4ThreeVector RandomDirection()
{
    const G4double pi = 3.1416;
    G4double phi = 2 * pi * G4UniformRand();
    G4double costheta = 2 * G4UniformRand() - 1;
    G4double sintheta = std::sqrt(1 - costheta * costheta);

    return G4ThreeVector(sintheta * std::cos(phi), sintheta * std::sin(phi), costheta);
}

void MyPrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    G4ParticleDefinition* deuteron = G4IonTable::GetIonTable()->GetIon(1, 2, 0.0);
    G4ParticleDefinition* triton   = G4IonTable::GetIonTable()->GetIon(1, 3, 0.0);

    for (int i = 0; i < 5; ++i) {
        // randomize position and direction of D & D
        G4ThreeVector position = RandomPositionInPlasma();
        G4ThreeVector dir1 = RandomDirection();
        G4ThreeVector dir2 = -dir1;
        // Inject 1st deuteron
        fParticleGun->SetParticleDefinition(deuteron);
        fParticleGun->SetParticlePosition(position);
        fParticleGun->SetParticleMomentumDirection(dir1);
        fParticleGun->SetParticleEnergy(2 * keV); // original value was 10 keV
        fParticleGun->GeneratePrimaryVertex(anEvent);

        // Inject 2nd deuteron
        fParticleGun->SetParticleDefinition(deuteron); // original value was triton
        fParticleGun->SetParticlePosition(position);
        fParticleGun->SetParticleMomentumDirection(dir2);
        fParticleGun->SetParticleEnergy(2 * keV); // original value was 10 keV
        fParticleGun->GeneratePrimaryVertex(anEvent);
    }
}
