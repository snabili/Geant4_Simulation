#include "G4ElectroMagneticField.hh"
#include "G4MagneticField.hh"
#include "G4ThreeVector.hh"

class CMFXCombinedField : public G4ElectroMagneticField {
public:
    CMFXCombinedField(G4MagneticField* B_field, G4double E0, G4double R_max);
    virtual ~CMFXCombinedField();

    virtual void GetFieldValue(const G4double point[4], G4double* field) const override;
    virtual G4bool DoesFieldChangeEnergy() const override { return true; }

private:
    G4MagneticField* fMagneticField;
    G4double fE0;
    G4double fR_max;
};

