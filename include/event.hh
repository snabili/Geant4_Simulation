#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"

#include "G4AnalysisManager.hh"
#include "run.hh"

#include "G4ThreeVector.hh"
#include <vector>
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"


#include "G4Polyline.hh"
#include "G4VisAttributes.hh"
#include "G4VisManager.hh"

#include "construction.hh"

struct FusionCandidate {
    G4ThreeVector position;
    G4int trackID;
	const G4Track* track;
};

class MyEventAction : public G4UserEventAction
{
public:
	MyEventAction(MyRunAction*);
	~MyEventAction();

	virtual void BeginOfEventAction(const G4Event*);
	virtual void EndOfEventAction(const G4Event*);
	void AddEdep(G4double edep){ fEdep += edep;}

	void AddNeutronEnergy(G4double energy); // A public method to be called from the stepping action

	std::vector<FusionCandidate> deuterons;
	std::vector<FusionCandidate> tritons;
	std::set<G4int> tracksToKill;

	// G4int fNeutronCount = 0;
	// void AddNeutron() { ++fNeutronCount; }
	// G4int GetNeutronCount() const { return fNeutronCount; }

private:
	G4double fEdep;
	G4double fTotalNeutronEnergy;
	G4int fNeutronCount;
};

#endif
