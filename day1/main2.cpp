// Part 2 is just minHeap instead of maxHeap

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

std::vector<int> read(std::string path = "./input") {
    std::vector<int> order_ids;

    std::ifstream f (path);
    if (!f.is_open()) {
        std::cerr << "Could not open" << std::endl;
        return order_ids;
    }

    int n;
    while (f >> n) {
        order_ids.push_back(n);
    }

    return order_ids;
}


struct Object {
    int id;
    int freq;
};

struct ObjectComparison {
    // When to put a below b: When a.freq > b.freq, minHeap
    bool operator()(const Object& a, const Object &b) {
        return  a.freq >  b.freq;  // I'm just changing this sign
    }
};

using OrderFreqPair =std::pair<int, int>;

int main() {
    auto v = read();

    std::unordered_map<int, int> freqTable;

    std::priority_queue<Object, std::vector<Object>, ObjectComparison> maxHeap;

    for (auto id: v) {
        freqTable[id]++;
        // maxHeap.push(Object{id, freqTable[id]});
    }

    long long mul = 1;

    

    std::vector<OrderFreqPair>  freqV (freqTable.begin(), freqTable.end());

    std::sort(freqV.begin(), freqV.end(), [](const OrderFreqPair&a, const OrderFreqPair&b) {
        return a.second < b.second;
    });


        int s = freqV.size();
    for (int i =0; i < 3; i++) {
        std::cout << "Order ID: " << freqV[i].first << " Size: " << freqV[i].second << std::endl;
        mul*= static_cast<long long> (freqV[i].first);
    }
    // std::unordered_set<int> orderIds;

    // while(orderIds.size() < 3) {
    //     auto top = maxHeap.top();
    //     maxHeap.pop();
    //     std::cout << "Order ID: " << top.id << " Size: " << top.freq << std::endl;

    //     auto siz = orderIds.size();
    //     orderIds.insert(top.id);
    //     if (orderIds.size() != siz) mul *=  static_cast<long long> (top.id);
    // }



    std::cout << mul << std::endl;
}


