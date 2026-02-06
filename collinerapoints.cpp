#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

struct Point
{
    double x, y;
};

/* Check if three points are collinear */
bool collinear(const Point &a, const Point &b, const Point &c)
{
    // Area of triangle method
    return fabs((b.x - a.x) * (c.y - a.y) -
                (c.x - a.x) * (b.y - a.y)) < 1e-9; // if area of triangle is almost zero than we treat those points as colliner
}

/* Generate random value in [-100.0, +100.0] */
double randomValue()
{
    return -100.0 + (double)rand() / RAND_MAX * 200.0;
}

int main()
{
    int n;
    cout << "Enter number of points (at least 100): ";
    cin >> n;

    if (n < 100)
    {
        cout << "n must be at least 100!\n";
        return 0;
    }

    srand(time(0));
    vector<Point> points;

    while (points.size() < n)
    {
        Point p{randomValue(), randomValue()};
        bool isValid = true;

        // Check collinearity with all existing pairs

        int k = points.size();
        for (int i = 0; i < k && isValid; i++)
        {
            for (int j = i + 1; j < k; j++)
            {
                if (collinear(points[i], points[j], p))
                {
                    isValid = false;
                    break;
                }
            }
        }

        if (isValid)
        {
            points.push_back(p);
        }
    }

    // all points
    cout << "\nGenerated Points:\n";
    for (const auto &p : points)
    {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }

    return 0;
}
