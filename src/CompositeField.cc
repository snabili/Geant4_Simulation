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
    G4double r2 = x*x + y*y;
    G4double r = std::sqrt(r2);
    G4double zLz = std::pow(z / fLength, 2);

    // --- Magnetic Field ---
    G4double Bz = fB0 * (1.0 + fMirrorRatio * zLz);
    G4double Br = - (fB0 * fMirrorRatio / (fLength * fLength)) * r * z;

    G4double Bx = (r > 19.5 * mm && r < 190.) ? Br * x / r : 0.0;
    G4double By = (r > 19.5 * mm && r < 190.) ? Br * y / r : 0.0;

    // --- Electric Field ---
    G4double E_mag = (r > 19.5 * mm && r < 190.) ? fE0 * r / fRmax : 0.0;
    G4double Ex = (r > 19.5 * mm && r < 190.) ? -E_mag * x / r : 0.0;
    G4double Ey = (r > 19.5 * mm && r < 190.) ? -E_mag * y / r : 0.0;
    G4double Ez = 0.0;

    // Assign to field array
    field[0] = Bx;
    field[1] = By;
    field[2] = Bz;
    field[3] = Ex;
    field[4] = Ey;
    field[5] = Ez;

    //G4cout << "magfield: " << Bx <<", "<< By<< ", "<< Bz << ", elefield: " << Ex <<", "<< Ey << ", "<<Ez << ", z = " << z << G4endl;
}

