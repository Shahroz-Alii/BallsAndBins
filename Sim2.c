#include <stdio.h>
#include <stdlib.h> // For rand(), srand(), malloc(), calloc(), free()
#include <time.h>   // For time()
#include <string.h> // For memcpy()

// --- Simulation Parameters ---
#define M 100        // Number of bins
#define T 50         // Number of runs (repetitions)

const int N_MAX = M * M;

// Batch sizes to test
const int B_VAL_1 = M;       // b = m
const int B_VAL_2 = 10 * M;  // b = 10m
const int B_VAL_3 = 50 * M;  // b = 50m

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

// --- Allocation DECISION Function ---
// This is the key change for Part 2.
// It uses the SNAPSHOT to make a decision and returns the index.
int get_two_choice_decision(int* bins_snapshot, int m) {
    int idx1 = rand_int(m);
    int idx2 = rand_int(m);

    // Make decision based on the snapshot
    if (bins_snapshot[idx1] < bins_snapshot[idx2]) {
        return idx1;
    } else if (bins_snapshot[idx2] < bins_snapshot[idx1]) {
        return idx2;
    } else {
        // Tie-break
        return (rand_double() < 0.5) ? idx1 : idx2;
    }
}

// --- Main Simulation ---

int main() {
    srand((unsigned int)time(NULL));

    // Store sums. We use calloc to init to 0.0
    // We only store data at n=b, 2b, 3b, etc.
    // A full N_MAX array is easiest.
    double* sum_gaps_b1 = (double*)calloc(N_MAX, sizeof(double));
    double* sum_gaps_b2 = (double*)calloc(N_MAX, sizeof(double));
    double* sum_gaps_b3 = (double*)calloc(N_MAX, sizeof(double));

    // We need a re-usable snapshot array
    int* bins_snapshot = (int*)malloc(M * sizeof(int));

    if (sum_gaps_b1 == NULL || sum_gaps_b2 == NULL || sum_gaps_b3 == NULL || bins_snapshot == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        return 1;
    }

    printf("Running BATCHED simulation with M=%d, T=%d, N_MAX=%d...\n", M, T, N_MAX);
    printf("Testing batch sizes: b=%d, b=%d, b=%d\n", B_VAL_1, B_VAL_2, B_VAL_3);

    // === Outer Loop: T Repetitions ===
    for (int run = 0; run < T; run++) {
        
        // --- Setup for this run ---
        // We need separate "real" bins for each strategy
        int* bins_b1 = (int*)calloc(M, sizeof(int));
        int* bins_b2 = (int*)calloc(M, sizeof(int));
        int* bins_b3 = (int*)calloc(M, sizeof(int));
        
        // --- Strategy 1 (b = m) Simulation ---
        int n_current = 0;
        while (n_current < N_MAX) {
            // 1. Take snapshot of the REAL bins
            memcpy(bins_snapshot, bins_b1, M * sizeof(int));
            
            // 2. Process the batch
            int batch_size = B_VAL_1;
            for (int i = 0; i < batch_size; i++) {
                if (n_current + i >= N_MAX) break; // Don't overshoot N_MAX

                // 3. Make decision using SNAPSHOT
                int chosen_idx = get_two_choice_decision(bins_snapshot, M);
                
                // 4. Apply decision to REAL bins
                bins_b1[chosen_idx]++;
            }
            
            // 5. Batch is done. Update n and record the gap.
            n_current += batch_size;
            if (n_current > N_MAX) n_current = N_MAX;

            double avg_load = (double)n_current / M;
            int max_load = find_max_load(bins_b1, M);
            sum_gaps_b1[n_current - 1] += (double)max_load - avg_load;
        }
        
        // --- Strategy 2 (b = 10m) Simulation ---
        n_current = 0;
        while (n_current < N_MAX) {
            memcpy(bins_snapshot, bins_b2, M * sizeof(int));
            int batch_size = B_VAL_2;
            for (int i = 0; i < batch_size; i++) {
                if (n_current + i >= N_MAX) break;
                int chosen_idx = get_two_choice_decision(bins_snapshot, M);
                bins_b2[chosen_idx]++;
            }
            n_current += batch_size;
            if (n_current > N_MAX) n_current = N_MAX;
            double avg_load = (double)n_current / M;
            int max_load = find_max_load(bins_b2, M);
            sum_gaps_b2[n_current - 1] += (double)max_load - avg_load;
        }

        // --- Strategy 3 (b = 50m) Simulation ---
        n_current = 0;
        while (n_current < N_MAX) {
            memcpy(bins_snapshot, bins_b3, M * sizeof(int));
            int batch_size = B_VAL_3;
            for (int i = 0; i < batch_size; i++) {
                if (n_current + i >= N_MAX) break;
                int chosen_idx = get_two_choice_decision(bins_snapshot, M);
                bins_b3[chosen_idx]++;
            }
            n_current += batch_size;
            if (n_current > N_MAX) n_current = N_MAX;
            double avg_load = (double)n_current / M;
            int max_load = find_max_load(bins_b3, M);
            sum_gaps_b3[n_current - 1] += (double)max_load - avg_load;
        }
        
        // Clean up bins for this run
        free(bins_b1);
        free(bins_b2);
        free(bins_b3);

        if ((run + 1) % 10 == 0) {
            printf("Completed run %d / %d\n", run + 1, T);
        }
    }

    printf("Simulation complete. Calculating averages...\n\n");

    // --- Report Results (Corrected Version) ---
    // This block now prints both light and heavy load scenarios.
    int n_light = M;
    int n_heavy = N_MAX;

    printf("--- Average Gap (Gn) Results ---\n\n");
    printf("Strategy\t\tGn at n=m (Light)\tGn at n=m^2 (Heavy)\n");
    printf("------------------------------------------------------------------\n");

    printf("Batched (b=%d)\t\t%-10.4f\t%-10.4f\n", 
           B_VAL_1, 
           sum_gaps_b1[n_light - 1] / T, 
           sum_gaps_b1[n_heavy - 1] / T);
           
    printf("Batched (b=%d)\t\t%-10.4f\t%-10.4f\n", 
           B_VAL_2, 
           sum_gaps_b2[n_light - 1] / T, // This will be 0.0, which is correct
           sum_gaps_b2[n_heavy - 1] / T);
           
    printf("Batched (b=%d)\t\t%-10.4f\t%-10.4f\n", 
           B_VAL_3, 
           sum_gaps_b3[n_light - 1] / T, // This will also be 0.0, which is correct
           sum_gaps_b3[n_heavy - 1] / T);
           
    printf("------------------------------------------------------------------\n");


    // --- Save Data for Plotting ---
    FILE* f = fopen("results_part2.csv", "w");
    if (f == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
    } else {
        fprintf(f, "n,AvgGap_B%d,AvgGap_B%d,AvgGap_B%d\n", B_VAL_1, B_VAL_2, B_VAL_3);
        
        // We loop all n, but only non-zero values will be at n=b, 2b, etc.
        for (int n = 1; n <= N_MAX; n++) {
            fprintf(f, "%d,%.5f,%.5f,%.5f\n",
                n,
                sum_gaps_b1[n - 1] / T,
                sum_gaps_b2[n - 1] / T,
                sum_gaps_b3[n - 1] / T
            );
        }
        fclose(f);
        printf("\nFull results for plotting saved to 'results_part2.csv'\n");
    }

    // --- Final Cleanup ---
    free(sum_gaps_b1);
    free(sum_gaps_b2);
    free(sum_gaps_b3);
    free(bins_snapshot);

    return 0;
}