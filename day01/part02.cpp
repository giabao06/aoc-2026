#include "common.h"

typedef unsigned long long ull;

int main(){
    std::ifstream infile = loadInput();
    std::vector<std::pair<ull, int>> cnt;
    std::string s = "";
    while(getline(infile,s)){
        ull n = std::stoi(s);
        auto it = std::find_if(cnt.begin(), cnt.end(), [&n](std::pair<int, int> i) { return i.first == n; });
        if (it == cnt.end()) {
            std::pair<ull,int> p = {n, 1};
            cnt.push_back(p);
        } else {
            it -> second++;
        };
    };
    std::sort(cnt.begin(), cnt.end(), [](std::pair<ull, int> a, std::pair<ull, int> b) {
        /**
         * > thank the C++ custom comparator function that I was able to finish so quickly
         * > I just had to change *one* character to get the answer for part 2
         * > the reader of this code probably knows what, given this comment block.
         */
        return a.second < b.second;
    });

    ull t = 1;
    for (size_t i=0; i<3; i++){
        t *= cnt[i].first;
    }
    std::cout << t << std::endl;
}
