// Scientific Programming Concepts - 2025
// Practical 9
// Description: This file requires the user to enter a filename which contains a matrix.
// This program will then print to the screen whether the matrix contained in the file
// is a magic square or not.

// Header Files
#include <stdio.h>
#include <stdlib.h>
#define MAX_FILE_NAME 100
#include "magic_square.h"

// Function Prototype
int getlines(char filename[MAX_FILE_NAME]);

int main(){  

    //define our file variable
    FILE *f;  
    char filename[MAX_FILE_NAME];
    printf("Enter file name: ");
    scanf("%s", filename); // Reading from user.
    
    // Function which gets the number of lines
    int n = getlines(filename);

    // Open the file  
    f = fopen(filename, "r");
    if(f == NULL){ // Error checking
    	printf("Cannot open file");
	exit(1);
    }

    int i;
    // Allocating a matrix for storing the magic square
    // as an array of pointers, where each pointer is a row 
    int **magicSquare = malloc(n*sizeof(int*)); 
    for(i=0; i<n; i++){
   	magicSquare[i] = malloc(n*sizeof(int));
    }

    // Inputting integer data into the matrix;
    int j;
    for(i=0; i<n; i++){ // row
    	for(j=0; j<n; j++){ // column
		fscanf(f, "%d", &magicSquare[i][j]);
	}
    }

    // Printing to user.
    printf("This square %s magic. \n", isMagicSquare(magicSquare, n) ? "is" : "is NOT");

    // Freeing each row separately before freeing the array of pointers
    for(i=0; i<n; i++){
    	free(magicSquare[i]);
    }
    free(magicSquare);

    // Close the file
    fclose(f);

    return 0;
}  

// Function to return the number of lines in the file.
int getlines(char filename[MAX_FILE_NAME]) {
    FILE *fp;
    fp = fopen(filename, "r");
    
    int ch_read;
    int count = 0;

    while( (ch_read = fgetc(fp)) != EOF)
    {
        if (ch_read == '\n'){
            count++;
        }
    }

    printf("No. lines, %d\n", count);
    fclose(fp); 
    return count;
}
