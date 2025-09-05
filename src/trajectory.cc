#include "trajectory.hh"
#include "trackingaction.hh"


MyTrajectory::MyTrajectory(const G4Track* track)
    : G4Trajectory(track) {}

MyTrajectory::~MyTrajectory() {}

void MyTrajectory::DrawTrajectory() const {
    G4Polyline polyline;
    for (size_t i = 0; i < GetPointEntries(); ++i) {
        G4ThreeVector pos = ((G4TrajectoryPoint*)GetPoint(i))->GetPosition();
        polyline.push_back(pos);
    }

    G4Colour color = G4Colour::White(); // Default
    //G4String name = GetParticleDefinition()->GetParticleName();
    G4String name = const_cast<MyTrajectory*>(this)->GetParticleDefinition()->GetParticleName();

    if (name == "neutron") color = G4Colour::Red();
    else if (name == "alpha") color = G4Colour::Green();

    G4VisAttributes attribs(color);
    polyline.SetVisAttributes(&attribs);
    //polyline.Draw();
    G4VVisManager* visManager = G4VVisManager::GetConcreteInstance();
    if (visManager) {
      visManager->Draw(polyline);
    }

}

