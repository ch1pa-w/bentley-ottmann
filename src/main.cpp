#include "NaiveParall.hpp"
#include "BentleyOttman.hpp"
#include "DataStructures.hpp"
#include <random>
#include <chrono>
#include <string>

std::vector<Segment> segments_generator(int count, double min_val, double max_val, double max_len){
    std::vector<Segment> segs;
    std::mt19937 gen(584654);
    std::uniform_real_distribution<double> pos(min_val, max_val);
    std::uniform_real_distribution<double> offset(-max_len, max_len);

    for (int i = 0; i < count; i++) {
        Point p1(pos(gen), pos(gen));
        Point p2(p1.x + offset(gen), p1.y + offset(gen));
        segs.push_back(Segment(i, p1, p2));
    }
    return segs;
}

template <typename F>
double measureMs(F&& func){
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    func();
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

bool sameResults(const std::vector<Point>& a, const std::vector<Point>& b){
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); i++) {
        if (std::abs(a[i].x - b[i].x) > 1e-6 || std::abs(a[i].y - b[i].y) > 1e-6) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    int count = 5000;
    int threads = std::max(1u, std::thread::hardware_concurrency());
    double max_len = 100.;

    try {
        if (argc > 1) count = std::stoi(argv[1]);
        if (argc > 2) threads = std::stoi(argv[2]);
        if (argc > 3) max_len = std::stod(argv[3]);
    } catch (...) {
        count = -1;
    }
    if (argc > 4 || count < 0 || threads < 1 || max_len <= 0) {
        std::cerr << "Usage: " << argv[0] << " [segments] [threads] [max_length]" << std::endl;
        return 1;
    }

    std::vector<Segment> segments = segments_generator(count, -50., 50., max_len);

    BentleyOttman BOA(segments);
    NaiveParallel NA(segments);
    NaiveParallel NPA(segments);

    double BOA_time = measureMs([&]{ BOA.solve(); });
    double NA_time = measureMs([&]{ NA.solve(1); });
    double NPA_time = measureMs([&]{ NPA.solve(threads); });

    std::vector<Point> res_BOA = BOA.getInters();
    std::vector<Point> res_NA = NA.getInters();
    std::vector<Point> res_NPA = NPA.getInters();

    std::cout << "Segments: " << count << ", max length: " << max_len << std::endl;
    std::cout << "Intersections: " << res_NA.size() << std::endl;
    std::cout << "Bentley-Ottmann time: " << BOA_time << " ms" << std::endl;
    std::cout << "Naive time (1 thread): " << NA_time << " ms" << std::endl;
    std::cout << "Naive time (" << NPA.getNT() << " threads): " << NPA_time << " ms" << std::endl;

    bool ok_BOA = sameResults(res_BOA, res_NA);
    bool ok_NPA = sameResults(res_NPA, res_NA);
    std::cout << "Bentley-Ottmann matches naive: " << (ok_BOA ? "yes" : "NO") << std::endl;
    std::cout << "Parallel naive matches naive: " << (ok_NPA ? "yes" : "NO") << std::endl;

    return (ok_BOA && ok_NPA) ? 0 : 1;
}
