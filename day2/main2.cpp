#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>


const std::string SEQ = "roygbv";

std::unordered_map<char, int> POSITION;
int N ;

void createPosition(std::string seq =  "roygbv") {
    int i = 0;
    for (auto c: seq) {
        POSITION[c] = i++;
    }

    N = seq.size();
}

// Returns <Next_Position>
std::pair<int,int> pickFarthest(int currentPos, std::unordered_map<int, int> & freqTable) {
    int pos; int distance = N;
    for (int i =0; i< N; i++) {
        pos = currentPos - i;
        if (pos < 0) pos += N;
        distance = N - i;

        if (freqTable[pos]) return std::pair<int,int> { pos, distance};
    }

    return {pos, distance};
}

// int nextDistance(int currentPos, int nextPos) {
//     int next_distance = (POSITION[nextPos] - POSITION[currentPos]) % N;
//     if(next_distance < 1) next_distance += N;
//     return next_distance;
// }

int main(int argc, char* argv[]) {
    createPosition();


    std::string filename = "./input";
    if (argc > 1) filename = argv[1];
    
    std::fstream f(filename);

    if(!f.is_open()) {
        std::cerr << filename << " cannot be open" << std::endl;
        return 1;
    } 

    std::string sequence; f >> sequence;
    char  current_pos = POSITION['r'];
    int distance = 0;

    // int next_distance = 0;

    std::unordered_map<int, int> freqTable;
    for (auto next: sequence) 
        freqTable[POSITION[next]] ++;


    for(int i =0; i < sequence.size(); i++) {
        auto [next_pos, next_distance] = pickFarthest(current_pos, freqTable);
        // auto next_distance = nextDistance(current_pos, next_pos);

        distance += next_distance;


        freqTable[next_pos]--;
        current_pos = next_pos;
        std::cout << SEQ[current_pos] ;

    }
    

    std::cout << std::endl << "Total Distance: "<< distance << std::endl;
}