#include "utility.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>
#include <sys/types.h>
#include <vector>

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

struct Tree {
    const uint32_t column, row;
};
// Yes, I can do auto hashFunc = my lambda. But I like to train writing function pointers.
static constexpr uint64_t (*hashFunc)(uint32_t, uint32_t) = [](uint32_t column, uint32_t row) -> uint64_t { return row | (column << 16); };
// I could make it a generic container, with templates, but it'd be overkilled for this problem.
struct TreeHashSet {
    std::vector<Tree> trees;
    std::string hashes = ";";// Stores trees' position as a "hash", separated by a semi-colon. It allows to easily find if a tree exists at a specific position.

    bool collides(const std::string& hash){
        return hashes.find(";"+hash+";")!=std::string::npos;
    }
    bool collides(uint64_t hash){
        return collides(std::to_string(hash));
    }
    bool collides(uint32_t column, uint32_t row){
        return collides(hashFunc(column, row));
    }
    // Adds a tree. Prevents duplicates with a hash check.
    void add(uint32_t column, uint32_t row){
        const uint64_t hash = hashFunc(column, row);
        assert("Hashes colliding." && !collides(hash));// I prefer the comma operator bc it's funny but it shows an "unused value" warning :c
        trees.push_back({column, row});
        hashes += std::to_string(hash)+";";
    }
    inline size_t count() const { return trees.size(); }

    Tree operator[](size_t i){
        return trees[i];
    }
};
/*
I could have also used std::unordered_set<Tree> with this custom hash function:
template<>
struct std::hash<Tree> {
    std::size_t operator()(const Tree& tree) const noexcept {
        return tree.row | (tree.column << 16);
    }
};
But it would have included too much useless code. What I really need is only add and contains.
Also, I could have just added the custom hash function and use it with std::hash<Tree>(...) instead of my hashFunc, but it's fun to do things on my own too.
*/

int main(){
    TreeHashSet trees;
    uint32_t currentRow = 0;
    ReadFile("3.txt", [&](const std::string& line){
        const size_t length = line.size();
        for(uint32_t i = 0; i < length; i++){
            if(line[i] != '#') continue;
            trees.add(i, currentRow);
        }
        currentRow++;
    });
    // std::cout << "Hashes: " << trees.hashes << std::endl;
    const uint32_t rowCount = currentRow-1;
    const size_t treeCount = trees.count();
    uint32_t squareCount = 0;
    for(size_t i = 0; i < treeCount; i++){
        const auto [column, row] = trees[i];
        if(row==rowCount) break; // No need to check the last line

        // Grid-aligned square part (day1)
        for(size_t j = i+1; j < treeCount; j++){
            const auto [otherColumn, otherRow] = trees[j];
            if(otherRow!=row) break; // Stop if we changed row

            const uint32_t dist = otherColumn-column;
            uint32_t targetRow = row+dist;
            if(trees.collides(column, targetRow) && trees.collides(otherColumn, targetRow)) squareCount++;
        }

        // Part 2 maths go here.
    }
    std::cout << "Square count: " << squareCount << std::endl;
    return 0;
}