#include <algorithm>

#include "utility.h"

int main() {

    std::unordered_map<unsigned int, unsigned int> idCount;
    bool success = ReadFile("1.txt", [&](const std::string& line){
        int id = atoi(line.c_str()); // can be "stoi" for the C++ way with std::string
        if(auto result = idCount.find(id); result != idCount.end()) idCount[id]++;
        else idCount[id] = 1;
    });
    if(!success) {
        std::cout << "Could not read file";
        return -1;
    }

    /* Old (ass) code for part1
    unsigned int mostCommonIds[3] = {0, 0, 0};
    unsigned int mostCommonIdCount[3] = {0, 0, 0};

    for(const auto& [id, count] : idCount){
        int replaceIndex = -1;

        // Check against current most common ids
        for(unsigned int index = 0; index < 3; index++) {
            // It is more common
            if(mostCommonIdCount[index] < count){
                // But there is already another one less common : try to find the least common ID
                if(replaceIndex!=-1){
                    // And it is more common than the current index we're testing : replace to current index
                    if(mostCommonIdCount[index] < mostCommonIdCount[replaceIndex]) {
                        replaceIndex = index;
                    }
                }
                else replaceIndex = index;
            }
        }
        // If a less common ID has been found, replace it 
        if(replaceIndex!=-1){
            mostCommonIds[replaceIndex] = id;
            mostCommonIdCount[replaceIndex] = count;
        }
    }

    // Get the result
    for(unsigned int index = 0; index < 3; index++) {
        std::cout << mostCommonIds[index] << ": " << mostCommonIdCount[index] << std::endl;
    }
    std::cout << mostCommonIds[0] * mostCommonIds[1] * mostCommonIds[2] << std::endl;
    */

    using Entry = std::pair<unsigned int, unsigned int>;
    std::vector<Entry> IDs(idCount.begin(), idCount.end());

    sort(IDs.begin(), IDs.end(), [](Entry a, Entry b) {
        return a.second > b.second;
    });

    int mostCommonResult = 1;
    for(int i = 0; i < 3; i++){
        std::cout << IDs[i].first << ": " << IDs[i].second << std::endl;
        mostCommonResult *= IDs[i].first;
    }
    std::cout << mostCommonResult << std::endl;

    size_t start = IDs.size()-3;
    int leastCommonResult = 1;
    for(int i = 0; i < 3; i++){
        std::cout << IDs[start+i].first << ": " << IDs[start+i].second << std::endl;
        leastCommonResult *= IDs[start+i].first;
    }
    std::cout << leastCommonResult << std::endl;

    return 0;
}