/*-------------------------------------------
Programming Project 1: Coding in C: A Total Cell-ebration!
	implements a 1 dimensional version of  
	Conway's Game of Life, 
	a simple simulation of life
Course: CS 211, Fall 2025, UIC
Author: Ali Alkholaki
------------------------------------------- */

#include <stdio.h>
#include <stdbool.h>

const int WORLD_SIZE = 65;

typedef struct cell_struct{
    int localSum; // total sum of local cells, [left] + [me] + [right]: possible values are 0-6
    int status;   // this cell's current status: 0, 1, or 2
    int count;    // running accumulated count of this cell's active status for all generations
} cell;

// self defined function
// takes in the world of cells and initializes first cell in the middle index of the world
// returns nothing
void initializeWorld(cell world[WORLD_SIZE], int initialValue) {
    // checks if index is at center, if it is, initialize value with 1 or 2, if it isn't, initialize value with 0
    for (int i = 0; i < WORLD_SIZE; i++) {
        if (i == 32) {
            world[i].status = initialValue;
            world[i].count = initialValue;
        }
        else {
            world[i].status = 0;
            world[i].count = 0;
        }
    }
}

// converts an integer from 0 to 2186 (inclusive) to its base-3 representation,
// gets stored in reversed order
// returns true if input is within our range (0-2186)
// returns false if input is out of bounds 
bool setValArray(int valArray[7], int rule) {
        int currentRemainder; // This is the remainder of each iteration
        int temp = rule; // This is the value we will continually update for our int to ternary algorithm

        // only enters base-3 algorithm branch if input is valid
        if (rule >= 0 && rule <= 2186) {
            // continually iterate until all remainders are evaluated and we have our base-3 number
            for (int i = 0; i < 7; i++) {
                currentRemainder = temp % 3;
                temp = temp / 3;
                valArray[i] = currentRemainder;
            } 
            return true; // algorithm completed successfully
        }
        else {
            return false; // input out of bounds
        }
        // Task 1 complete
        
} 

// updates localSum of each cell by evaluating cells next to it and around it (back-to-front wrapping)
// takes in the world of cells 
// returns nothing, instead changing the localSums in-place
void setSums(cell world[WORLD_SIZE]) {

    // check if our cell is in the front, back, or middle of the array
    // if it is in the front, we wrap to the back, and vice versa
    // if it is in the middle, we evaluate the cell to the left, the current cell, and the cell to the right
    for (int i = 0; i < WORLD_SIZE; i++) {
        if (i == 0) {
            world[i].localSum = world[WORLD_SIZE - 1].status + world[i].status + world[i+1].status; // front-to-back wrap
        }
        else if (i == WORLD_SIZE - 1) {
            world[i].localSum = world[i - 1].status + world[i].status + world[0].status; // back-to-front wrap
        }
        else {
            world[i].localSum = world[i - 1].status + world[i].status + world[i+1].status; // middle cell
        }
    }
    // Task 4 complete
    return;
}

// evolves the world by creating the next generation of cells based on the rule number
// inputs the world of cells and the ternary array (rule number in base-3 representation)
// returns the total sum of each line of cells
int evolveWorld(cell world[WORLD_SIZE], int ruleValArray[7]) {

    // own example for rule 993
    // if local sum = 0, 3, 4, next generation is 0,
    // if local sum = 6, 5, 1, next generation is 1,
    // if local sum = 2, next generation is 2,
    // for rule 993, ruleValArray = [0, 1, 2, 0, 0, 1, 1] (reversed)

    setSums(world); // update localSums on each evolution
    int totalSum = 0;
    int nextValue; // translation from current value to the next generations value via ruleValArray

    // loop over all cells
    // generating their next values after each loop
    for (int i = 0; i < WORLD_SIZE; i++) {
        nextValue = ruleValArray[world[i].localSum];
        world[i].status = nextValue;
        world[i].count += nextValue; // vertical sum of generations (we will use this later)
        totalSum += world[i].status;
    }

    return totalSum;
    // Task 6 complete
}

// self defined function
// takes in our base-3 representation of the seed and the index we need to analyze
// and returns the symbol representation of it (+, -, or ' ')
char integerToSymbol(int valArray[7], int index) {
    char possibleCharacters[3] = {' ', '-', '+'};

    return possibleCharacters[valArray[index]];
}

// self defined function 
// takes in the world of cells, and simplifies the way we get the total sum of each line
// returns the total sum of statuses of each generation
int getTotalCount(cell world[WORLD_SIZE]) {
    int totalCount = 0;

    // loop over all cells and add their statuses
    for (int i = 0; i < WORLD_SIZE; i++) {
        totalCount += world[i].status;
    }
    return totalCount;
}

