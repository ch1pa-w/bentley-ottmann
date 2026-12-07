#include "BentleyOttman.hpp"

BentleyOttman::BentleyOttman(const std::vector<Segment>& segments) : segs(segments) {}

void BentleyOttman::check_intersection(const Segment& s1, const Segment& s2, double currX) {
    int id1 = std::min(s1.id, s2.id);
    int id2 = std::max(s1.id, s2.id);
    
    if (checked_pairs.count({id1, id2})) return;
    checked_pairs.insert({id1, id2});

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
            double ix = (b2 * c1 - b1 * c2) / det;
            double iy = (a1 * c2 - a2 * c1) / det;

            if (ix > currX  || (std::abs(ix - currX) < 1e-9)) {
                event_queue.push(event(c, s1.id, s2.id, ix, iy));
            }
        }
    }
}

void BentleyOttman::solve() {
    for (int i = 0; i < segs.size(); i++) {
        event_queue.push(event(b, segs[i].id, -1, segs[i].left.x, segs[i].left.y));
        event_queue.push(event(e, segs[i].id, -1, segs[i].right.x, segs[i].right.y));
    }

    while (!event_queue.empty()) {
        event curr_event = event_queue.top();
        event_queue.pop();
        GLOBAL_CURR_X = curr_event.x;

        if (curr_event.t == b) {
            Segment seg = segs[curr_event.s1];
            active_segs.insert(seg, seg.id);
            // active_segs.printCount();
            int pred = active_segs.getPredecessor(seg);
            int succ = active_segs.getSuccessor(seg);

            if (pred != -1) check_intersection(seg, segs[pred], curr_event.x);
            if (succ != -1) check_intersection(seg, segs[succ], curr_event.x);
        }
        else if (curr_event.t == e) {
            Segment seg = segs[curr_event.s1];

            int pred = active_segs.getPredecessor(seg);
            int succ = active_segs.getSuccessor(seg);

            if (pred != -1 && succ != -1) check_intersection(segs[pred], segs[succ], curr_event.x);
            // GLOBAL_CURR_X = curr_event.x - 1e-9;
            active_segs.remove(seg);
            // active_segs.printCount();
        }
        else if (curr_event.t == c) {
            intersections.push_back(Point(curr_event.x, curr_event.y));

            Segment s1 = segs[curr_event.s1];
            Segment s2 = segs[curr_event.s2];

            GLOBAL_CURR_X = curr_event.x - 1e-9;
            active_segs.remove(s1);
            // active_segs.printCount();
            active_segs.remove(s2);
            // active_segs.printCount();

            GLOBAL_CURR_X = curr_event.x + 1e-9 ;

            active_segs.insert(s1, s1.id);
            // active_segs.printCount();
            active_segs.insert(s2, s2.id);
            // active_segs.printCount();

            int pred_s1 = active_segs.getPredecessor(s1);
            int succ_s1 = active_segs.getSuccessor(s1);
            int pred_s2 = active_segs.getPredecessor(s2);
            int succ_s2 = active_segs.getSuccessor(s2);

            if (pred_s1 != -1) check_intersection(s1, segs[pred_s1], curr_event.x);
            if (succ_s1 != -1) check_intersection(s1, segs[succ_s1], curr_event.x);
            if (pred_s2 != -1) check_intersection(s2, segs[pred_s2], curr_event.x);
            if (succ_s2 != -1) check_intersection(s2, segs[succ_s2], curr_event.x);
            
            GLOBAL_CURR_X = curr_event.x;
        }
    }    
}

void BentleyOttman::printInters() {
    std::sort(intersections.begin(), intersections.end());
    std::cout << "\nBentley-Ottman Result" << std::endl;
    std::cout << intersections.size() << std::endl;
    for(Point p : intersections) {
        std::cout << "x = " << p.x << " y = "<< p.y << std::endl;
    }
}

std::vector<Point> BentleyOttman::getInters() {
    std::sort(intersections.begin(), intersections.end());
    return intersections;
}