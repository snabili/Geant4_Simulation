#ifndef MIRRORMAGNETICFIELD_HH
#define MIRRORMAGNETICFIELD_HH

#include "G4MagneticField.hh"

class MirrorMagneticField : public G4MagneticField
{
public:
    MirrorMagneticField(G4double B0, G4double mirrorRatio, G4double Lz);
    //MirrorMagneticField(G4double B0, G4double mirrorRatio, G4double Lz, G4double R0);
    virtual ~MirrorMagneticField() {}

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;

private:
    G4double fB0;
    G4double fMirrorRatio;
    G4double fLz;
    G4double fR0;
};

#endif
