import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# --- Parameters ---
m = 100
n_light = m
n_heavy = m * m
csv_file = "results_part1_all.csv"
output_image = "plot_part1_bar.png"

# --- Load the Data ---
try:
    df = pd.read_csv(csv_file)
except FileNotFoundError:
    print(f"Error: The file '{csv_file}' was not found.")
    exit()

print("Data loaded. Plotting Part 1 (Bar Chart)...")

# --- Extract Only the Data We Need ---
# Find the row for n=m
light_load_data = df[df['n'] == n_light].iloc[0]
# Find the row for n=m^2
heavy_load_data = df[df['n'] == n_heavy].iloc[0]

# --- Setup for Plotting ---
labels = [
    '1. One-Choice',
    '2. (1+0.25)-Choice',
    '3. (1+0.50)-Choice',
    '4. (1+0.75)-Choice',
    '5. Two-Choice'
]
light_gaps = [
    light_load_data['AvgGap_OneChoice'],
    light_load_data['AvgGap_Beta_0.25'],
    light_load_data['AvgGap_Beta_0.50'],
    light_load_data['AvgGap_Beta_0.75'],
    light_load_data['AvgGap_TwoChoice']
]
heavy_gaps = [
    heavy_load_data['AvgGap_OneChoice'],
    heavy_load_data['AvgGap_Beta_0.25'],
    heavy_load_data['AvgGap_Beta_0.50'],
    heavy_load_data['AvgGap_Beta_0.75'],
    heavy_load_data['AvgGap_TwoChoice']
]

x = np.arange(len(labels))  # The label locations
width = 0.35  # The width of the bars

# --- Create the Plot ---
fig, ax = plt.subplots(figsize=(14, 8))

# Plot the two groups of bars
rects1 = ax.bar(x - width/2, light_gaps, width, label=f'Light Load ($n=m={m}$)')
rects2 = ax.bar(x + width/2, heavy_gaps, width, label=f'Heavy Load ($n=m^2={n_heavy}$)')

# --- Customize the Plot ---
ax.set_ylabel('Average Gap ($\overline{G_n}$)')
ax.set_title('Part 1: Gap Comparison at Light and Heavy Loads ($m=100$)')
ax.set_xticks(x)
ax.set_xticklabels(labels, rotation=15)
ax.legend()

# Add a log scale on the Y-axis
# This is CRUCIAL for this plot, otherwise the 'Two-Choice' bars
# will be too small to see next to the 'One-Choice' bar.
ax.set_yscale('log')
ax.set_ylabel('Average Gap ($\overline{G_n}$) [Log Scale]')

# Add text labels on top of the bars
ax.bar_label(rects1, padding=3, fmt='%.2f')
ax.bar_label(rects2, padding=3, fmt='%.2f')

fig.tight_layout()

# --- Save and Show ---
plt.savefig(output_image)
print(f"Bar chart saved to '{output_image}'")
# plt.show()