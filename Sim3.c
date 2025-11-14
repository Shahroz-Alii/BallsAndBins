#include <stdio.h>
#include <stdlib.h> // For rand(), srand(), malloc(), calloc(), free(), qsort()
#include <time.h>   // For time()
#include <string.h> // For memcpy()

// --- Simulation Parameters ---
#define M 100        // Number of bins
#define T 50         // Number of runs (repetitions)

const int N_MAX = M * M;

// --- Helper Functions ---

int rand_int(int max) { return rand() % max; }
double rand_double() { return (double)rand() / (double)RAND_MAX; }

int find_max_load(int* bins, int m) {
    int max_load = 0;
    for (int i = 0; i < m; i++) {
        if (bins[i] > max_load) {
            max_load = bins[i];
        }
    }
    return max_load;
}

/**
 * Comparator function for qsort().
 */
int int_compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

// --- Allocation Strategies (Partial Info) ---

/**
 * Strategy k=1 (Median only)
 */
void allocate_partial_k1(int* bins, int m, int median_load) {
    int idx1 = rand_int(m);
    int idx2 = rand_int(m);

    // 1. Ask the "median" question for both bins
    int is_i_above = (bins[idx1] >= median_load);
    int is_j_above = (bins[idx2] >= median_load);

    // 2. Make decision
    if (is_i_above != is_j_above) {
        // Answers differ. Choose the one *not* above (the 'false' one).
        if (!is_i_above) {
            bins[idx1]++;
        } else {
            bins[idx2]++;
        }
    } else {
        // Answers are the same (both above or both below).
        // We have no more info, so tie-break randomly.
        if (rand_double() < 0.5) {
            bins[idx1]++;
        } else {
            bins[idx2]++;
        }
    }
}

/**
 * Strategy k=2 (Median + Quartiles)
 * This logic directly follows the assignment's detailed example.
 */
void allocate_partial_k2(int* bins, int m, int median_load, int q25_load, int q75_load) {
    int idx1 = rand_int(m);
    int idx2 = rand_int(m);

    // 1. Ask Question 1 (Median)
    int is_i_above_med = (bins[idx1] >= median_load);
    int is_j_above_med = (bins[idx2] >= median_load);

    // 2. Check answers
    if (is_i_above_med != is_j_above_med) {
        // Case A: Answers differ. Choose the 'false' (below median) bin.
        if (!is_i_above_med) {
            bins[idx1]++;
        } else {
            bins[idx2]++;
        }
    } else {
        // Case B or C: Answers are the same.
        if (!is_i_above_med) {
            // Case B: Both are BELOW median. Ask Q2.
            // Assignment: "ask if they are among the 75% most loaded"
            // This means: "is load >= q25_load"
            int is_i_above_q25 = (bins[idx1] >= q25_load);
            int is_j_above_q25 = (bins[idx2] >= q25_load);

            if (is_i_above_q25 != is_j_above_q25) {
                // Answers differ.
                // The one that is 'false' is *not* in the 75% most loaded (i.e., it's in the bottom 25%).
                // We choose the "one with smaller load", which is the 'false' one.
                if (!is_i_above_q25) {
                    bins[idx1]++;
                } else {
                    bins[idx2]++;
                }
            } else {
                // Tie: both in 0-25 or both in 25-50. Pick randomly.
                if (rand_double() < 0.5) bins[idx1]++; else bins[idx2]++;
            }
        } else {
            // Case C: Both are ABOVE median. Ask Q2.
            // Assignment: "ask if this bin among the 25% most loaded"
            // This means: "is load >= q75_load"
            int is_i_above_q75 = (bins[idx1] >= q75_load);
            int is_j_above_q75 = (bins[idx2] >= q75_load);

            if (is_i_above_q75 != is_j_above_q75) {
                // Answers differ.
                // We "resolve in favor of the least loaded bin", which is the 'false' one.
                if (!is_i_above_q75) {
                    bins[idx1]++;
                } else {
                    bins[idx2]++;
                }
            } else {
                // Tie: both in 50-75 or both in 75-100. Pick randomly.
                if (rand_double() < 0.5) bins[idx1]++; else bins[idx2]++;
            }
        }
    }
}


