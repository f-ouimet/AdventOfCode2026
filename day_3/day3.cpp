#include <fstream>
#include <iostream>
#include <string>



int partOne(){
    // store all trees in coordinates
    // 0 is ground, 1 is tree
    int grid[141*141] = {0}; //141 x 141 grid
    char tile;
    std::ifstream file("input");
    if (!file.is_open()) {
        std::cerr << "Error opening file.\n";
        return 1;
    }
    
    int pos = 0;
    while (file.get(tile)){
        if(tile == '.'){
            grid[pos] = 0;
            pos++;
        }
        else if(tile == '#'){
            grid[pos] = 1;
            pos++;
        }   
    }


    /* grid is 0 indexed
               0.   .   140
               .        .
               .        .
               . .      19880
    */

    // for each tree on the map, check if theres a square in the same row
    // if there is, check if squares down the columns of equal distance.

    //should result in O(n^3) or O(n^4)
    //outer loop finding top left corner square

    int totSquares = 0;
    int curPos = 0;

    //outer loop search for top left corner trees
    for(int i = 0; i < 141*141 ; i++){

        // tree hit
        if(grid[i]==1){
            curPos = i;

            // check if we are not already at the end of a row
            if(curPos % 141 != 140){
                int rowSquare = curPos + 1;

                //inner loop finding tree on same row
                while(rowSquare % 141 != 0){
                    // if we get a tree on the same row
                    if(grid[rowSquare] == 1){
                        int dist = rowSquare - curPos;
                        // BR corner must still be inside the grid
                        if(curPos + dist + dist * 141 < 141*141 &&
                           grid[curPos + dist * 141] == 1 && grid[curPos + dist + dist * 141] == 1){
                            totSquares++;
                        }

                    }

                    rowSquare++;
                }
            }
        }

    }

    return totSquares;

}


// part two is the same as part one, but we also check rotations. We can assume that we always check a rotated square from its top square
// and then check downwards diagonals like right+down. If we find a diagonaled square, check the other diagonals of left:down and the bottom-most square of the square
// if all these are a tree then a square is there :)

int partTwo(){
    // store all trees in coordinates
    // 0 is ground, 1 is tree
    int grid[141*141] = {0}; //141 x 141 grid
    char tile;
    std::ifstream file("input");
    if (!file.is_open()) {
        std::cerr << "Error opening file.\n";
        return 1;
    }
    
    int pos = 0;
    while (file.get(tile)){
        if(tile == '.'){
            grid[pos] = 0;
            pos++;
        }
        else if(tile == '#'){
            grid[pos] = 1;
            pos++;
        }   
    }

    /* grid is 0 indexed
               0.   .   140
               .        .
               .        .
               . .      19880
    */

    // pick two trees A and B as one side of the square
    // we check for any rotation including 0 degrees, so it calculates part 1 at the same time.
    
    int totSquares = 0;

    //outer loop for corner A tree
    for(int a = 0; a < 141*141; a++){

        if(grid[a] != 1) continue;
        int rowA = a / 141;
        int colA = a % 141;

        //inner loop for right corner tree B, same row or below
        for(int b = a + 1; b < 141*141; b++){
            if(grid[b] != 1) continue;
            int distRow = b / 141 - rowA;
            int distCol = b % 141 - colA;
            if(distCol <= 0) continue; // B must be strictly to the right

            // check for tree C = A + (distCol, -distRow) and tree D = B + (distCol, -distRow) inside the grid
            int rowC = rowA + distCol;
            int colC = colA - distRow;
            int rowD = rowC + distRow;
            int colD = colC + distCol;
            if(colC < 0 || rowD >= 141) continue;

            if(grid[rowC * 141 + colC] == 1 && grid[rowD * 141 + colD] == 1){
                totSquares++;
            }
        }
    }

    return totSquares;

}


int main(){
    std::cout << "Part 1 result: " << partOne() << "\n";
    std::cout << "Part 2 result: " << partTwo() << std::endl;
    return 0;
}