#include "mirrormagfield.hh"
#include <cmath>
#include "globals.hh"


//  MirrorMagneticField::MirrorMagneticField(G4double B0, G4double mirrorRatio, G4double Lz, G4double R0)  : fB0(B0), fMirrorRatio(mirrorRatio), fLz(Lz), fR0(R0)
//  {}

MirrorMagneticField::MirrorMagneticField(G4double B0, G4double mirrorRatio, G4double Lz)  : fB0(B0), fMirrorRatio(mirrorRatio), fLz(Lz)
{}

void MirrorMagneticField::GetFieldValue(const G4double point[4], G4double* field) const
{
    G4double x = point[0];
    G4double y = point[1];
    G4double z = point[2]; // z-position in global coordinates
    G4double r = std::sqrt(std::pow(point[0],2)+std::pow(point[1],2));
    
    G4double c  = fB0 * fMirrorRatio / std::pow(fLz, 2);
    G4double Bz = fB0 * (1 + fMirrorRatio * std::pow(z / fLz, 2));
    G4double Br = - c * r *  z;

    if (r > 50.0 || r < 185.0){ // default unit is mm
        field[0] = Br * x / r * 1.0;  // Bx
        field[1] = Br * y / r * 1.0;  // By
        field[2] = Bz * 0.1;   // Bz
    }
    else{
        field[0] = field[1] = field[2] = 0.0;
    }
    //G4cout << "z = " << z << ", Bz="<<Bz<<", Br="<<Br<<", Bmag = " << std::sqrt(Br*Br+Bz*Bz) << G4endl;
}