#include "cmfxfield.hh"
#include <cmath>

CMFXField::CMFXField(G4ThreeVector eField, MirrorMagneticField* magField)
    : fEField(eField), fMagField(magField) {}

void CMFXField::GetFieldValue(const G4double point[4], G4double* field) const {
    // Radial electric field
    G4double x = point[0];
    G4double y = point[1];
    G4double r = std::sqrt(x*x + y*y);

    if (r > 1e-9 * mm) { // to avoid zero division error
        field[0] = fEField.mag() * x / r; // E_x
        field[1] = fEField.mag() * y / r; // E_y
    } else {
        field[0] = 0.0;
        field[1] = 0.0;
    }
    field[2] = 0.0; // E_z

    // Mirror magnetic field: axial + radial
    G4double B[3];
    fMagField->GetFieldValue(point, B);
    field[3] = B[0]; // B_x
    field[4] = B[1]; // B_y
    field[5] = B[2]; // B_z
}

G4bool CMFXField::DoesFieldChangeEnergy() const {
    return true;
}