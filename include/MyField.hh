#ifndef MYFIELD_HH
#define MYFIELD_HH

#include "G4MagneticField.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"
#include <vector>

class MyField : public G4MagneticField {

public:
    explicit MyField(const G4String& filename);
    ~MyField() override;

    // This is the pure virtual method that must be implemented.
    void GetFieldValue(const G4double point[4], G4double* Bfield) const override;

private:
    // This is a helper function to perform the trilinear interpolation.
    G4ThreeVector InterpolateField(const G4ThreeVector& point) const;

    // Grid properties
    G4int nx, ny, nz;
    G4double x_min, y_min, z_min;
    G4double core;
    G4double dx, dy, dz;

    // 3D vector to store the field data
    std::vector<std::vector<std::vector<G4ThreeVector>>> fGrid;
};

#endif // MYFIELD_HH