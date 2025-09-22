#ifndef CompositeField_h
#define CompositeField_h 1

#include "G4ElectroMagneticField.hh"
#include "G4ThreeVector.hh"

class CompositeField : public G4ElectroMagneticField {
public:
    CompositeField(G4double E0, G4double r_max, G4double B0, G4double mirror_ratio, G4double L);
    virtual ~CompositeField();

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;
    virtual G4bool DoesFieldChangeEnergy() const override { return true; }

private:
    G4double fE0;           // Electric field strength (V/m)
    G4double fRmax;         // Max radial extent (mm)
    G4double fB0;           // Base magnetic field (T)
    G4double fMirrorRatio; // Mirror ratio
    G4double fLength;       // Characteristic length (mm)
};

#endif

