#include <stdio.h>
#include <stdlib.h>
#include <time.h> 

#define M 100        // Number of bins
#define T 50         // Number of runs (repetitions)


#define BETA_1 0.25
#define BETA_2 0.50
#define BETA_3 0.75

// We will track n up to M*M
const int N_MAX = M * M; 

int rand_int(int max) {
    return rand() % max;
}

double rand_double() {
    return (double)rand() / (double)RAND_MAX;
}

int find_max_load(int* bins, int m) {
    int max_load = 0;
    for (int i = 0; i < m; i++) {
        if (bins[i] > max_load) {
            max_load = bins[i];
        }
    }
    return max_load;
}

void allocate_one_choice(int* bins, int m) {
    int idx = rand_int(m);
    bins[idx]++;
}

void allocate_two_choice(int* bins, int m) {
    int idx1 = rand_int(m);
    int idx2 = rand_int(m);

    if (bins[idx1] < bins[idx2]) {
        bins[idx1]++;
    } else if (bins[idx2] < bins[idx1]) {
        bins[idx2]++;
    } else {
        // Tie-break
        if (rand_double() < 0.5) {
            bins[idx1]++;
        } else {
            bins[idx2]++;
        }
    }
}

void allocate_beta_choice(int* bins, int m, double beta) {
    if (rand_double() < beta) {
        allocate_two_choice(bins, m);
    } else {
        allocate_one_choice(bins, m);
    }
}

int main() {
    srand((unsigned int)time(NULL));

    double* sum_gaps_one = (double*)calloc(N_MAX, sizeof(double));
    double* sum_gaps_two = (double*)calloc(N_MAX, sizeof(double));
    double* sum_gaps_b1 = (double*)calloc(N_MAX, sizeof(double)); // NEW (for Beta=0.25)
    double* sum_gaps_b2 = (double*)calloc(N_MAX, sizeof(double)); // NEW (for Beta=0.50)
    double* sum_gaps_b3 = (double*)calloc(N_MAX, sizeof(double)); // NEW (for Beta=0.75)

    printf("Running ALL Part 1 strategies with M=%d, T=%d, N_MAX=%d...\n", M, T, N_MAX);

    // === Outer Loop: T Repetitions ===
    for (int run = 0; run < T; run++) {
        
        int* bins_one = (int*)calloc(M, sizeof(int));
        int* bins_two = (int*)calloc(M, sizeof(int));
        int* bins_b1 = (int*)calloc(M, sizeof(int)); 
        int* bins_b2 = (int*)calloc(M, sizeof(int)); 
        int* bins_b3 = (int*)calloc(M, sizeof(int));

        if (bins_one == NULL || bins_two == NULL || bins_b1 == NULL || bins_b2 == NULL || bins_b3 == NULL) {
            fprintf(stderr, "Error allocating memory for bins.\n");
            return 1;
        }

        // === Inner Loop: n Balls ===
        for (int n = 1; n <= N_MAX; n++) {
            
 
            allocate_one_choice(bins_one, M);
            allocate_two_choice(bins_two, M);
            allocate_beta_choice(bins_b1, M, BETA_1); 
            allocate_beta_choice(bins_b2, M, BETA_2); 
            allocate_beta_choice(bins_b3, M, BETA_3);

            // 2. Calculate gap for this (n, run)
            double avg_load = (double)n / M;
            
            double gap_one = (double)find_max_load(bins_one, M) - avg_load;
            double gap_two = (double)find_max_load(bins_two, M) - avg_load;
            double gap_b1 = (double)find_max_load(bins_b1, M) - avg_load; 
            double gap_b2 = (double)find_max_load(bins_b2, M) - avg_load; 
            double gap_b3 = (double)find_max_load(bins_b3, M) - avg_load;

            // 3. Add to the sum
            sum_gaps_one[n - 1] += gap_one;
            sum_gaps_two[n - 1] += gap_two;
            sum_gaps_b1[n - 1] += gap_b1; 
            sum_gaps_b2[n - 1] += gap_b2; 
            sum_gaps_b3[n - 1] += gap_b3; 
        }

        // Clean up bins for this run
        free(bins_one);
        free(bins_two);
        free(bins_b1); // NEW
        free(bins_b2); // NEW
        free(bins_b3); // NEW
        
        // Progress indicator
        if ((run + 1) % 10 == 0) {
            printf("Completed run %d / %d\n", run + 1, T);
        }
    }

    printf("Simulation complete. Calculating averages...\n\n");

    // --- Report Results ---
    int n_light = M;
    int n_heavy = N_MAX;
    
    printf("--- Average Gap (Gn) Results ---\n\n");
    printf("Strategy\t\tGn at n=m (Light)\tGn at n=m^2 (Heavy)\n");
    printf("------------------------------------------------------------------\n");
    printf("1. One-Choice\t\t%-10.4f\t%-10.4f\n", sum_gaps_one[n_light - 1] / T, sum_gaps_one[n_heavy - 1] / T);
    printf("2. Two-Choice\t\t%-10.4f\t%-10.4f\n", sum_gaps_two[n_light - 1] / T, sum_gaps_two[n_heavy - 1] / T);
    printf("3. (1+%.2f)-Choice\t%-10.4f\t%-10.4f\n", BETA_1, sum_gaps_b1[n_light - 1] / T, sum_gaps_b1[n_heavy - 1] / T);
    printf("4. (1+%.2f)-Choice\t%-10.4f\t%-10.4f\n", BETA_2, sum_gaps_b2[n_light - 1] / T, sum_gaps_b2[n_heavy - 1] / T);
    printf("5. (1+%.2f)-Choice\t%-10.4f\t%-10.4f\n", BETA_3, sum_gaps_b3[n_light - 1] / T, sum_gaps_b3[n_heavy - 1] / T);
    printf("------------------------------------------------------------------\n");


    // --- Save Data for Plotting ---
    FILE* f = fopen("results_part1_all.csv", "w"); // NEW filename
    if (f == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
    } else {
        // Write the header row
        fprintf(f, "n,AvgGap_OneChoice,AvgGap_TwoChoice,AvgGap_Beta_%.2f,AvgGap_Beta_%.2f,AvgGap_Beta_%.2f\n", BETA_1, BETA_2, BETA_3);
        
        // Write one row for each value of n
        for (int n = 1; n <= N_MAX; n++) {
            fprintf(f, "%d,%.5f,%.5f,%.5f,%.5f,%.5f\n",
                n,
                sum_gaps_one[n - 1] / T,
                sum_gaps_two[n - 1] / T,
                sum_gaps_b1[n - 1] / T, 
                sum_gaps_b2[n - 1] / T, 
                sum_gaps_b3[n - 1] / T  
            );
        }
        fclose(f);
        printf("\nFull results for plotting saved to 'results_part1_all.csv'\n");
    }

    free(sum_gaps_one);
    free(sum_gaps_two);
    free(sum_gaps_b1); 
    free(sum_gaps_b2); 
    free(sum_gaps_b3); 

    return 0;
}