// self defined function 
// takes in the world of cells and returns nothing
// simplifies the printing process by directly translating
// status integers into symbols while also perfecting the whitespace
// and formatting of each line
void printWorld(cell world[WORLD_SIZE]) {
    // status -> symbol for each cell
    for (int i = 0; i < WORLD_SIZE; i++) {
        if (world[i].status == 1) {
            printf("-");
        }
        else if (world[i].status == 2) {
            printf("+");
        }
        else if (world[i].status == 0){
            printf(" ");
        }
    }
    printf(" %d \n", getTotalCount(world)); // prints total to the right of the cells
}

int main() {
    // initialization of our cells, rule#, base-3 array, number of generations, and initial cell status, respectively
    cell world[WORLD_SIZE]; 
    int ruleNumber = -1; 
    int ternaryArray[7]; 
    int numGenerations = -1; 
    int initialCellValue = -1; 

    printf("Welcome to the Totalistic Cellular Automaton!\n");

    // here, we read in a rule #, continually prompting until the number 
    // is within the correct range (0-2186)
    while (ruleNumber < 0 || ruleNumber > 2186) {
        printf("Enter the rule # (0-2186): ");
        scanf("%d", &ruleNumber); 
    }
    printf("\n"); // formatting

    // we turn the rule # (int) into a base-3 number with our setValArray() function
    setValArray(ternaryArray, ruleNumber);
    int n = sizeof(ternaryArray) / sizeof(ternaryArray[0]); // get size of our base 3 array

    printf("\nThe value array for rule #%d is ", ruleNumber);

    // prints base-3 is reverse order, which is the correct order since our original array is reversed
    for (int i = 0; i < n; i++) {
        printf("%d", ternaryArray[n - i - 1]);
    }
    printf("\n\n");
    // Task 2 complete
    
    // output the evolution step for all cell neighbor states
    printf("The evolution of all possible states are as follows:\n");
    printf("Local Sum:   6       5       4       3       2       1       0      \n");
    printf("States:    |+++|   |++-|   |++ |   |+- |   |-- |   |-  |   |   |    \n");
    printf("                   |+-+|   |+ +|   |+ -|   |- -|   | - |            \n");
    printf("                   |-++|   | ++|   |-+ |   | --|   |  -|            \n");
    printf("                           |+--|   | +-|   |+  |                    \n");
    printf("                           |-+-|   |- +|   | + |                    \n");
    printf("                           |--+|   | -+|   |  +|                    \n");
    printf("                                   |---|                            \n");
    
    // use our integerToSymbol() function to output the base-3 rule # in symbol form
    printf("New Status: |%c|", integerToSymbol(ternaryArray, 6)); 
    for (int i = 1; i < n; i++) {
        printf("     |%c|", integerToSymbol(ternaryArray, n - i - 1));
    }
    printf("     \n\n");
    // Task 3 complete
    
    // continue reading in amount of generations until the values are correct (1-49)
    while (numGenerations < 1 || numGenerations > 49) {
        printf("Enter the number of generations (1-49): ");     
        scanf("%d", &numGenerations);
        printf("\n");
    }
    // Task 5a complete
    
    // continue reading in the initial status of first cell until it is equal to 1 or 2
    while (initialCellValue < 1 || initialCellValue > 2) {
        printf("Enter the value (1 or 2) for the initial active cell: ");  
        scanf("%d", &initialCellValue);
        printf("\n");
    }
    printf("\n");
    // Task 5b complete

    // initializing the world with our first cells status, count, and localSum value (index-32)
    // using our previously defined functions
    printf("Initializing world & evolving...\n");
    initializeWorld(world, initialCellValue);
    setSums(world);
    printWorld(world);
    // Task 5c complete
         
    // for the rest of the generations, we will continue to evolve the world and print the current evolution 
    // repeating until we run out of generations
    for (int totalGenerations = 0; totalGenerations < numGenerations - 1; totalGenerations++) {
        evolveWorld(world, ternaryArray);
        printWorld(world);
    }
    printf("_________________________________________________________________\n"); // formatting
    // Task 7 complete

    // here, we will print the total of each vertical line, which is the count variable in the cell struct 
    // in 2 different lines, tens and ones place
    // start by printing tens place
    for (int i = 0; i < WORLD_SIZE; i++) {
        int tens = world[i].count / 10;
        if (tens == 0) {
            printf(" ");
        }
        else {
            printf("%d", tens);
        }
    }
    printf("\n");
    
    // printing ones place
    for (int i = 0; i < WORLD_SIZE; i++) {
        int ones = world[i].count % 10;
        if (world[i].count == 0) {
            printf(" ");
        }
        else if (ones == 0) {
            printf("0");
        }
        else {
            printf("%d", ones);
        }
    }
    
    printf("\n"); // ending program with a newline

    return 0;
}
