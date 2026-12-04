#include "common.h"
#include <algorithm>
#include <array>
#include<deque>

std::array<std::pair<uint, uint>,2> get_points(uint x1, uint y1, uint x2){
    uint d = x2 - x1;
    std::array<std::pair<uint,uint>,2> a;
    a[0] = {x1, y1+d}; a[1] = {x2, y1+d};
    return a;
}
int main(){
    std::deque<std::pair<uint, uint>> v;
    std::ifstream infile = loadInput();
    std::string buf;
    uint y=-1;
    while (std::getline(infile, buf)) {
        y++;
        for (size_t i=0; i<buf.size(); i++){
            if (buf[i] == '#') {
                v.push_back({i, y});
            }
        };
    }

    uint square_count = 0;

    while (!v.empty()) {
        std::pair<uint, uint> curr_point = v.front();
        v.pop_front();
        // filter out all the element with the same Y-coordinate
        std::vector<std::pair<uint, uint>> vx;
        std::copy_if(v.begin(), v.end(), std::back_inserter(vx), [&curr_point](std::pair<uint, uint> a){ return a.second == curr_point.second; });
        // from current point to all points in the same y-coordinate:
        for (auto it = vx.begin(); it < vx.end(); it++) {
            /**
             * figure out which points are needed to construct a square with the points curr_point and
             * another point whithin the same Y-coordinate
             */
            std::array<std::pair<uint,uint>,2> new_pts = get_points(curr_point.first, curr_point.second, it -> first);
            bool is_square = true;
            /**
             * Search if that point exists in the total vector;
             * if **only one point** not exist then no square.
             */
            for (auto it1 = new_pts.begin(); it1 < new_pts.end(); it1++) {
                // std::printf("finding point %d,%d\n", it1 -> first, it1 -> second);
                if (std::find(v.begin(), v.end(), *it1) == v.end()) {
                    is_square = false;
                    break;
                };
            }
            if (is_square) square_count++;
        }
    }



    std::cout << square_count << std::endl;
}
