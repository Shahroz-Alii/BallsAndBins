import pandas as pd
import matplotlib.pyplot as plt

# --- Parameters ---
m = 100
csv_file_part1 = "results_part1_all.csv"
csv_file_part3 = "results_part3.csv"
output_image = "plot_part3.png"

# --- Load the Data ---
try:
    df_part1 = pd.read_csv(csv_file_part1)
    df_part3 = pd.read_csv(csv_file_part3)
except FileNotFoundError:
    print(f"Error: One of the files was not found.")
    print(f"Make sure you have both '{csv_file_part1}' and '{csv_file_part3}'.")
    exit()

print("Data loaded. Plotting Part 3 (Partial Info)...")

# --- Create the Plot ---
plt.figure(figsize=(12, 8))

# Plot the four lines to show the "staircase" of improvement
plt.plot(df_part1['n'], df_part1['AvgGap_OneChoice'], label='1. One-Choice (No Info)')
plt.plot(df_part3['n'], df_part3['AvgGap_K1'], label='2. Partial (k=1 Question)', linestyle='--')
plt.plot(df_part3['n'], df_part3['AvgGap_K2'], label='3. Partial (k=2 Questions)', linestyle='--')
plt.plot(df_part1['n'], df_part1['AvgGap_TwoChoice'], label='4. Two-Choice (Perfect Info)')

# --- Customize the Plot ---
plt.title('Part 3: Partial Information vs. Perfect Information ($m=100$)', fontsize=16)
plt.xlabel('Number of Balls ($n$)', fontsize=12)
plt.ylabel('Average Gap ($\overline{G_n}$)', fontsize=12)

# Highlight the n=m (light load) scenario
plt.axvline(x=m, color='red', linestyle=':', linewidth=1.5, label=f'Light Load ($n=m={m}$)')

# Use a log scale for the X-axis
plt.xscale('log')

# A log scale for Y is also helpful here
plt.yscale('log')
plt.ylabel('Average Gap ($\overline{G_n}$) [Log Scale]')

# Add a legend and grid
plt.legend()
plt.grid(True, which="both", linestyle='--', linewidth=0.5)

# --- Save and Show ---
plt.savefig(output_image)
print(f"Plot saved to '{output_image}'")
# plt.show()