// --- Main Simulation ---

int main() {
    srand((unsigned int)time(NULL));

    // Arrays to store the SUM of gaps over T runs
    double* sum_gaps_k1 = (double*)calloc(N_MAX, sizeof(double));
    double* sum_gaps_k2 = (double*)calloc(N_MAX, sizeof(double));

    // A temporary array for sorting
    int* sorted_bins = (int*)malloc(M * sizeof(int));

    if (sum_gaps_k1 == NULL || sum_gaps_k2 == NULL || sorted_bins == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        return 1;
    }

    printf("Running PARTIAL INFO (k=1, k=2) simulation...\n");
    printf("This will be much slower. Please be patient.\n");

    // === Outer Loop: T Repetitions ===
    for (int run = 0; run < T; run++) {
        
        int* bins_k1 = (int*)calloc(M, sizeof(int));
        int* bins_k2 = (int*)calloc(M, sizeof(int));

        // === Inner Loop: n Balls ===
        for (int n = 1; n <= N_MAX; n++) {
            
            // --- Strategy k=1 ---
            // 1. Get thresholds for k=1 (Must do this before allocating)
            memcpy(sorted_bins, bins_k1, M * sizeof(int));
            qsort(sorted_bins, M, sizeof(int), int_compare);
            int median_k1 = sorted_bins[M / 2];
            // 2. Allocate
            allocate_partial_k1(bins_k1, M, median_k1);

            // --- Strategy k=2 ---
            // 1. Get thresholds for k=2 (Must do this before allocating)
            memcpy(sorted_bins, bins_k2, M * sizeof(int));
            qsort(sorted_bins, M, sizeof(int), int_compare);
            int median_k2 = sorted_bins[M / 2];
            int q25_k2 = sorted_bins[M / 4]; // M/4 = 25
            int q75_k2 = sorted_bins[(M * 3) / 4]; // (M*3)/4 = 75
            // 2. Allocate
            allocate_partial_k2(bins_k2, M, median_k2, q25_k2, q75_k2);

            
            // --- Calculate and store gaps ---
            double avg_load = (double)n / M;
            
            double gap_k1 = (double)find_max_load(bins_k1, M) - avg_load;
            double gap_k2 = (double)find_max_load(bins_k2, M) - avg_load;

            sum_gaps_k1[n - 1] += gap_k1;
            sum_gaps_k2[n - 1] += gap_k2;
        }

        free(bins_k1);
        free(bins_k2);
        
        printf("Completed run %d / %d\n", run + 1, T);
    }

    printf("Simulation complete. Calculating averages...\n\n");

    // --- Report Results ---
    int n_light = M;
    int n_heavy = N_MAX;

    printf("--- Average Gap (Gn) Results ---\n\n");
    printf("Strategy\t\tGn at n=m (Light)\tGn at n=m^2 (Heavy)\n");
    printf("------------------------------------------------------------------\n");
    printf("Partial (k=1)\t\t%-10.4f\t%-10.4f\n", sum_gaps_k1[n_light - 1] / T, sum_gaps_k1[n_heavy - 1] / T);
    printf("Partial (k=2)\t\t%-10.4f\t%-10.4f\n", sum_gaps_k2[n_light - 1] / T, sum_gaps_k2[n_heavy - 1] / T);
    printf("------------------------------------------------------------------\n");


    // --- Save Data for Plotting ---
    FILE* f = fopen("results_part3.csv", "w");
    if (f == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
    } else {
        fprintf(f, "n,AvgGap_K1,AvgGap_K2\n");
        for (int n = 1; n <= N_MAX; n++) {
            fprintf(f, "%d,%.5f,%.5f\n",
                n,
                sum_gaps_k1[n - 1] / T,
                sum_gaps_k2[n - 1] / T
            );
        }
        fclose(f);
        printf("\nFull results for plotting saved to 'results_part3.csv'\n");
    }

    // --- Final Cleanup ---
    free(sum_gaps_k1);
    free(sum_gaps_k2);
    free(sorted_bins);

    return 0;
}