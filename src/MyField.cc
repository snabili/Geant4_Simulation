#include "MyField.hh"
#include "G4SystemOfUnits.hh"
#include "G4ios.hh"

#include <fstream>
#include <iostream>
#include <limits>
#include <cmath>

MyField::MyField(const G4String& filename) {

    // Open the file
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        G4Exception("MyField::MyField", "FileOpenError", FatalException, "Failed to open field map file.");
        return;
    }

    // Skip the header line
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Read all data into a temporary flat vector
    std::vector<G4double> data;
    G4double val;
    while (file >> val) {
        data.push_back(val);
    }
    file.close();

    // Set grid dimensions (must match the Python script)
    nx = 10; ny = 10; nz = 20;

    // Set grid boundaries (must match your Python script, in mm)
    x_min = -230.0 * mm; y_min = -230.0 * mm; z_min = -1000.0 * mm;
    core = -50. *mm;

    G4double x_max = 230.0 * mm; G4double y_max = 230.0 * mm; G4double z_max = 1000.0 * mm;

    // Calculate grid spacing
    dx = (x_max - x_min) / (nx - 1);
    dy = (y_max - y_min) / (ny - 1);
    dz = (z_max - z_min) / (nz - 1);

    // Resize the 3D grid and populate with the data
    fGrid.resize(nx, std::vector<std::vector<G4ThreeVector>>(ny, std::vector<G4ThreeVector>(nz)));

    size_t data_index = 0;
    for (G4int i = 0; i < nx; ++i) {
        for (G4int j = 0; j < ny; ++j) {
            for (G4int k = 0; k < nz; ++k) {
                // The data is (x, y, z, Bx, By, Bz), so skip the first 3 columns
                data_index += 3;
                G4double Bx = data[data_index++];
                G4double By = data[data_index++];
                G4double Bz = data[data_index++];
                fGrid[i][j][k] = G4ThreeVector(Bx, By, Bz);
                //G4cout << "Bx="<<Bx<<", By="<<By<<", Bz="<<Bz<<G4endl;
            }
        }
    }
    
    G4cout << "Field map loaded with " << fGrid.size() * fGrid[0].size() * fGrid[0][0].size() << " points." << G4endl;
}

MyField::~MyField() = default;

void MyField::GetFieldValue(const G4double point[4], G4double* Bfield) const {
    G4ThreeVector fieldVector = InterpolateField(G4ThreeVector(point[0], point[1], point[2]));
    
    Bfield[0] = fieldVector.x();
    Bfield[1] = fieldVector.y();
    Bfield[2] = fieldVector.z();

    /*G4cout << "B-field at (" << point[0] << ", " << point[1] << ", " << point[2] << ") = "
       << Bfield[0] << ", " << Bfield[1] << ", " << Bfield[2] << G4endl;*/


    //G4cout << Bfield[0] << ", " << Bfield[1] << ", " << Bfield[2] << G4endl;
}

G4ThreeVector MyField::InterpolateField(const G4ThreeVector& point) const {
    // Check if the point is within the grid boundaries and outside of the core
    if (point.x() < x_min || point.x() > x_min + (nx - 1) * dx || (point.x() > core && point.x() < core + 100) ||
        point.y() < y_min || point.y() > y_min + (ny - 1) * dy || (point.y() > core && point.y() < core + 100) ||
        point.z() < z_min || point.z() > z_min + (nz - 1) * dz) {
        
        return G4ThreeVector(0.0, 0.0, 0.0);
    }

    // Find the indices of the grid cell
    G4double xi = (point.x() - x_min) / dx;
    G4double yi = (point.y() - y_min) / dy;
    G4double zi = (point.z() - z_min) / dz;

    G4int i = floor(xi);
    G4int j = floor(yi);
    G4int k = floor(zi);

    // Get the field vectors at the 8 corners of the cube
    G4ThreeVector c000 = fGrid[i][j][k];
    G4ThreeVector c100 = fGrid[i+1][j][k];
    G4ThreeVector c010 = fGrid[i][j+1][k];
    G4ThreeVector c001 = fGrid[i][j][k+1];
    G4ThreeVector c101 = fGrid[i+1][j][k+1];
    G4ThreeVector c110 = fGrid[i+1][j+1][k];
    G4ThreeVector c011 = fGrid[i][j+1][k+1];
    G4ThreeVector c111 = fGrid[i+1][j+1][k+1];
    

    // Calculate the normalized distances (weights)
    G4double xd = xi - i;
    G4double yd = yi - j;
    G4double zd = zi - k;

    // Perform the interpolation
    G4ThreeVector fieldVector;
    fieldVector = c000 * (1 - xd) * (1 - yd) * (1 - zd) +
                  c100 * xd * (1 - yd) * (1 - zd) +
                  c010 * (1 - xd) * yd * (1 - zd) +
                  c001 * (1 - xd) * (1 - yd) * zd +
                  c101 * xd * (1 - yd) * zd +
                  c011 * (1 - xd) * yd * zd +
                  c110 * xd * yd * (1 - zd) +
                  c111 * xd * yd * zd;

    G4double B_max_clamp = 3.5 * tesla; // Set a reasonable maximum field, slightly above max mirror field
    G4double B_magnitude = fieldVector.mag();

    // Clamp the field magnitude if it exceeds the maximum
    if (B_magnitude > B_max_clamp) {
        fieldVector *= (B_max_clamp / B_magnitude);
    }

    return fieldVector;
}
