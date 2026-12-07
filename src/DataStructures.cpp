#include "DataStructures.hpp"

double GLOBAL_CURR_X = .0;

int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (std::abs(val) < 1e-9) return 0;
    return (val > 0) ? 1 : 2;
}

event::event() : t(EventType::End), s1(0), s2(0), x(0), y(0) {}

event::event(EventType tt, int ss1, int ss2, double xx, double yy)
    : t(tt), s1(ss1), s2(ss2), x(xx), y(yy) {}

bool event::operator>(const event& other) const{
    if (std::abs(x - other.x) > 1e-9) return x > other.x;
    if (std::abs(y - other.y) > 1e-9) return y > other.y;
    return t > other.t;
}

Point::Point() : x(0), y(0){}

Point::Point(double xx, double yy) : x(xx), y(yy) {}

Segment::Segment() : id(-1), left(Point(0,0)), right(Point(0,0)) {}

Segment::Segment(int idd, Point p1, Point p2) {
    id = idd;
    if (p1.x < p2.x) {left = p1; right = p2;}
    else {left = p2; right = p1;}
}

double Segment::getY(double currX) const {
    if (left.x == right.x) return left.y;
    return left.y + (right.y - left.y) * (currX - left.x) / (right.x - left.x);
}

bool operator<(const Segment& a, const Segment& b) {
    if (a.id == b.id) return false;
    double yA = a.getY(GLOBAL_CURR_X);
    double yB = b.getY(GLOBAL_CURR_X);

    if (yA != yB) {
        return yA < yB;
    }
    return a.id < b.id;
}

bool operator>(const Segment& a, const Segment& b) {
    return b < a;
}

bool operator<(const Point& a, const Point& b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    return a.y < b.y;
}

bool operator>(const Point& a, const Point& b) {
    return b < a;
}