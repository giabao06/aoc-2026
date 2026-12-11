#include "common.h"
#include <regex>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

void eval_acc(long *acc, std::string cmd) {
    std::regex add_match("^acc = acc \+ [-0-9]*");
    std::regex subtract_match("^acc = acc - [-0-9]*");
    std::regex cond_match(" if acc [><]{1} [-0-9]*");

    std::vector<std::string> tokens;
    boost::split(tokens, cmd, boost::is_any_of(" "));
    // [acc, =, <acc/int>, <+/->, <acc/int>, if, acc, <>, int]

    bool satisfy = true;

    // evaluate the condition first
    if (tokens.size() > 5) {
        satisfy = false;
        if (tokens[7] == ">" && *acc > std::strtol(tokens[8].c_str(), NULL, 0)) {
            satisfy = true;
        } else if (tokens[7] == "<" && *acc < std::strtol(tokens[8].c_str(), NULL, 0)) {
            satisfy = true;
        }
    };

    if (satisfy) {
        if (tokens[2] == "acc") {
            if (tokens[3] == "-") {
                *acc = *acc - std::strtol(tokens[4].c_str(), NULL, 0);
            } else {
                *acc = *acc + std::strtol(tokens[4].c_str(), NULL, 0);
            }
        } else {
            if (tokens[3] == "-") {
                *acc = std::strtol(tokens[2].c_str(), NULL, 0) - *acc;
            } else {
                *acc = *acc + std::strtol(tokens[2].c_str(), NULL, 0);
            }
        }
    }
}

int main() {
    std::ifstream infile = loadInput();
    long acc = 2026;
    std::string buf;
    while (getline(infile, buf)) {
        eval_acc(&acc, buf);
    }
    std::cout << acc << std::endl;
}