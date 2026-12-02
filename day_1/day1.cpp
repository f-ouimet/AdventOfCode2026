

#include <fstream>
#include <iostream>
#include <string>

int partOne(const int* arr){
    int f_pos = -1, s_pos = -1, t_pos = -1;
    
    // find 3 largest items
    // search array in one pass with tiebreakers
    for (int i = 0; i < 1000; ++i) {
        if (f_pos == -1 || arr[i] > arr[f_pos]) {
            t_pos = s_pos;
            s_pos = f_pos;
            f_pos = i;
        } else if (s_pos == -1 || arr[i] > arr[s_pos]) {
            t_pos = s_pos;
            s_pos = i;
        } else if (t_pos == -1 || arr[i] > arr[t_pos]) {
            t_pos = i;
        }
    }

    return f_pos * s_pos * t_pos;
}

int partTwo(const int* arr){
    int f_pos = -1, s_pos = -1, t_pos = -1;
    
    // find 3 smallest items
    // search array in one pass with tiebreakers
    for (int i = 0; i < 1000; ++i) {
        if (f_pos == -1 || arr[i] < arr[f_pos]) {
            if(arr[i] > 0){
                t_pos = s_pos;
                s_pos = f_pos;
                f_pos = i;
            }
        } else if (s_pos == -1 || arr[i] < arr[s_pos]) {
            if(arr[i] > 0){
                t_pos = s_pos;
                s_pos = i;
            }
        } else if (t_pos == -1 || arr[i] < arr[t_pos]) {
            if(arr[i] > 0)
                t_pos = i;
        }
    }

    return f_pos * s_pos * t_pos;
}


int main() {


    // Declaring and initializing an array
    int arr[1000] = {0};

    // Open the text file for reading
    std::fstream f("input.txt");

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::string s;

    // Read each line from the file
    while (std::getline(f, s)){
        if (s.empty()) continue;
        arr[stoi(s)]++;
    }

    int part_one = partOne(arr);
    int part_two = partTwo(arr);
   
    // mult the IDs
    std::cout << "Part 1 Result: " << part_one << std::endl;
    std::cout << "Part 2 Result: " << part_two << std::endl;
    
    // Close the file
    f.close();
    return 0;
}


