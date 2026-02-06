#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

double randomDouble()
{
    return -10.0 + static_cast<double>(rand()) / RAND_MAX * 20.0;
}

int main()
{
    int n;

    do
    {
        cout << "Enter number of points (positive integer): ";
        cin >> n;
    } while (n <= 0);

    ofstream file("points.txt");   // store points in fle 
    if (!file)
    {
        cout << "Error opening file!" << endl;
        return 1;
    }
    srand(time(0));
    for (int i = 0; i < n; i++)
    {
        double x = randomDouble();
        double y = randomDouble();
        file << x << " " << y << endl;
    }
    file.close();
    cout << "Points saved to points.txt\n";

    // Plot using gnuplot 

    FILE *gnuplotPipe = popen("gnuplot -persistent", "w");
    if (!gnuplotPipe)
    {
        cout << "Gnuplot not found!" << endl;
        return 1;
    }
    fprintf(gnuplotPipe, "set title 'Random 2D Points'\n");
    fprintf(gnuplotPipe, "set xlabel 'X-axis'\n");
    fprintf(gnuplotPipe, "set ylabel 'Y-axis'\n");
    fprintf(gnuplotPipe, "set grid\n");
    fprintf(gnuplotPipe, "plot 'points.txt' using 1:2 with points pt 7 ps 1 title 'Points'\n");

    pclose(gnuplotPipe);

    return 0;
}
