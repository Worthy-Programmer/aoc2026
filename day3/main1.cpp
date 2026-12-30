#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_set>

using RowIndex = int;
using ColIndex = int;

namespace AOC {

using RowToColGrid = std::vector<std::vector<ColIndex>>;
using ColToRowGrid = std::vector<std::vector<RowIndex>>;

RowToColGrid rowToColGrid;
// ColToRowGrid colToRowGrid;


std::unordered_set<int> pointSet;

int COLSIZE = 0;
int ROWSIZE = 0;

int  hashPoint(RowIndex r, ColIndex c) {
   return r * COLSIZE + c;
}

void makeGridsFromFile(std::string filename) {
    std::ifstream fh(filename);
    if(!fh.is_open()) std::cerr << filename << " i snot opening";

    std::string line;
    char c;

    while (fh >> line) {
        if(ROWSIZE == 0) {
            COLSIZE = line.size();
            // colToRowGrid = ColToRowGrid(COLSIZE, std::vector<RowIndex>()); // Init colToRowGrid
        }

        std::vector<ColIndex> cols;
        for (ColIndex col_index = 0; col_index < line.size(); col_index++) {
            c = line[col_index];
            if (c == '#') {
                cols.push_back(col_index);

                // colToRowGrid[col_index].push_back(ROWSIZE);

                pointSet.insert(hashPoint(ROWSIZE, col_index));
            }
        }
        rowToColGrid.push_back(cols);

        ROWSIZE++;
    }

    std::cout << "Successfully read columns and rows of size: " << COLSIZE << ", " << ROWSIZE << std::endl;
    fh.close();
}



bool isOppositeSidePresent(RowIndex currentRow, ColIndex firstCol, ColIndex secondCol) {
    int length = abs(secondCol - firstCol);
    RowIndex oppositeRow = currentRow + length;

    auto v1 = hashPoint(oppositeRow, firstCol);
    auto v2 = hashPoint(oppositeRow, secondCol);

    return (pointSet.find(v1) != pointSet.end() && pointSet.find(v2) != pointSet.end());
}


long long countSquares() {
    long long squares = 0;
    for (RowIndex r  = 0; r < ROWSIZE; r++) {
        for(int c1 =0; c1 + 1 < rowToColGrid[r].size();  c1++) {
            for (int c2 = c1 + 1; c2 < rowToColGrid[r].size(); c2++)
            if(isOppositeSidePresent(r, rowToColGrid[r][c1], rowToColGrid[r][c2])) squares++;
        }
    } 

    return squares;
}


}

#ifndef EXCLUDE_MAIN

int main(int argc, char* argv[])  {
    AOC::makeGridsFromFile(argc > 1 ? argv[1]: "./test");

    std::cout << "Total Squares: " << AOC::countSquares() <<std::endl;
}

#endif