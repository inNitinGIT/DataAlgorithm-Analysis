#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <limits>

using namespace std;

struct Point {
    double x;
    double y;
};

double get_random(double min, double max) {
    return min + (rand() / (double)RAND_MAX) * (max - min);
}

int main() {
    int n;

    while (true) {
        cout << "Enter number of points (positive integer): ";
        if (cin >> n && n > 0) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    srand((unsigned int)time(nullptr));

    vector<Point> points(n);

    int top_idx = 0;
    double min_y_val = 100.0;

    cout << "Generating " << n << " points...\n";

    for (int i = 0; i < n; i++) {
        points[i].x = get_random(-10.0, 10.0);
        points[i].y = get_random(-10.0, 10.0);

        if (points[i].y > points[top_idx].y) {
            top_idx = i;
        }
        if (points[i].y < min_y_val) {
            min_y_val = points[i].y;
        }
    }

    Point T1 = points[top_idx];

    double m_left  = 1000.0;
    double m_right = -1000.0;

    for (int i = 0; i < n; i++) {
        if (i == top_idx) continue;

        double dx = points[i].x - T1.x;
        double dy = points[i].y - T1.y;

        if (dx == 0) continue;

        double slope = dy / dx;

        if (dx < 0) {
            if (slope < m_left) m_left = slope;
        } else {
            if (slope > m_right) m_right = slope;
        }
    }

    if (m_left > 0)  m_left *= 0.8;
    else             m_left = 1.0;

    if (m_right < 0) m_right *= 0.8;
    else             m_right = -1.0;

    double m_base = 0.1;
    double c_base = min_y_val - 5.0;

    double c_left = T1.y - m_left * T1.x;
    double T2_x = (c_base - c_left) / (m_left - m_base);
    double T2_y = m_base * T2_x + c_base;

    double c_right = T1.y - m_right * T1.x;
    double T3_x = (c_base - c_right) / (m_right - m_base);
    double T3_y = m_base * T3_x + c_base;

    ofstream pf("points.dat");
    for (const auto& p : points) {
        pf << p.x << " " << p.y << "\n";
    }
    pf.close();

    ofstream tf("triangle.dat");
    tf << T1.x << " " << T1.y << "\n";
    tf << T2_x << " " << T2_y << "\n";
    tf << T3_x << " " << T3_y << "\n";
    tf << T1.x << " " << T1.y << "\n";
    tf.close();

    cout << "Data saved.\n";
    cout << "T1=(" << T1.x << ", " << T1.y << ") "
         << "T2=(" << T2_x << ", " << T2_y << ") "
         << "T3=(" << T3_x << ", " << T3_y << ")\n";

#ifdef _WIN32
    FILE* gp = _popen("gnuplot -persistent", "w");
#else
    FILE* gp = popen("gnuplot -persistent", "w");
#endif

    if (gp) {
        fprintf(gp, "set title 'Enclosing Triangle T with Points P'\n");
        fprintf(gp, "set grid\n");
        fprintf(gp, "set size ratio -1\n");
        fprintf(gp, "set autoscale\n");

        fprintf(gp,
            "plot 'points.dat' with points pt 7 lc rgb 'blue' title 'Points P', "
            "'triangle.dat' with lines lw 2 lc rgb 'red' title 'Triangle T', "
            "'points.dat' every ::%d::%d with points pt 7 lc rgb 'red' title 'Vertex From P'\n",
            top_idx, top_idx);

#ifdef _WIN32
        _pclose(gp);
#else
        pclose(gp);
#endif
    } else {
        cout << "Gnuplot not found.\n";
    }
    return 0;
}
