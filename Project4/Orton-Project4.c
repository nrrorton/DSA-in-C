// Area of a selected body of water calculated below using both a
// recursive and iterative approach. 


#include <stdio.h>
#include <stdlib.h>
#define rowDim 20
#define colDim 30


typedef struct RowCol {
    int map_row;
    int map_col;
} RowCol;

typedef struct Stack {
    RowCol stack[rowDim * colDim];
    int top;
} Stack;


char map[rowDim][colDim + 1] = {
    "...............^^^^^^^^^^^....",
    ".......^.....^^^^^^^^^^.......",
    "......^^^...^^^^^^^^^^........",
    "...^^^^^^^^^..................",
    ".^^^^^^^^^....................",
    "^^^^^^^^......................",
    "..............................",
    ".............^................",
    ".............^^...............",
    ".............^^^^.............",
    "............^^^^..............",
    "..............^...............",
    "^.............................",
    "..............................",
    "..........................^^^^",
    ".........................^^^^^",
    "........................^^^^^^",
    ".......................^^^^^^^",
    "........................^^^^^^",
    "..........................^^^^"};

void printMap() {
    for (int i = 0; i < 20; i++)
    {
        printf("%s\n", map[i]);
    }
}

int is_valid(int row, int col) {
    if (row < 0 || row > rowDim - 1 || col < 0 || col > colDim - 1 
        || map[row][col] == '.' || map[row][col] == '#') return 0;
    return 1;
}

int isEmpty(Stack *this) {
    return (this->top == 0);
}

void push(Stack *this, RowCol data) {
    // Disregarding the full case. I know the size of the map.
    this->stack[this->top] = data;
    this->top++;
}

RowCol pop(Stack *this) {
    // Same with the empty case. Tired of fighting the return value. 

    this->top--;

    RowCol data = this->stack[this->top];
    return data;
}

// Add function AreaR - it should return the area of the body of water
// associated with row, col input. Calculate it recursively.
int AreaR(int row, int col) {

    if (!is_valid(row, col)) return 0;

    // else we hit water
    map[row][col] = '#';

    return 1 + AreaR(row - 1, col) + AreaR(row + 1, col) 
    + AreaR(row, col - 1) + AreaR(row, col + 1);
    
}

// Add function AreaI - it should return the area of the body of water
// associated with row, col input. Calculate it iteratively.
int AreaI(int row, int col)
{
    if (!is_valid(row, col)) return 0;

    Stack *location_collection = malloc(sizeof(Stack));
    if (location_collection == NULL) {
        printf("Memory allocation error.\n");
        return -1;
    }
    location_collection->top = 0;

    // Setting locations as a separate struct was extremely
    // difficult for me to reason through. I was used to saving the 
    // coordinate as a tuple but it's obviously not so easy in C. Very much 
    // appreciate the new knowledge of how to do something similar in C now!
    RowCol starting_location;
    starting_location.map_row = row;
    starting_location.map_col = col;

    // We can only be here if water was selected. 
    map[row][col] = '#';
    int area_count = 1;

    push(location_collection, starting_location);

    // Moving up/down a row
    int delta_row[] = {-1, 1, 0, 0};

    // Moving left/right a column
    int delta_col[] = {0, 0, -1, 1};

    while (location_collection->top > 0) {
        // I've used a directions list before, but it was a list of tuples in Python....
        // Having a hard time translating that into here. Brute force it is.

        RowCol curr_location = pop(location_collection);

        // Found a much more efficient way to do this! I'll leave in my mess
        // below to appreciate the teaching moment. 
        for (int i = 0; i < 4; i++)
        {
            int new_row = delta_row[i] + curr_location.map_row;
            int new_col = delta_col[i] + curr_location.map_col;

            if (is_valid(new_row, new_col)) {
                RowCol new_location;
                new_location.map_row = new_row;
                new_location.map_col = new_col;
                map[new_row][new_col] = '#';
                push(location_collection, new_location);
                area_count++;
            }
        }
        /*
        // Repeating myself a TON here...
        if (is_valid(curr_location.map_row - 1, curr_location.map_col)) {
            RowCol up_location;
            up_location.map_row = curr_location.map_row - 1;
            up_location.map_col = curr_location.map_col;
            map[curr_location.map_row - 1][curr_location.map_col] = '#';
            push(location_collection, up_location);
            area_count++;
        }

        if (is_valid(curr_location.map_row + 1, curr_location.map_col)) {
            RowCol down_location;
            down_location.map_row = curr_location.map_row + 1;
            down_location.map_col = curr_location.map_col;
            map[curr_location.map_row + 1][curr_location.map_col] = '#';
            push(location_collection, down_location);
            area_count++;
        }

        if (is_valid(curr_location.map_row, curr_location.map_col - 1)) {
            RowCol left_location;
            left_location.map_row = curr_location.map_row;
            left_location.map_col = curr_location.map_col - 1;
            map[curr_location.map_row][curr_location.map_col - 1] = '#';
            push(location_collection, left_location);
            area_count++;
        }

        if (is_valid(curr_location.map_row, curr_location.map_col + 1)) {
            RowCol right_location;
            right_location.map_row = curr_location.map_row;
            right_location.map_col = curr_location.map_col + 1;
            map[curr_location.map_row][curr_location.map_col + 1] = '#';
            push(location_collection, right_location);
            area_count++;
        }*/
    }

    free(location_collection);
    return area_count;
}


int main() {
    int row, col;
    printf("Enter row (integer): ");
    scanf("%d", &row);
    printf("Enter column (integer): ");
    scanf("%d", &col);
    
    //printf("Area of body of water at row %d, column %d is %d units. \n", row,
      //    col, AreaR(row, col));
    printf("Area of body of water at row %d, column %d is %d units. \n", row,
           col, AreaI(row, col));
    printMap();
    return 0;
}
