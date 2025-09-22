#ifndef TabulatedMagneticField_h
#define TabulatedMagneticField_h 1

#include "G4MagneticField.hh"
#include "globals.hh"
#include <vector>
#include <array>
#include <string>

class TabulatedMagneticField : public G4MagneticField {
public:
    TabulatedMagneticField(const std::string& filename);
    virtual ~TabulatedMagneticField();

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;

private:
    void LoadFieldData(const std::string& filename);
    void InterpolateField(const G4double point[3], G4double* field) const;

    std::vector<std::array<G4double, 6>> fieldGrid; // x, y, z, Bx, By, Bz
    G4double xmin, xmax, ymin, ymax, zmin, zmax;
    G4int Nx, Ny, Nz;
    G4double dx, dy, dz;
};

#endif

