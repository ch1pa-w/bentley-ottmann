#pragma once
#include <cmath>

extern double GLOBAL_CURR_X;

enum class EventType { End, Cross, Begin };

class event{
public:
    EventType t;
    int s1, s2;
    double x, y;

    event();
    event(EventType tt, int ss1, int ss2, double xx, double yy);

    bool operator>(const event& other) const;
};

class Point {
public:
    double x,y;
    Point();
    Point(double xx, double yy);
};

class Segment {
public:
    int id;
    Point left;
    Point right;

    Segment();
    Segment(int idd, Point p1, Point p2);
    double getY(double currX) const;
};

bool operator<(const Segment& a, const Segment& b);
bool operator>(const Segment& a, const Segment& b);
bool operator<(const Point& a, const Point& b);
bool operator>(const Point& a, const Point& b);

int orientation(Point p, Point q, Point r);