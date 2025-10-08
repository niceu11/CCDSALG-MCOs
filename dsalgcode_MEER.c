#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
int compareSuffix(char *str, int idx1, int idx2);
void selectionSort(char *str, int *suffixArray, int n);
void shellSort(char *str, int *suffixArray, int n);
void printAllSuffixes(char *str, int n);
void printSortedSuffixes(char *str, int *suffixArray, int n);
void printSuffixArray(int *suffixArray, int n);
void initializeSuffixArray(int *suffixArray, int n);
void generateRandomDNAString(char *str, int length);
int validateDNAString(char *str);
void processSuffixArray(char *str, int algorithm, char *algorithmName);
double measureExecutionTime(char *str, int algorithm);
void runEmpiricalAnalysis(void);

// Compare two suffixes
int compareSuffix(char *str, int idx1, int idx2)
{
    // Use strcmp to compare the two suffixes
    // str + idx1 points to the start of the first suffix
    // str + idx2 points to the start of the second suffix
    int result = strcmp(str + idx1, str + idx2);
    return result;
}

// Selection Sort
void selectionSort(char *str, int *suffixArray, int n)
{
    int i, j, minIdx, temp;
    i = 0;
    
    // Process each position in the array
    while (i < n - 1)
    {
        minIdx = i;
        j = i + 1;
        
        // Find the actual minimum suffix in remaining arrat
        while (j < n)
        {
            //Compare suffix at position j with current minimum
            if (compareSuffix(str, suffixArray[j], suffixArray[minIdx]) < 0)
            {
                minIdx = j;
            }
            j++;
        }
        
        // Swap the minimum suffix to its correc position
        if (minIdx != i)
        {
            temp = suffixArray[i];
            suffixArray[i] = suffixArray[minIdx];
            suffixArray[minIdx] = temp;
        }
        i++;
    }
}

// Shell Sort
void shellSort(char *str, int *suffixArray, int n)
{
    int i, j, gap, temp;
    gap = n / 2; // Half of array size
    
    // Continue reducing gap until it becomes 0
    while (gap > 0)
    {
        i = gap;
        
        // Perform gapped insertion sort for this gap size
        while (i < n)
        {
            temp = suffixArray[i];
            j = i;
            
            // Shift earlier gap-sorted elements up until correct location is found
            while (j >= gap && compareSuffix(str, suffixArray[j - gap], temp) > 0)
            {
                suffixArray[j] = suffixArray[j - gap];
                j -= gap;
            }
            suffixArray[j] = temp;
            i++;
        }
        gap /= 2; // Reduce for the next iteration
    }
}

// Print all suffixes with their indices
void printAllSuffixes(char *str, int n)
{
    int i;
    
    printf("\nAll suffixes:\n");
    i = 0;
    while (i < n)
    {
        // Print index followed by the suffix starting at that index
        printf("%d: %s\n", i, str + i);
        i++;
    }
}

// Print sorted suffixes
void printSortedSuffixes(char *str, int *suffixArray, int n)
{
    int i;
 
    printf("\nSorted suffixes:\n");
    i = 0;
    while (i < n)
    {
        // Print the suffix at the index stored in suffixArray[i]
        printf("%d: %s\n", suffixArray[i], str + suffixArray[i]);
        i++;
    }
}

// Print suffix array
void printSuffixArray(int *suffixArray, int n)
{
    int i;
    printf("\nSuffix array:\n");
    i = 0;
    while (i < n)
    {
        printf("%d", suffixArray[i]);
        if (i < n - 1)
            printf(" ");
        i++;
    }
    printf("\n");
}

// Initialize suffix array with indices 0 to n - 1
void initializeSuffixArray(int *suffixArray, int n)
{
    int i = 0;
    while (i < n)
    {
        suffixArray[i] = i;
        i++;
    }
}

// Function to generate random DNA string
void generateRandomDNAString(char *str, int length)
{
    char alphabet[] = {'a', 'c', 'g', 't'};
    int i = 0;
    while (i < length)
    {
        str[i] = alphabet[rand() % 4];
        i++;
    }
    str[length] = '\0';
}

// Function to validate DNA string
int validateDNAString(char *str)
{
    int i = 0;
    int isValid = 1;
    while (str[i] != '\0' && isValid == 1)
    {
        if (str[i] != 'a' && str[i] != 'c' && str[i] != 'g' && str[i] != 't')
        {
            isValid = 0;
        }
        i++;
    }
    return isValid;
}

// Function to process a single string with a given algorithm
void processSuffixArray(char *str, int algorithm, char *algorithmName)
{
    int n = strlen(str);
    int *suffixArray = (int *)malloc(n * sizeof(int)); //Allocate memory
    int canProcess = 1;

    // Checks if memory allocation was successful
    if (suffixArray == NULL)
    {
        printf("Memory allocation failed!\n");
        canProcess = 0;
    }

    if (canProcess == 1)
    {
        initializeSuffixArray(suffixArray, n);

        printf("\n========================================\n");
        printf("Algorithm: %s\n", algorithmName);
        printf("Input string: %s\n", str);
        printf("========================================\n");

        printAllSuffixes(str, n);

        // Sort based on selected algorithm
        if (algorithm == 1)
        {
            selectionSort(str, suffixArray, n);
        }
        else if (algorithm == 2)
        {
            shellSort(str, suffixArray, n);
        }

        printSortedSuffixes(str, suffixArray, n);
        printSuffixArray(suffixArray, n);

        free(suffixArray);
    }
}

