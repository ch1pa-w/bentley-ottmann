#include "NaiveParall.hpp"

NaiveParallel::NaiveParallel(const std::vector<Segment>& segments) : segs(segments) {}

bool NaiveParallel::check_intersection(const Segment& s1, const Segment& s2, Point& out_p) {
    Point pa = s1.left, pb = s1.right, pc = s2.left, pd = s2.right;

    int o1 = orientation(pa, pb, pc);
    int o2 = orientation(pa, pb, pd);
    int o3 = orientation(pc, pd, pa);
    int o4 = orientation(pc, pd, pb);

    if (o1 != o2 && o3 != o4) {
        double a1 = pb.y - pa.y;
        double b1 = pa.x - pb.x;
        double c1 = a1 * pa.x + b1 * pa.y;

        double a2 = pd.y - pc.y;
        double b2 = pc.x - pd.x;
        double c2 = a2 * pc.x + b2 * pc.y;

        double det = a1 * b2 - a2 * b1;

        if (std::abs(det) > 1e-9) {
            out_p.x = (b2 * c1 - b1 * c2) / det;
            out_p.y = (a1 * c2 - a2 * c1) / det;
            return true;
        }
    }
    return false;
}

void NaiveParallel::worker_task(int start_idx, int end_idx) {
    std::vector<Point> local_intersections;
    int n = segs.size();

    for (int i = start_idx; i < end_idx; i++) {
        for (int j = i + 1; j < n; j++) {
            Point tmp_p;
            if(check_intersection(segs[i], segs[j], tmp_p)) local_intersections.push_back(tmp_p);
        }
    }

    std::lock_guard<std::mutex> lock(mtx);
    intersections.insert(intersections.end(), local_intersections.begin(), local_intersections.end());
}

void NaiveParallel::solve(int num_threads) {
    n_threads = num_threads;
    int n = segs.size();
    int chunk_size = n / num_threads;

    std::vector<std::thread> workers;

    for (int t = 0; t < num_threads; t++) {
        int start = t * chunk_size;
        int end = (t == num_threads - 1) ? n : start + chunk_size;

        workers.emplace_back(&NaiveParallel::worker_task, this, start, end);
    }

    for (std::thread& worker_thread : workers) {
        if (worker_thread.joinable()) worker_thread.join();
    }
}

void NaiveParallel::printInters() {
    std::sort(intersections.begin(), intersections.end());
    std::cout << "\nNaive Parallel Result ("<< n_threads << " threads)" << std::endl;
    std::cout << intersections.size() << std::endl;
    for(Point p : intersections) {
        std::cout << "x = " << p.x << " y = "<< p.y << std::endl;
    }
}

int NaiveParallel::getNT() {
    return n_threads;
}

std::vector<Point> NaiveParallel::getInters() {
    std::sort(intersections.begin(), intersections.end());
    return intersections;
}