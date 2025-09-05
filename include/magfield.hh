#ifndef MAGFIELD_HH
#define MAGFIELD_HH

#include "G4MagneticField.hh"
#include "G4MagIntegratorStepper.hh"
#include "G4ChordFinder.hh"
#include "G4ClassicalRK4.hh"
#include "G4Mag_UsualEqRhs.hh"
#include "G4TransportationManager.hh"

class ToroidalMagneticField : public G4MagneticField {
public:
    ToroidalMagneticField(G4double fieldStrength, G4double majorRadius);
    virtual ~ToroidalMagneticField();

    virtual void GetFieldValue(const G4double Point[4], G4double* Bfield) const;

private:
    G4double fFieldStrength;  // Tesla
    G4double fMajorRadius;    // meters
};

#endif