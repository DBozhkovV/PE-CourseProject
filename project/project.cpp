#include <iostream>
#include <fstream>
#include <cmath>
#include <cstring>
#include <string>

using namespace std;

class Point {
private:
    double x, y;
    char* name;

public:
    Point() {
        x = y = 0;
        name = new char[1];
        name[0] = '\0';
    }

    Point(double x, double y, const char* n) {
        this->x = x;
        this->y = y;
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
    }

    Point(const Point& p) {
        x = p.x;
        y = p.y;
        name = new char[strlen(p.name) + 1];
        strcpy_s(name, strlen(p.name) + 1, p.name);
    }

    Point& operator=(const Point& p) {
        if (this != &p) {
            delete[] name;
            x = p.x;
            y = p.y;
            name = new char[strlen(p.name) + 1];
            strcpy_s(name, strlen(p.name) + 1, p.name);
        }
        return *this;
    }

    double getX() const { return x; }

    double getY() const { return y; }

    const char* getName() const { return name; }

    ~Point() {
        delete[] name;
    }

};

class Circle {
private:
    Point center;
    double r;
    string color;

public:
    Circle() {
        r = 1;
        color = "black";
    }

    Circle(Point c, double r, const string& col) {
        center = c;
        this->r = r;
        color = col;
    }

    ~Circle() {}

    double distanceToPoint(Point p) {
        return sqrt(pow(center.getX() - p.getX(), 2) +
            pow(center.getY() - p.getY(), 2));
    }

    friend ostream& operator<<(ostream& os, Circle& c) {
        os << "Center: " << c.center.getName()
            << " (" << c.center.getX() << ", " << c.center.getY() << ") "
            << "R=" << c.r
            << " Color=" << c.color;
        return os;
    }

    double operator-(Circle c) {
        double d = sqrt(pow(center.getX() - c.center.getX(), 2) +
            pow(center.getY() - c.center.getY(), 2));

        if (d >= r + c.r)
            return 0;

        double rMin = (r < c.r) ? r : c.r;
        return 3.14159 * rMin * rMin;
    }
};

int main() {
    Point p(0, 0, "P");

    Circle c1(Point(1, 1, "A"), 3, "red");
    Circle c2(Point(5, 1, "B"), 2, "blue");
    Circle c3(Point(-2, 2, "C"), 4, "shareno");

    Circle circles[3] = { c1, c2, c3 };

    ofstream file("circles.txt");
    for (int i = 0; i < 3; i++) {
        file << circles[i] << endl;
    }
    file.close();

    for (int i = 0; i < 2; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (circles[i].distanceToPoint(p) >
                circles[j].distanceToPoint(p)) {
                Circle temp = circles[i];
                circles[i] = circles[j];
                circles[j] = temp;
            }
        }
    }

    cout << "Circles sorted by distance to point P:\n";
    for (int i = 0; i < 3; i++) {
        cout << circles[i] << endl;
    }

    cout << "\nIntersection area between first two circles: "
        << (c1 - c2) << endl;

    return 0;
}
