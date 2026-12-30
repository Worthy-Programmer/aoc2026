#define EXCLUDE_MAIN ;
#include "main1.cpp"


using namespace AOC;


struct PointVector {
    RowIndex r;
    ColIndex c;

    PointVector operator-(const PointVector&a) const {
        return PointVector({
            r -a.r, c-a.c
        });
    }

        PointVector operator+(const PointVector&a) const {
        return PointVector({
            r + a.r, c + a.c
        });
    }


    PointVector rotate90() const {
        return PointVector({c, -r});
    }

    bool isValid() {
        return (0 <= c && c < COLSIZE && 0 <= r && r < ROWSIZE); 
    }


    bool isTree() {
        return pointSet.find(hashPoint(r, c)) != pointSet.end();
    }

    static PointVector fromHash(int h) {
        return PointVector({
            RowIndex(h / COLSIZE) , ColIndex(h % COLSIZE)
        });
    }

    bool operator>(const PointVector&a) const {
        return std::pair<int,int>({a.c, a.r}) < std::pair<int,int>({c, r});
    }

}; 


bool findOppositeSide(PointVector pv1, PointVector pv2) {
    PointVector temp;
    if(pv1 > pv2) std::swap(pv1, pv2) ;// Swap


    auto dv = pv2- pv1; // direction vector
    auto dvRotated = dv.rotate90();



    auto pv3 = pv1 + dvRotated;
    auto pv4 = pv3 + dv;


    return (pv3.isValid() && pv4.isValid() && pv3.isTree() && pv4.isTree());
}



long long countAllSquares() {
    long long squares = 0;
    std::vector<int> trees (pointSet.begin(), pointSet.end());

    for (int i = 0; i + 1 < trees.size(); i++) {
        auto pv1 = PointVector::fromHash(trees[i]);

        for (int j = i + 1; j <trees.size(); j ++) {
            auto pv2 = PointVector::fromHash(trees[j]);

            if(findOppositeSide(pv1, pv2)) {
                std::cout << "Found for: " << pv1.r <<","  << pv1.c << " & " << pv2.r << "," << pv2.c << std::endl;
                squares++;
            } 
        }
    }

    return squares;
}



int main(int argc, char* argv[]) {
    AOC::makeGridsFromFile(argc > 1 ? argv[1]: "./test");

    std::cout << "Total Squares: " << countAllSquares() <<std::endl;
}
