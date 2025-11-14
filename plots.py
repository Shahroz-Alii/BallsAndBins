import pandas as pd
import matplotlib.pyplot as plt

# --- Parameters ---
m = 100
csv_file = "results_part1_all.csv"
output_image = "plot_part1New.png"

# --- Load the Data ---
try:
    df = pd.read_csv(csv_file)
except FileNotFoundError:
    print(f"Error: The file '{csv_file}' was not found.")
    print("Please run your 'sim_part1.c' simulation first.")
    exit()

print("Data loaded. Plotting Part 1...")

# --- Create the Plot ---
plt.figure(figsize=(12, 8))

# Plot all 5 lines
plt.plot(df['n'], df['AvgGap_OneChoice'], label='1. One-Choice (Baseline)')
plt.plot(df['n'], df['AvgGap_TwoChoice'], label='5. Two-Choice (d=2)')
plt.plot(df['n'], df['AvgGap_Beta_0.25'], label='2. (1+0.25)-Choice', linestyle='--')
plt.plot(df['n'], df['AvgGap_Beta_0.50'], label='3. (1+0.50)-Choice', linestyle='--')
plt.plot(df['n'], df['AvgGap_Beta_0.75'], label='4. (1+0.75)-Choice', linestyle='--')

# --- Customize the Plot ---
plt.title('Part 1: Standard Allocation Strategies ($m=100$)', fontsize=16)
plt.xlabel('Number of Balls ($n$)', fontsize=12)
plt.ylabel('Average Gap ($\overline{G_n}$)', fontsize=12)

# Highlight the n=m (light load) scenario
plt.axvline(x=m, color='red', linestyle=':', linewidth=1.5, label=f'Light Load ($n=m={m}$)')

# Use a log scale for the X-axis to see both n=m and n=m^2 clearly
plt.xscale('log')
plt.legend()
plt.grid(True, which="both", linestyle='--', linewidth=0.5)

# --- Save and Show ---
plt.savefig(output_image)
print(f"Plot saved to '{output_image}'")
# plt.show()