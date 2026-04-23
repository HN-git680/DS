#include <stdio.h>
#include "sparse_utils.h"

void printAll() {
    printf("--- Original Text ---\n");
    for(int i = 0; i < lineCount; i++)
        printf("[%d] %s\n", i, lines[i]);

    printf("\n--- Vocabulary Index ---\n");
    for(int i = 0; i < wordCount; i++)
        printf("%d: %s\t", i, words[i]);

    printf("\n\n--- Sparse Matrix (Frequencies) ---\n");
    for(int i = 0; i < lineCount; i++) {
        for(int j = 0; j < wordCount; j++) {
            // Using a dot for zeros makes sparsity visually obvious
            if (matrix[i][j] == 0) printf(". ");
            else printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}
void printSparseArray()
{
    int nonZeroCount = 0;

    for(int i = 0; i < lineCount; i++)
    {
        for(int j = 0; j < wordCount; j++)
        {
            if(matrix[i][j] != 0)
            {
                nonZeroCount++;
            }
        }
    }

    int sparse[10000][3];
    int k = 0;

    for(int i = 0; i < lineCount; i++)
    {
        for(int j = 0; j < wordCount; j++)
        {
            if(matrix[i][j] != 0)
            {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = matrix[i][j];
                k++;
            }
        }
    }

    printf("\nRow  Col  Value\n");

    for(int i = 0; i < k; i++)
    {
        printf("%3d  %3d  %3d\n", sparse[i][0], sparse[i][1], sparse[i][2]);
    }
}

int main() {
    // Logic is hidden away in sparse_utils
    buildMatrix();
    
    // Display results
    printAll();
    printSparseArray();

    return 0;
}