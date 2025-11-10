import numpy as np
import math

# --- INPUT PARAMETERS (Step 1) ---
N_DENSITY = 1e14      # Deuterium Ion Density (n_D) in ions/cm^3
PLASMA_TEMP_KEV = 1.0 # Plasma Temperature (T) in keV
VOLUME = 292.0        # Plasma Volume (V) in cm^3

# --- D-D Reactivity Function (Step 2) ---

def calculate_dd_reactivity(T_kev):
    """
    Function to estimate DD reactivity using fit function on xsec vs E plot
    for lower energies this value is not very well knowsn
    for T_kev <= 25 keV used a Maxwellian energy distribution formula
    """
    if T_kev <= 0:
        return 0.0
    
    # Fit Constants for the fit (Simplified version of the Bosch-Hale fit structure) --> not sure what is it ???
    T = T_kev
    
    # Fit with Maxwellian dist function: a / T^(2/3) * exp(-b / T^(1/3))
    # a, b values specifically used for DD --> not sure if it's actually correct
    # maybe add some systematic uncertainties for these values ??
    A_FIT = 1.1e-14
    B_FIT = 18.76
    
    # exponent term
    exp_term = np.exp(-B_FIT / (T**(1/3)))
    
    # 1st term
    prefactor = A_FIT / (T**(2/3))
    
    reactivity = prefactor * exp_term
    
    return reactivity

# --- Main Calculation (Step 3) ---

# Calculate reactivity
reactivity_sv = calculate_dd_reactivity(PLASMA_TEMP_KEV)

# Calculate total reaction rate (R)
# R = 0.5 * n_D^2 * <sigma*v> * V
reaction_rate = 0.5 * (N_DENSITY**2) * reactivity_sv * VOLUME

# Calculate Neutron Production Rate (R_n)
# D-D has approx 50% branching ratio to produce a neutron
NEUTRON_BRANCH_RATIO = 0.5
neutron_rate = reaction_rate * NEUTRON_BRANCH_RATIO

# --- Output ---
print("--" * 40)
print(f"--- D-D Thermal Plasma Rate Estimation ---")
print(f"Temperature (T): {PLASMA_TEMP_KEV:.1f} keV")
print(f"Ion Density (n_D): {N_DENSITY:.2e} ions/cm^3")
print(f"Plasma Volume (V): {VOLUME:.1f} cm^3")
print("**" * 40)
print(f"D-D Reactivity (<sigma v>): {reactivity_sv:.3e} cm^3/s")
print(f"Total Fusion Rate (R): {reaction_rate:.2e} reactions/s")
print(f"Analytical Neutron Source Rate (R_n): {neutron_rate:.2e} neutrons/s")
print("--" * 40)

