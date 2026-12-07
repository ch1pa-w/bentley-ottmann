#include "NaiveParall.hpp"
#include "BentleyOttman.hpp"
#include "DataStructures.hpp"
#include <random>
#include <chrono>

std::vector<Segment> segments_generator(int count, double min_val, double max_val){
    std::vector<Segment> segs;
    std::mt19937 gen(584654);
    std::uniform_real_distribution<double> dist(min_val, max_val);

    for (int i = 0; i < count; i++) {
        Point p1(dist(gen), dist(gen));
        Point p2(dist(gen), dist(gen));
        segs.push_back(Segment(i, p1, p2));
    }
    return segs;
}

int main() {
    std::vector<Segment> segments = segments_generator(5000, -50., 50.);
    // std::cout << "Input:" << std::endl;
    // for (Segment seg : segments) {
    //     std::cout << seg.id << " | P_l : x = " << seg.left.x << " y = " << seg.left.y <<" | P_r : x = " << seg.right.x << " y = " << seg.right.y << std::endl;
    // }
    // std::cout << std::endl;
    NaiveParallel NPA(segments);
    NaiveParallel NA(segments);
    BentleyOttman BOA(segments);

    std::chrono::high_resolution_clock::time_point start_BOA = std::chrono::high_resolution_clock::now();
    BOA.solve();
    std::chrono::high_resolution_clock::time_point end_BOA = std::chrono::high_resolution_clock::now();

    std::chrono::high_resolution_clock::time_point start_NPA = std::chrono::high_resolution_clock::now();
    NPA.solve(8);
    std::chrono::high_resolution_clock::time_point end_NPA = std::chrono::high_resolution_clock::now();

    std::chrono::high_resolution_clock::time_point start_NA = std::chrono::high_resolution_clock::now();
    NA.solve(1);
    std::chrono::high_resolution_clock::time_point end_NA = std::chrono::high_resolution_clock::now();
    std::cout << std::endl;
    double BOA_time = std::chrono::duration<double, std::milli>(end_BOA - start_BOA).count();
    std::cout << "Bentley-Ottman time: " << BOA_time << std::endl; 
    double NPA_time = std::chrono::duration<double, std::milli>(end_NPA - start_NPA).count();
    std::cout << "Naive Parallel time ("<<NPA.getNT()<<" threads): " << NPA_time << std::endl; 
    double NA_time = std::chrono::duration<double, std::milli>(end_NA - start_NA).count();
    std::cout << "Naive time: " << NA_time << std::endl; 

    // BOA.printInters();

    // NPA.printInters();

    // NA.printInters();

    std::vector<Point> res_BOA = BOA.getInters();
    std::vector<Point> res_NPA = NPA.getInters();
    std::vector<Point> res_NA = NA.getInters();
    
    if (res_BOA.size() != res_NA.size()) {
        std::cout << "BOA result size != NA result size" << std::endl;
    }
    else{
        std::cout << res_NA.size() << std::endl;
        bool error = false;
        int i = 0;
        while (!error && i < res_NA.size()) {
            if((std::abs(res_BOA[i].x - res_NA[i].x) > 1e-9) && (std::abs(res_BOA[i].y - res_NA[i].y) > 1e-9)) error = true;
            else i++;
        }

        std::cout << "SUCCESS = " << !error << std::endl;
    }
    return 0;
}