#include <iostream>
#include <unordered_set>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Point {
    double x, y;
};

double randomValue() {
    return -100.0 + (double)rand() / RAND_MAX * 200.0;
}

int main() {
    int n;
    cout << "Enter number of points: ";
    cin >> n;

    srand(time(0));

    unordered_set<double> usedX, usedY;
    vector<Point> points;

    while (points.size() < n) {
        double x = randomValue();
        double y = randomValue();

        // ensure unique x and unique y
        if (usedX.count(x) == 0 && usedY.count(y) == 0) {
            usedX.insert(x);
            usedY.insert(y);
            points.push_back({x, y});
        }
    }

    // display generated points
    cout << "\nGenerated Points:\n";
    for (const auto &p : points) {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }

    return 0;
}
