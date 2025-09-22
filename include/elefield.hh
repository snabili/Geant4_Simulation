#ifndef RADIAL_ELECTRIC_FIELD_HH
#define RADIAL_ELECTRIC_FIELD_HH

#include "G4ElectricField.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

class RadialElectricField : public G4ElectricField {
public:
    RadialElectricField(G4double fieldStrength);
    virtual ~RadialElectricField();

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;

private:
    G4double fStrength; // Electric field magnitude in V/m
};

#endif
