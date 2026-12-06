#include "utility.h"
#include <cassert>
#include <cstdint>
#include <string>
#include <sys/types.h>
#include <vector>

int main(){
    /*
    Part1: Find the number of SQUARES created by trees #

        1° Identify all trees and their position
        2° Go through trees line by line. 
            - For each tree (from there on: currentTree) on a line, check its distance to another tree (foundTree) on its row (currentRow).
            - Then, find if there is a tree on (currentTree column; currentRow+distance) and on (foundTree column; currentRow+distance)
            - If both are a success, found a square.
            - Last line is not needed to be iterated obviously

        Major problem:
        - how to store the trees in an optimal way to use them effectively (step2-2), with optimisation in mind (for instance: I try as much to avoid maps)

    Part2: add rotated squares. My part1 implementation is 100% compatible, no rewrite needed unlike d1/d2. Yay.
            Problem: how the fuck can I find rotated squares' positions.
    */

    // Stores trees' position as a "hash", separated by a semi-colon. It allows to easily find if a tree exists at a specific position.
    struct TreeHashList {
        std::string hashes = ";"; 

        bool collides(const std::string& hash){
            return hashes.find(";"+hash+";")!=std::string::npos;
        }
        bool collides(uint64_t hash){
            return collides(std::to_string(hash));
        }
        void add(uint64_t hash){
            hashes += std::to_string(hash)+";";
        }
    };
    struct Tree {
        uint32_t column, row;
    };
    std::vector<Tree> trees;
    TreeHashList treePositions;
    // Yes, I can do auto hashFunc = my lambda. But I like to train writing function pointers.
    constexpr uint64_t (*hashFunc)(uint32_t, uint32_t) = [](uint32_t column, uint32_t row) -> uint64_t { return row | (column << 16); };
    uint32_t currentRow = 0;
    ReadFile("3.txt", [&](const std::string& line){
        const size_t length = line.size();
        for(uint32_t i = 0; i < length; i++){
            if(line[i] != '#') continue;
            trees.push_back({i, currentRow});
            const uint64_t hash = hashFunc(i, currentRow);
            assert("Hashes colliding" && !treePositions.collides(hash));// I prefer the comma operator bc it's funny but it shows an "unused value" warning :c
            treePositions.add(hash);
        }
        currentRow++;
    });
    // std::cout << "Hashes: " << treePositions.hashes << std::endl;
    const uint32_t rowCount = currentRow-1;
    const size_t treeCount = trees.size();
    uint32_t squareCount = 0;
    for(size_t i = 0; i < treeCount; i++){
        const auto [column, row] = trees[i];
        if(row==rowCount) break; // No need to check the last line

        for(size_t j = i+1; j < treeCount; j++){
            const auto [otherColumn, otherRow] = trees[j];
            if(otherRow!=row) break; // Stop if we changed row

            const uint32_t dist = otherColumn-column;
            uint32_t targetRow = row+dist;
            if(treePositions.collides(hashFunc(column, targetRow)) && treePositions.collides(hashFunc(otherColumn, targetRow))) squareCount++;

            // Insert part2 math here.
        }
    }
    std::cout << "Square count: " << squareCount << std::endl;
    return 0;
}