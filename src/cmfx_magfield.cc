#include "cmfx_magfield.hh"
#include <cmath>

CMFX_MagField::CMFX_MagField(G4double Bmin_, G4double Bmax_, G4double L_, G4double a_)
   : Bmin(Bmin_), Bmax(Bmax_), L(L_), a(a_) {}

CMFX_MagField::~CMFX_MagField() {}

void CMFX_MagField::GetFieldValue(const G4double Point[4], G4double* Bfield) const {
   G4double x = Point[0];
   G4double y = Point[1];
   G4double z = Point[2];

   G4double r = std::sqrt(x*x + y*y);
   if (r == 0.0) r = 1e-9;

   G4double xi = r / a;
   G4double xi2 = xi * xi;
   G4double xi4 = xi2 * xi2;
   G4double xi5 = xi4 * xi;
   G4double xi_exp = std::exp(-xi2);

   G4double zfrac = z / L;
   G4double Bscale = Bmin + (Bmax - Bmin) * zfrac * zfrac;

   G4double lambda_xi_z = (1.0 / (2.0 * xi4)) * (xi2 - xi2 * xi_exp - 1.0);
   G4double f = 1.0 + (2.0 * lambda_xi_z * xi2) / (1.0 + xi4);

   G4double d_lambda_xi_z_dxi = (
       (-2.0 / xi5) * (xi2 - xi2 * xi_exp - 1.0) +
       (1.0 / xi4) * (2.0 * xi - 2.0 * xi * xi_exp + 2.0 * xi2 * xi_exp)
   );

   G4double df_dxi = (
       2.0 * d_lambda_xi_z_dxi * xi2 +
       4.0 * lambda_xi_z * xi -
       8.0 * lambda_xi_z * xi5 / (1.0 + xi4)
   ) / (1.0 + xi4);

   G4double g_xi = (1.0 / (2.0 * xi4)) * (xi2 - xi2 * xi_exp - 1.0);
   G4double Bz = (Bscale * r * r * z) / (L * L) * (g_xi * xi2 / (1.0 + xi4)) * std::sqrt(2);

   G4double dphi_dr = Bscale * M_PI * (2.0 * r * f + r*r / a * df_dxi);
   G4double Br = dphi_dr / (2.0 * M_PI) * std::sqrt(2);

   G4double cosTheta = x / r;
   G4double sinTheta = y / r;

   if (r > 50.) {
       Bfield[0] = Br * cosTheta;
       Bfield[1] = Br * sinTheta;
       Bfield[2] = Bz;
   } else {
       Bfield[0] = Bfield[1] = Bfield[2] = 0.0;
   }
}



/*CMFX_MagField::CMFX_MagField(G4double Bmin_, G4double Bmax_, G4double L_, G4double a_)
    : Bmin(Bmin_), Bmax(Bmax_), L(L_), a(a_) {}

CMFX_MagField::~CMFX_MagField() {}

void CMFX_MagField::GetFieldValue(const G4double Point[4], G4double* Bfield) const {
    G4double x = Point[0];
    G4double y = Point[1];
    G4double z = Point[2];

    G4double r2 = x*x + y*y;
    G4double r = std::sqrt(r2);
    if (r == 0.0) r = 1e-9;

    // Axial field envelope
    G4double zfrac = z / L;
    G4double Benv = Bmin + (Bmax - Bmin) * zfrac * zfrac;

    // Axial field component from flux gradient
    G4double dBenv_dz = 2.0 * (Bmax - Bmin) * z / (L * L);
    G4double Bz = r2 * dBenv_dz / 2.0;

    // adial field shaping (simple example)
    G4double Br = 0.0;
    if (r > 0.5) {
        Br = Benv * r / L;  // linear radial shaping
    }

    G4double cosTheta = x / r;
    G4double sinTheta = y / r;

    Bfield[0] = Br * cosTheta;
    Bfield[1] = Br * sinTheta;
    Bfield[2] = Bz;
}*/

