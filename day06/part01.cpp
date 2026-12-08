#include "common.h"
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <queue>

static void init_graph(int idx, std::vector<std::vector<int>>& graph) {
    if (idx >= graph.size()) {
        graph.resize(idx+1);
    }
}

static void bfs(std::queue<int>* q, std::vector<bool>* visited, int dist, std::vector<std::vector<int>>* dist_list, std::vector<std::vector<int>>& graph) {
    if (q -> empty()) return;
    if (dist_list -> size() <= dist) {
        dist_list -> resize(dist+1);
    };

    size_t expected_sz = q -> size();

    for (size_t i=0; i<expected_sz; i++) {
        int idx = q -> front();
        q -> pop();

        if (std::find(dist_list -> at(dist).begin(), dist_list -> at(dist).end(), idx) == dist_list -> at(dist).end()) {
            dist_list -> at(dist).push_back(idx);
        }

        for (int nxt : graph.at(idx)) {
            if (!visited -> at(nxt)) {
                visited -> at(nxt) = true;
                q -> push(nxt);
            }
        }
    };

    bfs(q, visited, dist+1, dist_list, graph);
};
int main() {
    std::ifstream infile = loadInput();
    std::vector<std::vector<int>> graph;
    graph.reserve(1024);

    std::string buf;
    while (getline(infile, buf)) {
        std::vector<std::string> sa;
        boost::split(sa, buf, boost::is_any_of(",-"));
        int idx = std::atoi(sa[0].c_str());
        init_graph(idx, graph);
        for (size_t i=1; i<sa.size(); i++) {
            int new_idx = std::atoi(sa[i].c_str());
            graph.at(idx).push_back(new_idx);
            init_graph(new_idx, graph);
            graph.at(new_idx).push_back(idx);
        };
    };

    /**
     * notes (maybe spoiler):
     * - The corners of the graph are the vectors that have length 2 (they only connect to two points)
     * - Most solutions on reddit talk about multi-source BFS
     **/

    std::array<int,4> corners{};
    size_t c = 0;
    for (size_t i=0; i<graph.size(); i++) {
        if (graph.at(i).size() == 2) {
            corners[c] = i;
            c++;
        }
    };

    std::array<std::pair<int, std::vector<std::vector<int>>>,4> dist_lists;
    size_t n1 = 0;

    for (int c1 : corners) {
        std::queue<int> q; q.push(c1);
        std::vector<bool> visited(graph.size()+1, false);
        visited.at(c1) = true;
        std::vector<std::vector<int>> dist_list;
        bfs(&q, &visited, 0, &dist_list, graph);
        dist_lists[n1] = {c1, dist_list};
        n1++;
    }

    /**
     * the center point should sit at the distance with the most points furthrest from the corner
     **/

    int search_idx=-1; size_t max_size=0;

    for (auto v : dist_lists.at(0).second) {
        if (v.size() > max_size) {
            search_idx +=1;
            max_size = v.size();
        }
    }

    std::vector<int> isect1, isect2, isect3;
    std::vector<int> *d0 = &dist_lists[0].second.at(search_idx);
    std::vector<int> *d1 = &dist_lists[1].second.at(search_idx);
    std::vector<int> *d2 = &dist_lists[2].second.at(search_idx);
    std::vector<int> *d3 = &dist_lists[3].second.at(search_idx);

    std::sort(d0 -> begin(), d0 -> end());
    std::sort(d1 -> begin(), d1 -> end());
    std::sort(d2 -> begin(), d2 -> end());
    std::sort(d3 -> begin(), d3 -> end());
    std::set_intersection(d0 -> begin(), d0->end(), d1 ->begin(), d1->end(), std::back_inserter(isect1));
    std::set_intersection(d2 -> begin(), d2->end(), d3 ->begin(), d3->end(), std::back_inserter(isect2));

    std::sort(isect1.begin(), isect1.end());
    std::sort(isect2.begin(), isect2.end());
    std::set_intersection(isect1.begin(), isect1.end(), isect2.begin(), isect2.end(), std::back_inserter(isect3));
    std::cout << isect3.at(0);
}