#ifndef CMFX_MAGFIELD_HH
#define CMFX_MAGFIELD_HH

#include "G4MagneticField.hh"
#include "globals.hh"

class CMFX_MagField : public G4MagneticField {
public:
    CMFX_MagField(G4double Bmin, G4double Bmax, G4double L, G4double a);
    virtual ~CMFX_MagField();

    virtual void GetFieldValue(const G4double Point[4], G4double* Bfield) const override;

private:
    G4double Bmin, Bmax, L, a;
};

#endif
