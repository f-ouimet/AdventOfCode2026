#include <fstream>
#include <iostream>
#include <string>


//encode char to path Index
int encodeChar(char ch) {
    if (ch == 'r') return 0;
    if (ch == 'o') return 1;
    if (ch == 'y') return 2;
    if (ch == 'g') return 3;
    if (ch == 'b') return 4;
    if (ch == 'v') return 5;
    // else if invalid
    std::cerr << "Error in encoding" << std::endl;
    return -1;
}

bool isAlphabetical(char c) {
    return (c >= 'a' && c <= 'z');
}

int getDistance(int start, int end){
    if (end > start){
        return end-start;
    }
    else{
        return end - start + 6;
    }
}


int getSteps(char start, char end){

    int start_pos = encodeChar(start);
    int end_pos = encodeChar(end);
    return getDistance(start_pos, end_pos);
    //if anything goes wrong
    return -1;
}

int partOne(){

    char pos = 'r';
    char goal;
    int totalSteps = 0;
    int lastPos = 0;

    //open file
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file.\n";
        return 1;
    }
    
    while (file.get(goal)){
        if(isAlphabetical(goal)){
            totalSteps += getSteps(pos, goal);
            pos = goal;
        }
        else{
            return -1; //check if non letters happened
        }
    }
    return totalSteps;
}

int partTwo(){

    int counts[6] = {0}; //mapped with the encode func
    int totalSteps = 0;
    char next;
    int lastPos = 0;

    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file.\n";
        return 1;
    }
    while (file.get(next)){
        if(isAlphabetical(next)){
            counts[encodeChar(next)]++;
        }
    }
    // from here, we should have budgets in roygbv as e.g. [42, 76, 11, 32, 94 ,18]
    // we start from r so we should exhaust r budget first then move to v, from v to o etc. 

    //if theres an r to jump to : 

    while(counts[0] > 0){ //r to r
        counts[0]--;
        totalSteps += 6;
    }
    

    // r to v if v is > 0
    if(counts[5] > 0){
        totalSteps += getDistance(lastPos, 5);
        counts[5]--;
        // v to v steps
        while(counts[5] > 0){
            totalSteps+=6;
            counts[5]--;
        }
        lastPos = 5;
    }
    
    

    //v to b
    if(counts[4] > 0){
        totalSteps += getDistance(lastPos, 4);
        counts[4]--;
        //b
        while(counts[4] > 0){
            totalSteps += 6;
            counts[4]--;
        }
        lastPos = 4;
    }
   

    //b to g
    if(counts[3] > 0){
        totalSteps += getDistance(lastPos, 3);
        counts[3]--;
        //g
        while(counts[3] > 0){
            totalSteps += 6;
            counts[3]--;
        }
        lastPos = 3;
    }

    //g to y
    if(counts[2] > 0){
        totalSteps += getDistance(lastPos, 2);
        counts[2]--;
        //y
        while(counts[2] > 0){
            totalSteps += 6;
            counts[2]--;
        }
        lastPos = 2;
    }

    //y to o
    if(counts[1] > 0){
        totalSteps += getDistance(lastPos, 1);
        counts[1]--;
        //o
        while(counts[1] > 0){
            totalSteps += 6;
            counts[1]--;
        }
        lastPos = 1;
    }


    return totalSteps;
}


int main(){
    std::cout << "Part 1 result: " << partOne() << std::endl;
    std::cout << "Part 2 results: " << partTwo() << std::endl;
    return 0;
}