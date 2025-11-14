import pandas as pd
import matplotlib.pyplot as plt

# --- Parameters ---
m = 100
csv_file_part1 = "results_part1_all.csv"
csv_file_part2 = "results_part2.csv"
output_image = "plot_part2.png"

# --- Load the Data ---
try:
    df_part1 = pd.read_csv(csv_file_part1)
    df_part2 = pd.read_csv(csv_file_part2)
except FileNotFoundError:
    print(f"Error: One of the files was not found.")
    print(f"Make sure you have both '{csv_file_part1}' and '{csv_file_part2}'.")
    exit()

print("Data loaded. Plotting Part 2 (Batched)...")

# --- Create the Plot ---
plt.figure(figsize=(12, 8))

# 1. Plot the "perfect" baseline from Part 1
plt.plot(df_part1['n'], df_part1['AvgGap_TwoChoice'], label='Two-Choice (b=1, Perfect Info)')

# 2. Plot the batched strategies from Part 2
#    We only plot non-zero values to avoid lines at the bottom.
plt.plot(df_part2[df_part2['AvgGap_B100'] > 0]['n'], df_part2[df_part2['AvgGap_B100'] > 0]['AvgGap_B100'], label='Batched (b=m=100)', linestyle='--')
plt.plot(df_part2[df_part2['AvgGap_B1000'] > 0]['n'], df_part2[df_part2['AvgGap_B1000'] > 0]['AvgGap_B1000'], label='Batched (b=10m=1000)', linestyle=':')
plt.plot(df_part2[df_part2['AvgGap_B5000'] > 0]['n'], df_part2[df_part2['AvgGap_B5000'] > 0]['AvgGap_B5000'], label='Batched (b=50m=5000)', linestyle=':')

# --- Customize the Plot ---
plt.title('Part 2: Batched Strategy vs. Perfect Information ($m=100$)', fontsize=16)
plt.xlabel('Number of Balls ($n$)', fontsize=12)
plt.ylabel('Average Gap ($\overline{G_n}$)', fontsize=12)

# Highlight the n=m (light load) scenario
plt.axvline(x=m, color='red', linestyle=':', linewidth=1.5, label=f'Light Load ($n=m={m}$)')

# Use a log scale for BOTH axes, this is often needed for batched plots
plt.xscale('log')
plt.yscale('log')
plt.ylabel('Average Gap ($\overline{G_n}$) [Log Scale]')

# Add a legend and grid
plt.legend()
plt.grid(True, which="both", linestyle='--', linewidth=0.5)

# --- Save and Show ---
plt.savefig(output_image)
print(f"Plot saved to '{output_image}'")
# plt.show()