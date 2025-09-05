#ifndef RUN_HH
#define RUN_HH

#include "G4UserRunAction.hh"
//#include "g4root.hh"
#include "G4Run.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"


#include "G4Polyline.hh"
#include "G4VisAttributes.hh"
#include "G4VisManager.hh"

#include "construction.hh"

class MyRunAction : public G4UserRunAction
{
public:
	MyRunAction();
	~MyRunAction();

	virtual void BeginOfRunAction(const G4Run*);
	virtual void EndOfRunAction(const G4Run*);

};

#endif
