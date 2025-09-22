#include "elefield.hh"
#include <cmath>

RadialElectricField::RadialElectricField(G4double fieldStrength)
    : fStrength(fieldStrength) {}

RadialElectricField::~RadialElectricField() {}

void RadialElectricField::GetFieldValue(const G4double point[4], G4double* field) const {
    G4double x = point[0];
    G4double y = point[1];
    G4double r = std::sqrt(x * x + y * y);
    //G4double epsilon = 1e-6 * mm;
    G4double coreRadius = 5 * cm;
    // Electric field components (Ex, Ey, Ez)
    //if (r == 0.0) {
    if (r < coreRadius){
        field[0] = 0.0;
        field[1] = 0.0;
        field[2] = 0.0;
    } else {
        field[0] = fStrength * x / r;
        field[1] = fStrength * y / r;
        field[2] = 0.0;
    }
}
