#include "CMFXCombinedField.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>

CMFXCombinedField::CMFXCombinedField(G4MagneticField* B_field, G4double E0, G4double R_max)
    : fMagneticField(B_field), fE0(E0), fR_max(R_max) {}

CMFXCombinedField::~CMFXCombinedField() {}

void CMFXCombinedField::GetFieldValue(const G4double point[4], G4double* field) const {
    // Get magnetic field
    fMagneticField->GetFieldValue(point, field); // field[0], [1], [2] = Bx, By, Bz

    // Compute radial electric field
    G4double x = point[0];
    G4double y = point[1];
    G4double r = std::sqrt(x*x + y*y);

    G4double E_magnitude = (r > 50.0 * mm && r < 190.0 * mm) ? fE0 * r / fR_max : 0.0;

    // Convert to Cartesian components
    field[3] = (r > 50.0 * mm & r < 190.0 *mm) ? -E_magnitude * x / r : 0.0; // Ex
    field[4] = (r > 50.0 * mm & r < 190.0 *mm) ? -E_magnitude * y / r : 0.0; // Ey
    field[5] = 0.0; // Ez

    /*G4cout << "B-field at (" << point[0] << ", " << point[1] << ", " << point[2] << ") = "
       << field[0] << ", " << field[1] << ", " << field[2] << G4endl;*/

}

