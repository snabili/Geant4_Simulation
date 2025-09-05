#include "G4Trajectory.hh"
#include "G4Polyline.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4VVisManager.hh"


class MyTrajectory : public G4Trajectory {
public:
    MyTrajectory(const G4Track* track);
    virtual ~MyTrajectory();

    void DrawTrajectory() const override;
};

