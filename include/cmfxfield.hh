// #ifndef CMFXField_HH
// #define CMFXField_HH

// #include "G4ElectroMagneticField.hh"
// #include "G4SystemOfUnits.hh"
// #include "G4ThreeVector.hh"
// #include <cmath>

// class CMFXField : public G4ElectroMagneticField {
// public:
//     //CMFXField();
// 	CMFXField(G4ThreeVector eField, G4ThreeVector bField) : fEField(eField), fBField(bField) {}
//     ~CMFXField() override = default;

//     void GetFieldValue(const G4double point[4], G4double* field) const override;
//     G4bool DoesFieldChangeEnergy() const override;

// private:
// 	G4ThreeVector fEField;
//     G4ThreeVector fBField;
// };

// #endif


#ifndef CMFXField_HH
#define CMFXField_HH

#include "G4ElectroMagneticField.hh"
#include "mirrormagfield.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"
#include "G4MagneticField.hh"
#include <cmath>

class CMFXField : public G4ElectroMagneticField {
public:
    CMFXField(G4ThreeVector eField, MirrorMagneticField* magField);
    //CMFXField(G4ThreeVector eField, G4MagneticField* magField);
    ~CMFXField() override = default;

    void GetFieldValue(const G4double point[4], G4double* field) const override;
    //void GetFieldValue(const G4double point[4], G4double field[4]) const;
    G4bool DoesFieldChangeEnergy() const override;

private:
    G4ThreeVector fEField;
    MirrorMagneticField* fMagField;
};

#endif