// Measure execution time
double measureExecutionTime(char *str, int algorithm)
{
    int n = strlen(str);
    int *suffixArray = (int *)malloc(n * sizeof(int));
    double executionTime = -1.0;

    // Proceed only if allocation succeeded
    if (suffixArray != NULL)
    {
        initializeSuffixArray(suffixArray, n);

        clock_t start = clock(); // Record start time

        // Run the selected sorting algorithm
        if (algorithm == 1)
        {
            selectionSort(str, suffixArray, n);
        }
        else if (algorithm == 2)
        {
            shellSort(str, suffixArray, n);
        }

        clock_t end = clock(); // Record end time

        executionTime = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

        free(suffixArray); // Frees allocated memory to prevent overflow
    }

    return executionTime;
}

// Function to run empirical analysis
void runEmpiricalAnalysis()
{
    int numSizes;
    int sampleSize;
    int validInput = 1;
    
    // Get number of different string sizes to test
    printf("\nEnter the number of different string sizes to test: ");
    scanf("%d", &numSizes);
    
    // Check if the number of sizes 1 - 100
    if (numSizes <= 0 || numSizes > 100)
    {
        printf("Invalid number of sizes! Must be between 1 and 100.\n");
        validInput = 0;
    }
    
    if (validInput == 1)
    {
        // Allocate array to store the string sizes
        int *sizes = (int *)malloc(numSizes * sizeof(int));
        if (sizes == NULL)
        {
            printf("Memory allocation failed!\n");
            validInput = 0;
        }
        
        if (validInput == 1)
        {
            int i = 0;
            // Get each string size
            printf("Enter %d string sizes (e.g., 128 256 512 1024 2048): ", numSizes);
            while (i < numSizes && validInput == 1)
            {
                scanf("%d", &sizes[i]);
                // Check if size is positive
                if (sizes[i] <= 0)
                {
                    printf("Invalid size! All sizes must be positive.\n");
                    validInput = 0;
                }
                i++;
            }
            
            if (validInput == 1)
            {
                // Get sample size (k)
                printf("Enter the sample size k (number of trials per size): ");
                scanf("%d", &sampleSize);
                
                // Check if sample size is 1 - 100
                if (sampleSize <= 0 || sampleSize > 1000)
                {
                    printf("Invalid sample size! Must be between 1 and 1000.\n");
                    validInput = 0;
                }
                
                if (validInput == 1)
                {
                    printf("\n========================================\n");
                    printf("Task 4: Empirical Running Time Analysis\n");
                    printf("========================================\n");

                    printf("%-10s %-20s %-20s %-15s\n", "n", "Algorithm", "Avg. Time (ms)", "Sample Size k");
                    printf("----------------------------------------------------------------------------\n");

                    i = 0;
                    // Test each string size
                    while (i < numSizes)
                    {
                        int n = sizes[i];
                        double totalTimeSelection = 0.0; // Time for Selection Sort
                        double totalTimeShell = 0.0; // Time for Shell Sort

                        fflush(stdout);

                        int j = 0;
                        
                        // Run k trials for the current string size
                        while (j < sampleSize)
                        {
                            // Allocate memory for test string
                            char *testStr = (char *)malloc((n + 1) * sizeof(char));
                            if (testStr == NULL)
                            {
                                printf("\nMemory allocation failed for size %d!\n", n);
                                free(sizes);
                                validInput = 0;
                                j = sampleSize; // Exit inner loop
                                i = numSizes; // Exit outer loop
                            }
                            else
                            {
                                // Generate random string
                                generateRandomDNAString(testStr, n);

                                // Measure execution time for both algos
                                totalTimeSelection += measureExecutionTime(testStr, 1);
                                totalTimeShell += measureExecutionTime(testStr, 2);

                                free(testStr); // Free the test string (memory allocation)
                                j++;
                            }
                        }
                        
                        // Calculate and display average times if all trials completed successfully
                        if (validInput == 1)
                        {
                            double avgTimeSelection = totalTimeSelection / sampleSize;
                            double avgTimeShell = totalTimeShell / sampleSize;

                            printf("%-10d %-20s %-20.6f %-15d\n", n, "Selection Sort", avgTimeSelection, sampleSize);
                            printf("%-10d %-20s %-20.6f %-15d\n", n, "Shell Sort", avgTimeShell, sampleSize);
                        }
                        i++;
                    }

                    printf("\n");
                }
            }
            free(sizes); // Free the test string (memory allocation)
        }
    }
}

int main()
{
    srand(time(NULL));  // Seed random number generator with current time
    
    int user;
    char inputStr[1000]; // max user string input
    int running = 1;

    while (running == 1)
    {
        printf("\n==========================================\n");
        printf("         MCO1 CCDSALG - GROUP 14\n");
        printf("==========================================\n");
        printf("1. Sorting Algorithms (Shell & Selection)\n");
        printf("2. Empirical Running Time Analysis\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &user);
        getchar();
        
        switch (user)
        {
        case 1:
            printf("\nEnter a DNA string (only 'a', 'c', 'g', 't'): ");
            fgets(inputStr, sizeof(inputStr), stdin);
            inputStr[strcspn(inputStr, "\n")] = '\0'; // Remove newline

            if (validateDNAString(inputStr) == 0)
            {
                printf("Invalid string! Only characters 'a', 'c', 'g', 't' are allowed.\n");
            }
            else
            {
                processSuffixArray(inputStr, 1, "Selection Sort");
                processSuffixArray(inputStr, 2, "Shell Sort");
            }
            break;

        case 2:
            runEmpiricalAnalysis();
            break;

        case 3:
            printf("\nGoodbye!\n");
            running = 0;
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}
