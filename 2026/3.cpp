#include "utility.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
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
    uint32_t columnCount = 0;
    ReadFile("3.txt", [&](const std::string& line){
        const size_t length = line.size();
        if(columnCount==0) columnCount = length;//Fixed size column count works in this specific challenge because we have square-shaped maps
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
        if(row==rowCount || column==columnCount) break; // No need to check the last row nor column

        // Grid-aligned square part (part1)
        for(size_t j = i+1; j < treeCount; j++){
            const auto [otherColumn, otherRow] = trees[j];
            if(otherRow!=row) break; // Stop if we changed row

            const uint32_t dist = otherColumn-column;
            uint32_t targetRow = row+dist;
            if(trees.collides(column, targetRow) && trees.collides(otherColumn, targetRow)) squareCount++;
        }

        // Rotated squares (part2) (I could potentially merge part1 and part2 to avoid doing 2 for loop, but I priorise writing my thoughts and it'd be a mess if not split here)
        for(size_t j = i+1; j < treeCount; j++){
            const auto [otherColumn, otherRow] = trees[j];
            // I could have put all conditions in a single "if" but I wanted to put my thoughts for each.
            if(otherColumn==column || otherRow==row) continue; // Next if the other tree is aligned with the current tree (=has been handled in p1 already)
            if(otherColumn>column) continue; // Also next because I am targeting a specific tree from the square to be able to compute the 2 other positions:
            /* How I solved the maths
            
            First, I had the idea to target the next corner of the square in the clockwise order. The top-right one if the square is grid-aligned.
            Tho, I noticed the bottom-left one seems to often appear first, rather than the top-right one, in the tree list, like in this for loop.
            So I started to write down two rotated-square examples from two example maps:
            - current is the current tree, top-left one if grid-aligned. If rotated, you could say it's the top one.
            - other is the tree found in this loop, that will be tested. In those cases, it is indeed one tree from a rotated square.
                More than that, this is also the "left corner" if rotated (bottom-left if aligned). So I may call it "left" sometimes.
            - dist is the respective distance between current and other, for both column and row distances.
            - to be found are the two remaining tree's positions to found in the square.
                - right may appears first in the tree list, as the "left one" but will quickly be discarded bc the maths wont find any square.
                    "right" bc then, when looking at the maps, it is the one on the right of the squares (top-right corner if aligned)
                - and finaly, bottom is the.. bottom tree of the rotated square. Or the bottom-right one if aligned.

            Example 1 (4th of "one square" maps):
            current: 4;0
            other: 0;2
            dist: -4;+2
            to be found (position = needed delta from other): 
                - 6;4 = +6;+2  (right)
                - 2;6 = +2;+4  (bottom)

            Example 2 (3rd of "one square" maps):
            current: 2;0
            other: 0;2
            dist -2;+2
            to be found:
                - 4;2 = +4;+0  (right)
                - 2;4 = +2;+2  (bottom)

            First idea to solve the "right" tree:
                - column:   seems to be abs(columnDist)+rowDist  (columnDist will always be negative and rowDist positive)
                - row:      seems to be columnDist+rowDist times -1 (inverted)
        
            Example 3 (2nd of "six square" maps, bottom-right small square), to test my idea in a more complex example:
            current: 3;3
            other: 2;5
            dist: -1;2
            right: 5;4 ==> delta from other = +3;-1   ===> abs(-1)+2= +3 ; (-1+2)*(-1)=-1 ==> CORRECT!
            bottom: 4;6

            Now, the "bottom" tree: holy, it's so simple now that i have right's tree position! It's its pos + dist. No need to detail it I think lmao
            */
            if(otherColumn==columnCount || otherRow==rowCount) break; // Next bc there will be nothing to be found if the "left" tree is there

            const int32_t columnDist = otherColumn-column;
            const int32_t rowDist = otherRow-row;

            const uint32_t rightTreeColumn = otherColumn + std::abs(columnDist)+rowDist;
            const uint32_t rightTreeRow = otherRow + (columnDist+rowDist)*(-1);
            if(!trees.collides(rightTreeColumn, rightTreeRow)) continue; // No "right" tree :c
            const uint32_t bottomTreeColumn = rightTreeColumn+columnDist;
            const uint32_t bottomTreeRow = rightTreeRow+rowDist;
            if(trees.collides(bottomTreeColumn, bottomTreeRow)) squareCount++;
        }
    }
    std::cout << "Square count: " << squareCount << std::endl;
    return 0;
}