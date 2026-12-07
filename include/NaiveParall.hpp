#pragma once
#include <thread>
#include <mutex>
#include <vector>
#include <algorithm>
#include "DataStructures.hpp"
#include <iostream>

class NaiveParallel {
    bool check_intersection(const Segment& s1, const Segment& s2, Point& out_p);
    std::vector<Point> intersections;
    std::mutex mtx;
    const std::vector<Segment>& segs;
    void worker_task(int start_idx, int end_idx);
    int n_threads;
public:
    NaiveParallel(const std::vector<Segment>& segments);
    void solve(int num_threads);
    void printInters();
    int getNT();
    std::vector<Point> getInters();
};