Geant4 simulation of Centrifugal Mirror Fusion eXperiment [CMFX](https://ireap.umd.edu/research/centrifugal-mirror-fusion-experiment) at UMD.

<img src="plots/eventdisplay/event_display_3D.png" width="500">

# General Information
General idea of this simulation is explained in CMFX.pdf
## Apple Developer
Follow this link to install [GEANT4](https://geant4-dna.in2p3.fr/styled-6/styled-12/index.html). Neccessary packages to run the simulation on macos: qt, root, cmake. Preferably install the packages with homebrew.

## CMFX GEANT4 Simulation
To pull the project:

```bash git clone https://github.com/snabili/Geant4_Simulation.git ``` 

The repository structure is structured as:
```
├── build
│   ├── cmake_install.cmake
│   ├── CMakeCache.txt
│   ├── CMakeFiles
│   ├── cmfx_field_map_mm.txt
│   ├── fusion
│   └── Makefile
├── CMakeLists.txt
├── fusion.cc
├── include
│   ├── action.hh
│   ├── cmfx_magfield.hh
│   ├── CMFXCombinedField.hh
│   ├── cmfxfield.hh
│   ├── CompositeField.hh
│   ├── construction.hh
│   ├── detector.hh
│   ├── elefield.hh
│   ├── event.hh
│   ├── generator.hh
│   ├── magfield.hh
│   ├── mirrormagfield.hh
│   ├── MyField.hh
│   ├── physics.hh
│   ├── run.hh
│   ├── ScoringSD.hh
│   ├── stepping.hh
│   ├── TabulatedMagneticField.hh
│   ├── trackingaction.hh
│   ├── trajectory.hh
│   └── UniformedField.hh
├── macro
│   ├── det.mac
│   ├── fusion.mac
│   ├── run.mac
│   ├── scandet.mac
│   └── vis.mac
├── plots
│   ├── eventdisplay
│   └── magfield_3dplot.pdf
├── README.md
├── src
│   ├── action.cc
│   ├── cmfx_magfield.cc
│   ├── CMFXCombinedField.cc
│   ├── cmfxfield.cc
│   ├── CompositeField.cc
│   ├── detector.cc
│   ├── DetectorConstruction.cc
│   ├── elefield.cc
│   ├── event.cc
│   ├── generator.cc
│   ├── magfield.cc
│   ├── mirrormagfield.cc
│   ├── MyField.cc
│   ├── physics.cc
│   ├── run.cc
│   ├── ScoringSD.cc
│   ├── steppingaction.cc
│   ├── TabulatedMagneticField.cc
│   ├── trackingaction.cc
│   ├── trajectory.cc
│   └── UniformedField.cc
└── tabulated_field.txt
```

To build the simulation:

```
cd build
cmake
```

To compile the area do: ```make -jN``` based on the number of cores ```N=2 to 4```

### Event Display
To run the code interactively and make the event display in ```build``` directory run ```./fusion```. This is not ideal for large number of events, but is useful to make visualization. The visualization setup ran 3 events. 

An event display example for 100 Deuterium-Deuterium with ONLY Axial MAGNETIC FIELD:

<img src="plots/eventdisplay/DD10Evt100Int_MagAxialRadial_3Dview.png" width="500">

