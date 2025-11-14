import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# --- Parameters ---
m = 100
n_heavy = m * m
csv_file_part1 = "results_part1_all.csv"
csv_file_part3 = "results_part3.csv"
output_image = "plot_part3_bar.png"

# --- Load the Data ---
try:
    df_part1 = pd.read_csv(csv_file_part1)
    df_part3 = pd.read_csv(csv_file_part3)
except FileNotFoundError:
    print(f"Error: One of the files was not found.")
    print(f"Make sure you have both '{csv_file_part1}' and '{csv_file_part3}'.")
    exit()

print("Data loaded. Plotting Part 3 (Bar Chart)...")

# --- Extract ONLY the heavy-load (n=m^2) data ---
heavy_load_part1 = df_part1[df_part1['n'] == n_heavy].iloc[0]
heavy_load_part3 = df_part3[df_part3['n'] == n_heavy].iloc[0]

# --- Setup for Plotting ---
labels = [
    '1. One-Choice (No Info)',
    '2. Partial (k=1)',
    '3. Partial (k=2)',
    '4. Two-Choice (Perfect Info)'
]
gaps = [
    heavy_load_part1['AvgGap_OneChoice'],
    heavy_load_part3['AvgGap_K1'],
    heavy_load_part3['AvgGap_K2'],
    heavy_load_part1['AvgGap_TwoChoice']
]

# --- Create the Plot ---
plt.figure(figsize=(10, 7))
bars = plt.bar(labels, gaps, color=['red', 'orange', 'green', 'blue'])

# --- Customize the Plot ---
plt.title('Part 3: Heavy-Load Gap ($n=m^2$) by Information Level', fontsize=16)
plt.ylabel('Average Gap ($\overline{G_n}$) [Log Scale]', fontsize=12)
plt.xlabel('Strategy', fontsize=12)

# Use a log scale for Y-axis to see all values clearly
plt.yscale('log')

plt.grid(True, which="major", axis='y', linestyle='--', linewidth=0.5)

# Add text labels on top of the bars
plt.bar_label(bars, fmt='%.2f')
plt.tight_layout()

# --- Save and Show ---
plt.savefig(output_image)
print(f"Bar chart saved to '{output_image}'")
# plt.show()