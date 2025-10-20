import uproot
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import LogNorm
import argparse

parser = argparse.ArgumentParser(description="Plot histograms from a ROOT file.")
parser.add_argument("root_file", type=str, help="Path to the ROOT file")
args = parser.parse_args()

file = uproot.open(args.root_file)

# Open the ROOT file

# Access the TTree (replace 'tree_name' with the actual name of your tree)
tree = file["EventData"]

# Load all branches into a dictionary of NumPy arrays
data = tree.arrays(library="np")

keys = list(data.keys())

print(data.keys())  # Shows all branch names

dirname = "/Users/saranabili/Desktop/jobHunts/fusion-geant4/plots/histograms/"

for i in range(1, 6):
    plt.figure(figsize=(8, 6))
    if i == 5: 
        j = 2
        i = 1
    else: j = -1
    hist = plt.hist2d(data[keys[i]],data[keys[j]],bins=30,norm=LogNorm(), cmap='viridis')
    plt.colorbar(label='Counts')
    plt.xlabel(keys[i], fontsize=14)
    plt.ylabel(keys[j], fontsize=14)
    plt.title(str(keys[j])+' vs '+str(keys[i]),fontsize=18)
    plt.tight_layout()
    plt.savefig(dirname + str(keys[j])+'_vs_'+str(keys[i])+'.pdf')
    plt.close()

for i in range(1,6):
    plt.figure(figsize=(8, 6))
    plt.hist(data[keys[i]], bins=30, histtype='step',linewidth=2,label=str(keys[i]))
    plt.xlabel(keys[i],fontsize=18)
    plt.title(keys[i],fontsize=18)
    plt.yscale('log')
    plt.tight_layout()
    plt.savefig(dirname + str(keys[i])+'.pdf')
    plt.close()
