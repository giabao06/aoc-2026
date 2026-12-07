#include "common.h"
#include "regex"
#include <algorithm>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

class Point {
    public:
        std::string label;
        int x;
        int y;
        Point(int x1, int y1, std::string label1) {
            x = x1; y=y1; label=label1;
        };
};

Point calculate_middle(Point a, Point b, std::string new_label){
    return Point(
        (a.x+b.x)/2,
        (a.y+b.y)/2,
        new_label
    );
};

Point calculate_offset(Point src, int x_offset, int y_offset, std::string new_label){
    return Point(
        src.x+x_offset,
        src.y+y_offset,
        new_label
    );
};

int main(){
    std::ifstream infile = loadInput();
    std::vector<std::string> defs;
    std::vector<std::string> exact_defs;
    std::string buf;
    std::vector<Point> points;

    std::string TARGET_INST;

    // first process the points we know the exact x/y coordinates
    std::regex offset_match("[A-z]* is [+-][0-9]*,[+-][0-9]* from [A-z]*");
    std::regex exact_match("[A-z]* is at [0-9]*,[0-9]*");
    std::regex middle_match("[A-z]* is between [A-z]* and [A-z]*");


    while(getline(infile, buf)) {
        if (buf.find("SHOVEL") == std::string::npos) {
            if (std::regex_match(buf, exact_match)) {
                exact_defs.push_back(buf);
            } else defs.push_back(buf);
        } else TARGET_INST = buf;
    };

    for (auto it = exact_defs.begin(); it < exact_defs.end(); it++){
        std::vector<std::string> sa;
        boost::split(sa, *it, boost::is_any_of(", "));
        // ["new_point", "is", "at", "x", "y"]
        // std::cout << "dummy\n";
        points.push_back(Point(std::atoi(sa[3].c_str()), std::atoi(sa[4].c_str()), sa[0]));
    }


    while (!defs.empty()) {
        std::vector<std::string> stuck_points;
        bool points_added = false;
        for (auto it=defs.begin(); it < defs.end(); it++) {
            bool round_point_added = false;
            if (std::regex_match(*it, offset_match)) {
                std::vector<std::string> sa;
                boost::split(sa, *it, boost::is_any_of(", "));
                // ["new_pt", "is", "x_offset", "y_offset", "from", "prev_point"]
                auto src_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[5];});
                if (src_it != points.end()) {
                    points.push_back(calculate_offset(*src_it, std::atoi(sa[2].c_str()), std::atoi(sa[3].c_str()), sa[0]));
                    round_point_added = true;
                }
            } else if (std::regex_match(*it, middle_match)) {
                std::vector<std::string> sa;
                boost::split(sa, *it, boost::is_any_of(" "));
                // ["new_pt", "is", "between", "point_A", "and", "point_B"]
                auto a_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[3];});
                auto b_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[5];});
                if (a_it != points.end() && b_it != points.end()) {
                    points.push_back(calculate_middle(*a_it, *b_it, sa[0]));
                    round_point_added = true;
                }
            }
            if (round_point_added) {
                points_added = true;
                defs.erase(it);
                auto stuck_it = std::find(stuck_points.begin(), stuck_points.end(), *it);
                if (stuck_it != stuck_points.end()) {
                    stuck_points.erase(stuck_it);
                }
            } else {
                auto stuck_it = std::find(stuck_points.begin(), stuck_points.end(), *it);
                if (stuck_it == stuck_points.end()) {
                    stuck_points.push_back(*it);
                }
            }
        };

        // check for stuck points: no new points added, stuck points equal to remaining defs
        if (!points_added && stuck_points == defs) break;
    }

    Point p = Point(0,0,"");
    if (std::regex_match(TARGET_INST, offset_match)) {
        std::vector<std::string> sa;
        boost::split(sa, TARGET_INST, boost::is_any_of(", "));
        auto src_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[5];});
        p = calculate_offset(*src_it, std::atoi(sa[2].c_str()), std::atoi(sa[3].c_str()), sa[0]);
    } else if (std::regex_match(TARGET_INST, middle_match)){
        std::vector<std::string> sa;
        boost::split(sa, TARGET_INST, boost::is_any_of(" "));
        // ["new_pt", "is", "between", "point_A", "and", "point_B"]
        auto a_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[3];});
        auto b_it = std::find_if(points.begin(), points.end(), [&sa](Point p){ return p.label == sa[5];});
        if (a_it != points.end() && b_it != points.end()) {
            p = calculate_middle(*a_it, *b_it, sa[0]);
        }
    };
    std::printf("%d,%d\n", p.x, p.y);
}
