#include "magfield.hh"
#include <cmath>

ToroidalMagneticField::ToroidalMagneticField(G4double fieldStrength, G4double majorRadius)
    : fFieldStrength(fieldStrength), fMajorRadius(majorRadius) {}

ToroidalMagneticField::~ToroidalMagneticField() {}

void ToroidalMagneticField::GetFieldValue(const G4double Point[4], G4double* Bfield) const {
    G4double x = Point[0];
    G4double y = Point[1];
    G4double z = Point[2];

    G4double r = std::sqrt(x*x + y*y);

    if (r < 1e-6) {
        Bfield[0] = Bfield[1] = Bfield[2] = 0.0;
        return;
    }

    G4double phi = std::atan2(y, x);

    // Simple toroidal field: B ~ 1/R, directed along azimuthal angle
    G4double B_magnitude = fFieldStrength * fMajorRadius / r;

    Bfield[0] = -B_magnitude * std::sin(phi);  // Bx
    Bfield[1] =  B_magnitude * std::cos(phi);  // By
    Bfield[2] = 0.0;                           // Bz
}
