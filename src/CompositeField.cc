#include "CompositeField.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>

CompositeField::CompositeField(G4double E0, G4double r_max, G4double B0, G4double mirror_ratio, G4double L)
    : fE0(E0), fRmax(r_max), fB0(B0), fMirrorRatio(mirror_ratio), fLength(L) {}

CompositeField::~CompositeField() {}

void CompositeField::GetFieldValue(const G4double point[4], G4double* field) const {
    G4double x = point[0];
    G4double y = point[1];
    G4double z = point[2];
    G4double r = std::sqrt(x*x + y*y);

    // --- Magnetic Field ---
    G4double Bz = fB0 * (1.0 + fMirrorRatio * std::pow(z / fLength, 2));
    G4double Br = - (fB0 * fMirrorRatio / (fLength * fLength)) * r * z;

    G4double Bx = (r > 1.0 * mm) ? Br * x / r : 0.0;
    G4double By = (r > 1.0 * mm) ? Br * y / r : 0.0;

    // --- Electric Field ---
    G4double E_mag = (r > 1.0 * mm) ? fE0 * r / fRmax : 0.0;
    G4double Ex = (r > 1.0 * mm) ? -E_mag * x / r : 0.0;
    G4double Ey = (r > 1.0 * mm) ? -E_mag * y / r : 0.0;
    G4double Ez = 0.0;

    // Assign to field array
    field[0] = Bx;
    field[1] = By;
    field[2] = Bz;
    field[3] = Ex;
    field[4] = Ey;
    field[5] = Ez;
}

