#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>


std::unordered_map<char, int> POSITION;
int N ;

void createPosition(std::string seq =  "roygbv") {
    int i = 0;
    for (auto c: seq) {
        POSITION[c] = i++;
    }

    N = seq.size();
}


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
    char  current_pos = 'r';
    int distance = 0;

    int next_distance = 0;

    for (auto next: sequence) {
        next_distance = (POSITION[next] - POSITION[current_pos]) % N;
        if(next_distance < 1) next_distance += N;

        distance += next_distance;

        std::cout << "Current Position: " << current_pos << " Next Position: " << next << " Distance: " << next_distance << std::endl;
        current_pos = next;
    }

    std::cout << "Total Distance: "<< distance << std::endl;
}