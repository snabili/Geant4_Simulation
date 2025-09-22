#include "TabulatedMagneticField.hh"
#include <fstream>
#include <sstream>
#include <cmath>
#include <stdexcept>

TabulatedMagneticField::TabulatedMagneticField(const std::string& filename) {
    LoadFieldData(filename);
}

TabulatedMagneticField::~TabulatedMagneticField() {}

void TabulatedMagneticField::LoadFieldData(const std::string& filename) {
    std::ifstream infile(filename);
    if (!infile) throw std::runtime_error("Cannot open field file");

    fieldGrid.clear();
    G4double x, y, z, Bx, By, Bz;
    while (infile >> x >> y >> z >> Bx >> By >> Bz) {
        fieldGrid.push_back({x, y, z, Bx, By, Bz});
    }

    // Infer grid dimensions and spacing
    Nx = Ny = Nz = std::cbrt(fieldGrid.size()); // assumes cubic grid
    xmin = fieldGrid.front()[0];
    ymin = fieldGrid.front()[1];
    zmin = fieldGrid.front()[2];
    xmax = fieldGrid.back()[0];
    ymax = fieldGrid.back()[1];
    zmax = fieldGrid.back()[2];
    dx = (xmax - xmin) / (Nx - 1);
    dy = (ymax - ymin) / (Ny - 1);
    dz = (zmax - zmin) / (Nz - 1);
}

void TabulatedMagneticField::GetFieldValue(const G4double point[4], G4double* field) const {
    InterpolateField(&point[0], field);
}

void TabulatedMagneticField::InterpolateField(const G4double point[3], G4double* field) const {
    G4double x = point[0], y = point[1], z = point[2];

    // Clamp to grid bounds
    x = std::max(xmin, std::min(xmax, x));
    y = std::max(ymin, std::min(ymax, y));
    z = std::max(zmin, std::min(zmax, z));

    // Compute indices
    G4int i = (x - xmin) / dx;
    G4int j = (y - ymin) / dy;
    G4int k = (z - zmin) / dz;

    // Get field from nearest grid point (simple nearest-neighbor)
    G4int idx = i * Ny * Nz + j * Nz + k;
    if (idx >= 0 && idx < fieldGrid.size()) {
        field[0] = fieldGrid[idx][3]; // Bx
        field[1] = fieldGrid[idx][4]; // By
        field[2] = fieldGrid[idx][5]; // Bz
    } else {
        field[0] = field[1] = field[2] = 0.0;
    }
}

