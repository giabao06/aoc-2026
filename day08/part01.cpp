#include "common.h"

std::string extend_pw(std::size_t target_length, std::string seed) {
    size_t sub_length = 0;
    size_t curr_pos = 0;
    std::string result = seed;
    while (result.size() < target_length) {
        sub_length ++;
        std::string sub = result.substr(curr_pos, sub_length);
        reverse(sub.begin(), sub.end());
        result.append(sub);
        curr_pos ++;
    }
    return result;
}

int main() {
    std::ifstream infile = loadInput();
    std::string buf;

    // line 1: seed, line 2: start, line 3: len
    getline(infile, buf);
    std::string seed = buf;
    getline(infile,buf);
    std::size_t start = std::atoi(buf.c_str());
    getline(infile,buf);
    std::size_t len = std::atoi(buf.c_str());

    std::string res_pw = extend_pw(start+len, seed);
    std::cout << res_pw.substr(start-1, len);
}