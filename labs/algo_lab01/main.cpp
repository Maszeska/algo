#include <iostream>
using namespace std;


void calculation(int* area, int x1, int y1, int x2, int y2) {
    *area += (x1*y2);
    *area -= (x2*y1);
}
struct vertex {
    int xCoordinate, yCoordinate;
};

int main() {
  int numOfPolygons;
  cin >> numOfPolygons;

    for (int i = 0; i < numOfPolygons; ++i) {
        bool nowA = false;
        int area = 0, numOfCoordinates;
        struct vertex first, a, b, last;

        cin >> numOfCoordinates;

        cin >> first.xCoordinate >> first.yCoordinate;
        cin >> a.xCoordinate >> a.yCoordinate;

        calculation(&area, a.xCoordinate, a.yCoordinate, first.xCoordinate, first.yCoordinate);

        for (int j = 0; j < numOfCoordinates/2 - 3; ++j) {
            if (nowA) {
                cin >> a.xCoordinate >> a.yCoordinate;
                nowA = false;
                calculation(&area, a.xCoordinate, a.yCoordinate, b.xCoordinate, b.yCoordinate);
            }
            else {
                cin >> b.xCoordinate >> b.yCoordinate;
                nowA = true;
                calculation(&area, b.xCoordinate, b.yCoordinate, a.xCoordinate, a.yCoordinate);
            }
        }
        cin >> last.xCoordinate >> last.yCoordinate;

        if (nowA) {
            calculation(&area,last.xCoordinate, last.yCoordinate, b.xCoordinate, b.yCoordinate);
        }
        else {
            calculation(&area, last.xCoordinate, last.yCoordinate, a.xCoordinate, a.yCoordinate);
        }

        calculation(&area,  first.xCoordinate, first.yCoordinate, last.xCoordinate,last.yCoordinate);

        cout << abs(area)/2 << endl;
    }
}
