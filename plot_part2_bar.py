import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# --- Parameters ---
m = 100
n_heavy = m * m
csv_file_part1 = "results_part1_all.csv"
csv_file_part2 = "results_part2.csv"
output_image = "plot_part2_bar.png"

# --- Load the Data ---
try:
    df_part1 = pd.read_csv(csv_file_part1)
    df_part2 = pd.read_csv(csv_file_part2)
except FileNotFoundError:
    print(f"Error: One of the files was not found.")
    print(f"Make sure you have both '{csv_file_part1}' and '{csv_file_part2}'.")
    exit()

print("Data loaded. Plotting Part 2 (Bar Chart)...")

# --- Extract ONLY the heavy-load (n=m^2) data ---
heavy_load_part1 = df_part1[df_part1['n'] == n_heavy].iloc[0]
heavy_load_part2 = df_part2[df_part2['n'] == n_heavy].iloc[0]

# --- Setup for Plotting ---
labels = [
    'b=1 (Perfect Info)',
    'b=100 (b=m)',
    'b=1000 (b=10m)',
    'b=5000 (b=50m)'
]
gaps = [
    heavy_load_part1['AvgGap_TwoChoice'],
    heavy_load_part2['AvgGap_B100'],
    heavy_load_part2['AvgGap_B1000'],
    heavy_load_part2['AvgGap_B5000']
]

# --- Create the Plot ---
plt.figure(figsize=(10, 7))
bars = plt.bar(labels, gaps, color=['blue', 'green', 'orange', 'red'])

# --- Customize the Plot ---
plt.title('Part 2: Impact of Batch Size on Heavy-Load Gap ($n=m^2$)', fontsize=16)
plt.ylabel('Average Gap ($\overline{G_n}$)', fontsize=12)
plt.xlabel('Batch Size ($b$)', fontsize=12)
plt.grid(True, which="major", axis='y', linestyle='--', linewidth=0.5)

# Add text labels on top of the bars
plt.bar_label(bars, fmt='%.2f')

# --- Save and Show ---
plt.savefig(output_image)
print(f"Bar chart saved to '{output_image}'")
# plt.show()