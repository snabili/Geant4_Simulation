#include "trackingaction.hh"
#include "trajectory.hh"

#include "G4Trajectory.hh"

void MyTrackingAction::PreUserTrackingAction(const G4Track* track)
{
    fpTrackingManager->SetStoreTrajectory(true);
    fpTrackingManager->SetTrajectory(new G4Trajectory(track));

    G4Trajectory* trajectory = new G4Trajectory(track);
    fpTrackingManager->SetTrajectory(trajectory);
}

