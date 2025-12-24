 /*
================================================================================
    AI-BASED DISK SCHEDULING ALGORITHMS
    Operating Systems 
    
    Implements:
    1. FCFS (First Come First Serve)
    2. SSTF (Shortest Seek Time First)
    3. SCAN (Elevator Algorithm)
    4. C-SCAN (Circular SCAN)
    5. AI-Based Heuristic Scheduler
    
    Author: Akash Mishra 
    Language: C (Standard)
================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// CONSTANTS
// ============================================================================
#define MAX_REQUESTS 50
#define DISK_SIZE 200
#define MAX_SEQUENCE 100

// ============================================================================
// STRUCTURES
// ============================================================================

// Structure to store results of each algorithm
typedef struct {
    char algorithm_name[30];
    int sequence[MAX_SEQUENCE];  // Order of track visits
    int sequence_length;
    int total_head_movement;
    float average_seek_time;
} Result;

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

// Function to calculate absolute value
int abs_value(int x) {
    return (x < 0) ? -x : x;
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(" → ");
    }
    printf("\n");
}

// Function to sort array in ascending order
void sort_ascending(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Function to sort array in descending order
void sort_descending(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// ============================================================================
// ALGORITHM 1: FCFS (FIRST COME FIRST SERVE)
// ============================================================================


void fcfs(int requests[], int n, int head, Result *result) {
    strcpy(result->algorithm_name, "FCFS");
    
    int current = head;
    int total_movement = 0;
    int seq_index = 0;
    
    // Start with initial head position
    result->sequence[seq_index++] = current;
    
    // Visit each request in order
    for (int i = 0; i < n; i++) {
        // Calculate distance to next request
        int distance = abs_value(requests[i] - current);
        total_movement += distance;
        
        // Move to that request
        current = requests[i];
        result->sequence[seq_index++] = current;
    }
    
    result->sequence_length = seq_index;
    result->total_head_movement = total_movement;
    result->average_seek_time = (float)total_movement / n;
}

// ============================================================================
// ALGORITHM 2: SSTF (SHORTEST SEEK TIME FIRST)
// ============================================================================


void sstf(int requests[], int n, int head, Result *result) {
    strcpy(result->algorithm_name, "SSTF");
    
    int current = head;
    int total_movement = 0;
    int seq_index = 0;
    int visited[MAX_REQUESTS] = {0};  // Track visited requests
    
    result->sequence[seq_index++] = current;
    
    // Visit all requests
    for (int i = 0; i < n; i++) {
        int min_distance = DISK_SIZE + 1;
        int closest_index = -1;
        
        // Find nearest unvisited request
        for (int j = 0; j < n; j++) {
            if (!visited[j]) {
                int distance = abs_value(requests[j] - current);
                if (distance < min_distance) {
                    min_distance = distance;
                    closest_index = j;
                }
            }
        }
        
        // Move to closest request
        if (closest_index != -1) {
            visited[closest_index] = 1;
            total_movement += min_distance;
            current = requests[closest_index];
            result->sequence[seq_index++] = current;
        }
    }
    
    result->sequence_length = seq_index;
    result->total_head_movement = total_movement;
    result->average_seek_time = (float)total_movement / n;
}

// ============================================================================
// ALGORITHM 3: SCAN (ELEVATOR ALGORITHM)
// ============================================================================


void scan(int requests[], int n, int head, Result *result) {
    strcpy(result->algorithm_name, "SCAN");
    
    int current = head;
    int total_movement = 0;
    int seq_index = 0;
    
    // Separate into left and right
    int left[MAX_REQUESTS], right[MAX_REQUESTS];
    int left_count = 0, right_count = 0;
    
    for (int i = 0; i < n; i++) {
        if (requests[i] < head) {
            left[left_count++] = requests[i];
        } else {
            right[right_count++] = requests[i];
        }
    }
    
    // Sort: right ascending, left descending
    sort_ascending(right, right_count);
    sort_descending(left, left_count);
    
    result->sequence[seq_index++] = current;
    
    // Move right first
    for (int i = 0; i < right_count; i++) {
        int distance = abs_value(right[i] - current);
        total_movement += distance;
        current = right[i];
        result->sequence[seq_index++] = current;
    }
    
    // If there are left requests, go to end then reverse
    if (left_count > 0) {
        // Go to disk end
        int distance = abs_value((DISK_SIZE - 1) - current);
        total_movement += distance;
        current = DISK_SIZE - 1;
        result->sequence[seq_index++] = current;
        
        // Now service left requests
        for (int i = 0; i < left_count; i++) {
            int distance = abs_value(left[i] - current);
            total_movement += distance;
            current = left[i];
            result->sequence[seq_index++] = current;
        }
    }
    
    result->sequence_length = seq_index;
    result->total_head_movement = total_movement;
    result->average_seek_time = (float)total_movement / n;
}

// ============================================================================
// ALGORITHM 4: C-SCAN (CIRCULAR SCAN)
// ============================================================================


void cscan(int requests[], int n, int head, Result *result) {
    strcpy(result->algorithm_name, "C-SCAN");
    
    int current = head;
    int total_movement = 0;
    int seq_index = 0;
    
    // Separate into left and right
    int left[MAX_REQUESTS], right[MAX_REQUESTS];
    int left_count = 0, right_count = 0;
    
    for (int i = 0; i < n; i++) {
        if (requests[i] < head) {
            left[left_count++] = requests[i];
        } else {
            right[right_count++] = requests[i];
        }
    }
    
    // Sort both in ascending order
    sort_ascending(left, left_count);
    sort_ascending(right, right_count);
    
    result->sequence[seq_index++] = current;
    
    // Move right
    for (int i = 0; i < right_count; i++) {
        int distance = abs_value(right[i] - current);
        total_movement += distance;
        current = right[i];
        result->sequence[seq_index++] = current;
    }
    
    // If left requests exist
    if (left_count > 0) {
        // Go to disk end
        int distance = abs_value((DISK_SIZE - 1) - current);
        total_movement += distance;
        current = DISK_SIZE - 1;
        result->sequence[seq_index++] = current;
        
        // Jump to start (circular - no movement counted)
        current = 0;
        result->sequence[seq_index++] = current;
        
        // Service left requests from start
        for (int i = 0; i < left_count; i++) {
            int distance = abs_value(left[i] - current);
            total_movement += distance;
            current = left[i];
            result->sequence[seq_index++] = current;
        }
    }
    
    result->sequence_length = seq_index;
    result->total_head_movement = total_movement;
    result->average_seek_time = (float)total_movement / n;
}

// ============================================================================
// ALGORITHM 5: AI-BASED HEURISTIC SCHEDULER
// ============================================================================

void ai_scheduler(int requests[], int n, int head, Result *result) {
    strcpy(result->algorithm_name, "AI-Heuristic");
    
    int current = head;
    int total_movement = 0;
    int seq_index = 0;
    
    int remaining[MAX_REQUESTS];
    int wait_time[MAX_REQUESTS] = {0};  // Track waiting time
    int remaining_count = n;
    
    // Copy requests to remaining array
    for (int i = 0; i < n; i++) {
        remaining[i] = requests[i];
    }
    
    result->sequence[seq_index++] = current;
    
    while (remaining_count > 0) {
        // Increase wait time for all remaining requests
        for (int i = 0; i < remaining_count; i++) {
            wait_time[i]++;
        }
        
        int next_index = -1;
        
        // RULE 1: ANTI-STARVATION CHECK
        // If any request waited more than 30% of total requests, serve it
        int max_wait = 0;
        int starving_index = -1;
        for (int i = 0; i < remaining_count; i++) {
            if (wait_time[i] > max_wait) {
                max_wait = wait_time[i];
                starving_index = i;
            }
        }
        
        if (max_wait > n * 0.3) {
            // Priority: Serve starving request
            next_index = starving_index;
        } else {
            // RULE 2: DIRECTION DETECTION
            // Count requests on left and right
            int left_count = 0, right_count = 0;
            
            for (int i = 0; i < remaining_count; i++) {
                if (remaining[i] < current) {
                    left_count++;
                } else {
                    right_count++;
                }
            }
            
            // If most requests (>70%) are in one direction, follow that direction
            if (right_count > left_count * 2) {
                // Most requests to the right - find nearest right
                int min_dist = DISK_SIZE;
                for (int i = 0; i < remaining_count; i++) {
                    if (remaining[i] >= current) {
                        int dist = remaining[i] - current;
                        if (dist < min_dist) {
                            min_dist = dist;
                            next_index = i;
                        }
                    }
                }
            } else if (left_count > right_count * 2) {
                // Most requests to the left - find nearest left
                int min_dist = DISK_SIZE;
                for (int i = 0; i < remaining_count; i++) {
                    if (remaining[i] < current) {
                        int dist = current - remaining[i];
                        if (dist < min_dist) {
                            min_dist = dist;
                            next_index = i;
                        }
                    }
                }
            } else {
                // RULE 3: SSTF FALLBACK
                // Requests are scattered - use nearest neighbor
                int min_dist = DISK_SIZE;
                for (int i = 0; i < remaining_count; i++) {
                    int dist = abs_value(remaining[i] - current);
                    if (dist < min_dist) {
                        min_dist = dist;
                        next_index = i;
                    }
                }
            }
        }
        
        // Move to selected request
        if (next_index != -1) {
            int distance = abs_value(remaining[next_index] - current);
            total_movement += distance;
            current = remaining[next_index];
            result->sequence[seq_index++] = current;
            
            // Remove serviced request
            for (int i = next_index; i < remaining_count - 1; i++) {
                remaining[i] = remaining[i + 1];
                wait_time[i] = wait_time[i + 1];
            }
            remaining_count--;
        }
    }
    
    result->sequence_length = seq_index;
    result->total_head_movement = total_movement;
    result->average_seek_time = (float)total_movement / n;
}

// ============================================================================
// DISPLAY FUNCTIONS
// ============================================================================

// Print individual result
void print_result(Result *result) {
    printf("\n%s:\n", result->algorithm_name);
    printf("  Sequence: ");
    print_array(result->sequence, result->sequence_length);
    printf("  Total Head Movement: %d\n", result->total_head_movement);
    printf("  Average Seek Time: %.2f\n", result->average_seek_time);
}

// Print comparison table
void print_comparison_table(Result results[], int count) {
    printf("\n");
    printf("================================================================================\n");
    printf("                        COMPARISON TABLE                                        \n");
    printf("================================================================================\n");
    printf("%-20s | %-20s | %-20s\n", "Algorithm", "Total Movement", "Avg Seek Time");
    printf("--------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-20s | %-20d | %-20.2f\n", 
               results[i].algorithm_name,
               results[i].total_head_movement,
               results[i].average_seek_time);
    }
    printf("================================================================================\n");
}

// Print analysis
void print_analysis(Result results[], int count) {
    printf("\n");
    printf("================================================================================\n");
    printf("                             ANALYSIS                                           \n");
    printf("================================================================================\n");
    
    // Find best and worst
    int best = 0, worst = 0;
    for (int i = 1; i < count; i++) {
        if (results[i].total_head_movement < results[best].total_head_movement) {
            best = i;
        }
        if (results[i].total_head_movement > results[worst].total_head_movement) {
            worst = i;
        }
    }
    
    printf("\n✓ BEST PERFORMER: %s\n", results[best].algorithm_name);
    printf("  Total Head Movement: %d tracks\n", results[best].total_head_movement);
    printf("  Average Seek Time: %.2f tracks/request\n", results[best].average_seek_time);
    
    printf("\n✗ WORST PERFORMER: %s\n", results[worst].algorithm_name);
    printf("  Total Head Movement: %d tracks\n", results[worst].total_head_movement);
    printf("  Average Seek Time: %.2f tracks/request\n", results[worst].average_seek_time);
    
    float improvement = ((float)(results[worst].total_head_movement - 
                                 results[best].total_head_movement) / 
                        results[worst].total_head_movement) * 100;
    
    printf("\n➤ IMPROVEMENT: %.2f%% reduction in head movement\n", improvement);
    
    printf("\n");
    printf("================================================================================\n");
}
// ============================================================================
// MAIN FUNCTION
// ============================================================================

int main() {
    int requests[MAX_REQUESTS];
    int n, head;
    
    // Header
    printf("================================================================================\n");
    printf("              AI-BASED DISK SCHEDULING ALGORITHMS                               \n");
    printf("                   Operating Systems Project                                    \n");
    printf("================================================================================\n\n");
    
    // Input: Number of requests
    printf("Enter number of disk requests (max %d): ", MAX_REQUESTS);
    scanf("%d", &n);
    
    if (n <= 0 || n > MAX_REQUESTS) {
        printf("Invalid number of requests! Using default: 8\n");
        n = 8;
        int default_requests[] = {82, 170, 43, 140, 24, 16, 190, 50};
        for (int i = 0; i < n; i++) {
            requests[i] = default_requests[i];
        }
    } else {
        // Input: Disk requests
        printf("\nEnter %d disk requests (0-%d):\n", n, DISK_SIZE - 1);
        for (int i = 0; i < n; i++) {
            printf("  Request %d: ", i + 1);
            scanf("%d", &requests[i]);
            
            // Validate
            if (requests[i] < 0 || requests[i] >= DISK_SIZE) {
                printf("  Invalid track! Must be between 0 and %d. Using 50.\n", DISK_SIZE - 1);
                requests[i] = 50;
            }
        }
    }
    
    // Input: Initial head position
    printf("\nEnter initial head position (0-%d): ", DISK_SIZE - 1);
    scanf("%d", &head);
    
    if (head < 0 || head >= DISK_SIZE) {
        printf("Invalid position! Using default: 50\n");
        head = 50;
    }
    
    // Display input
    printf("\n");
    printf("================================================================================\n");
    printf("                           INPUT SUMMARY                                        \n");
    printf("================================================================================\n");
    printf("Initial Head Position: %d\n", head);
    printf("Number of Requests: %d\n", n);
    printf("Disk Requests: ");
    print_array(requests, n);
    printf("Disk Size: 0 to %d\n", DISK_SIZE - 1);
    printf("================================================================================\n");
    
    // Run all algorithms
    printf("\n");
    printf("================================================================================\n");
    printf("                    RUNNING ALL ALGORITHMS...                                   \n");
    printf("================================================================================\n");
    
    Result results[5];
    
    fcfs(requests, n, head, &results[0]);
    print_result(&results[0]);
    
    sstf(requests, n, head, &results[1]);
    print_result(&results[1]);
    
    scan(requests, n, head, &results[2]);
    print_result(&results[2]);
    
    cscan(requests, n, head, &results[3]);
    print_result(&results[3]);
    
    ai_scheduler(requests, n, head, &results[4]);
    print_result(&results[4]);
    
    // Display comparison
    print_comparison_table(results, 5);
    
    // Display analysis
    print_analysis(results, 5);
    
    // Viva points
    print_viva_points();
    
    printf("\n");
    printf("================================================================================\n");
    printf("                    PROGRAM COMPLETED SUCCESSFULLY                              \n");
    printf("================================================================================\n");
    
    return 0;
}
