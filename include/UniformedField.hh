#ifndef UNIFORMFIELD_HH
#define UNIFORMFIELD_HH

#include "G4MagneticField.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"


class UniformedField : public G4MagneticField {
public:
    UniformedField(G4ThreeVector fieldVector);
    virtual ~UniformedField();

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;

private:
    G4ThreeVector fFieldVector; // Constant magnetic field vector
};

#endif

