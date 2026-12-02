#include "common.h"

// distance of points relative to R
// the r entry is the distance of the *next* r point relative to it
const std::vector<std::pair<char,int>> INSTRUCTIONS = {{'r',6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v' ,5} };

int main(){
    std::ifstream infile = loadSampleInput();
    std::string inst = ""; std::getline(infile,inst);
    char curr_point = 'r';
    int dist = 0;

    for (char c:inst) {
        auto it_curr = std::find_if(INSTRUCTIONS.begin(), INSTRUCTIONS.end(), [&curr_point](std::pair<char, int> i) { return i.first == curr_point; });
        auto it_next = std::find_if(INSTRUCTIONS.begin(), INSTRUCTIONS.end(), [&c](std::pair<char, int> i) { return i.first == c; });
        if (curr_point != 'r' && (it_next <= it_curr && dist != 0)) {
            // the next point is >= current point, jump the current point to r then add 6 - <relative distance of current point>
            dist += 6-it_curr -> second;
            curr_point = 'r';
            if (it_next -> first != curr_point) {
                dist += it_next -> second;
                curr_point = c;
            }
        } else {
            if (curr_point == 'r'){
                dist += it_next -> second;
            } else {
                dist += it_next -> second - it_curr -> second;
            }
            curr_point = c;
        }

    }
    std::cout << dist << std::endl;
}
