#include "UniformedField.hh"
#include "G4SystemOfUnits.hh"

UniformedField::UniformedField(G4ThreeVector fieldVector)
    : fFieldVector(fieldVector) {}

UniformedField::~UniformedField() {}

void UniformedField::GetFieldValue(const G4double[4], G4double* field) const {
    field[0] = fFieldVector.x(); // Bx
    field[1] = fFieldVector.y(); // By
    field[2] = fFieldVector.z(); // Bz

    //G4cout << "magnetic field: " << field[0] << ", " << field[1] << ", " << field[2] << G4endl;
}

