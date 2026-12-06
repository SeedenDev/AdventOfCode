
#include "utility.h"

static char pattern[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

std::string RearrangeProgram(const std::string& initialProgram){
    // Define a list of the furthest waypoints from r. Offset it to use from other waypoints.
    static char furthestWps[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    std::string rearrangedProgram = initialProgram;
    unsigned int previousIndex = 0; // Inside the default pattern

    // We'll find the theorically furthest waypoint from the previous one (currentIndex, r at the beginning)
    // then find if the remaining part of the string has an occurence of it.
    // - if it does, switch its position with the current position (i)
    // - if it does not, find the second theorically furthest waypoint
    for(int i = 0; i < rearrangedProgram.size(); i++){
        unsigned int waypointOffset = 6-previousIndex;
        // Loop through the furthest waypoints from the offset

        for(int j = 0; j<6; j++){
            int furthestWpIndex = (waypointOffset+j)%6;
            char furthestWp = furthestWps[furthestWpIndex];

            // There IS an occurence of the furthest wp, switch it with the current index
            if(int pos = rearrangedProgram.find(furthestWp, i); pos!=std::string::npos){
                char current = rearrangedProgram[i];
                rearrangedProgram[i] = rearrangedProgram[pos];
                rearrangedProgram[pos] = current;
                // Finally, update the previous waypoint index (following the default pattern, != furthestWpIndex)
                //TODO: change pattern to a string to gain access to find()? (I may do it later, but I cant be bothered rn. + idk if it would be faster, I'd need to benchmark both solutions)
                for(int k = 0; k<6; k++) if(pattern[k]==furthestWp) previousIndex = k;
                break;
            }
        }
    }
    return rearrangedProgram;
}

unsigned int GetProgramDistance(const std::string& program){
    unsigned int distance = 0;
    unsigned int currentIndex = 0;
    for(char wp : program){
        if(pattern[currentIndex]==wp) {
            distance += 6;
            continue;
        }
        do {
            distance++;
            currentIndex++;
            if(currentIndex==6) currentIndex = 0; // Benchmarked to be the fastest among my other options. Spoiler my "educated" guess with a modulo is not good....
        } while(pattern[currentIndex]!=wp);
    }
    return distance;
}

int main(){

    std::string program = GetFileContent("2.txt");

    /* Initial p1 code
    char pattern[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    unsigned int distance = 0;
    char currentWaypoint = 'r';
    unsigned int currentIndex = 0;
    for(char wp : program){
        if(currentWaypoint==wp){
            distance += 6;
            continue;
        }
        do {
            distance++;
            currentIndex++;
        } while(pattern[currentIndex%6]!=wp);
        currentWaypoint = wp;
    }*/

    unsigned int distance = GetProgramDistance(program);
    std::cout << "Initial program distance: " << distance << std::endl;
    std::string rearrangedProgram = RearrangeProgram(program);
    std::cout << "Rearranged program: " << rearrangedProgram << std::endl;
    std::cout << "Rearranged program distance: " << GetProgramDistance(rearrangedProgram) << std::endl;
}