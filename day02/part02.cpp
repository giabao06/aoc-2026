#include "common.h"
#include <algorithm>
/**
  * distance of points relative to R.
  * the r entry is the distance of the *next* r point relative to it
  */

const std::vector<std::pair<char,int>> INSTRUCTIONS = {{'r',6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v' ,5} };

int main(){
    std::ifstream infile = loadInput();
    std::string inst = ""; std::getline(infile,inst);
    char curr_point = 'r';
    int dist = 0;
    std::string sorted_inst = "";
    std::string::difference_type r_count = std::count(inst.begin(), inst.end(), 'r');
    sorted_inst.append(static_cast<size_t>(r_count), 'r');

    for (auto it = INSTRUCTIONS.end(); it > INSTRUCTIONS.begin(); it--) {
        std::string::difference_type char_count = std::count(inst.begin(), inst.end(), it -> first);
        sorted_inst.append(static_cast<size_t>(char_count), it -> first);
    }
    std::printf("Sorted instructions: %s\n", sorted_inst.c_str());
    for (char c:sorted_inst) {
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
