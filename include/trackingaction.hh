#include "G4UserTrackingAction.hh"
#include "G4TrackingManager.hh"
#include "G4RichTrajectory.hh"
#include "G4Colour.hh"
#include "G4VisAttributes.hh"


class MyTrackingAction : public G4UserTrackingAction {
public:
    MyTrackingAction() = default;
    virtual ~MyTrackingAction() = default;

    void PreUserTrackingAction(const G4Track* track) override;
};

