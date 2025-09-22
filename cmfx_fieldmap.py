import numpy as np

def cmfx_magnetic_field_analytical(x, y, z, B0, mirror_ratio, L):
    """
    Calculates the magnetic field of a magnetic mirror using an analytical model.
    The coordinates and characteristic length are expected in millimeters.
    """
    r = np.sqrt(x**2 + y**2)

    # Initialize field components
    Bx = np.zeros_like(x)
    By = np.zeros_like(y)
    Bz = np.zeros_like(z)

    # Define mask for valid radial region
    mask = (np.abs(r) < 50.0) | (np.abs(r) > 190.0)

    # Compute axial and radial field components where mask is True
    Bz[mask] = B0 * (1 + mirror_ratio * (z[mask] / L)**2)
    Br = np.zeros_like(r)
    Br[mask] = - (B0 * mirror_ratio / L**2) * r[mask] * z[mask]

    # Convert radial component to Cartesian components
    with np.errstate(divide='ignore', invalid='ignore'):
        Bx[mask] = np.where(r[mask] != 0, Br[mask] * x[mask] / r[mask], 0)
        By[mask] = np.where(r[mask] != 0, Br[mask] * y[mask] / r[mask], 0)

    return Bx, By, Bz

# Magnetic field parameters
B0 = 0.3  # Tesla
mirror_ratio = 9.0 

L_mm = (2.0 / 2.0) * 1000.0  # Convert characteristic length from meters to millimeters
X_mm = 190.0
Y_mm = 190.0

# Create a grid of points in millimeters
x_grid, y_grid, z_grid = np.meshgrid(
    np.linspace(-X_mm, X_mm, 20),
    np.linspace(-Y_mm, Y_mm, 20),
    np.linspace(-L_mm, L_mm, 40)
)

# Calculate the magnetic field components at each grid point
# Pass the length 'L' in millimeters
Bx_grid, By_grid, Bz_grid = cmfx_magnetic_field_analytical(x_grid, y_grid, z_grid, B0, mirror_ratio, L_mm)

# Flatten the multi-dimensional arrays to 1D
x_flat = x_grid.flatten()
y_flat = y_grid.flatten()
z_flat = z_grid.flatten()
Bx_flat = Bx_grid.flatten()
By_flat = By_grid.flatten()
Bz_flat = Bz_grid.flatten()

# Combine the flattened arrays into a single 2D array
data_to_save = np.column_stack((x_flat, y_flat, z_flat, Bx_flat, By_flat, Bz_flat))

# Define the file name and header
filename = "cmfx_field_map_mm.txt"
header = "x(mm) y(mm) z(mm) Bx(T) By(T) Bz(T)"

# Save the data to a text file with a header
np.savetxt(filename, data_to_save, fmt='%.6e', delimiter='\t', header=header, comments='')

print(f"Data successfully saved to {filename}")
Bmag = np.sqrt(Bx_flat**2+By_flat**2+Bz_flat**2)
print(len(Bmag), max(Bmag), min(Bmag))

