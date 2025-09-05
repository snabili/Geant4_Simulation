#include "mirrormagfield.hh"
#include <cmath>

MirrorMagneticField::MirrorMagneticField(G4double B0, G4double mirrorRatio, G4double Lz, G4double R0)  : fB0(B0), fMirrorRatio(mirrorRatio), fLz(Lz), fR0(R0)
{}

void MirrorMagneticField::GetFieldValue(const G4double point[4], G4double* field) const
{
    G4double z = point[2]; // z-position in global coordinates
    G4double r = std::sqrt(std::pow(point[0],2)+std::pow(point[1],2));
    G4double axialFactor = 0.25 + fMirrorRatio * std::pow(z / fLz, 2);
    G4double radialFactor = std::exp(-r / fR0);

    G4double Bz = fB0 * axialFactor * radialFactor;

    field[0] = 0.0;  // Bx
    field[1] = 0.0;  // By
    field[2] = Bz;   // Bz
}
