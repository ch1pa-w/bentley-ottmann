#pragma once

#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include "DataStructures.hpp"
#include "Template_AVL_Tree.hpp"

class BentleyOttman {
    std::priority_queue<event, std::vector<event>, std::greater<event>> event_queue;
    AVLTree<Segment, int> active_segs;
    const std::vector<Segment>& segs;
    std::set<std::pair<int, int>> checked_pairs;

    void check_intersection(const Segment& s1, const Segment& s2, double currX);
public:
    std::vector<Point> intersections;

    BentleyOttman(const std::vector<Segment>& segments);

    void solve();

    void printInters();

    std::vector<Point> getInters();
};