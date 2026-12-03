#include "Point.h"
#include "Line.h"
#include "Rectangle.h"
#include "Triangle.h"
#include "Circle.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
    bool almostEqual(double a, double b, double eps = 1e-5) {
        return std::fabs(a - b) <= eps;
    }

    void testPoint() {
        std::cout << "=== TEST POINT ===\n";
        Point root;
        assert(almostEqual(root.X(), 0.0f) && almostEqual(root.Y(), 0.0f));
        std::cout << "Default Point: (" << root.X() << ", " << root.Y() << ")\n";

        Point node(7, 12);
        assert(almostEqual(node.X(), 7.0f) && almostEqual(node.Y(), 12.0f));
        std::cout << "Param Point: (" << node.X() << ", " << node.Y() << ")\n";

        Point copyNode(node);
        copyNode.SetX(10);
        copyNode.SetY(20);
        assert(almostEqual(node.X(), 7.0f) && almostEqual(node.Y(), 12.0f));
        assert(almostEqual(copyNode.X(), 10.0f) && almostEqual(copyNode.Y(), 20.0f));

        Point assigned;
        assigned = node;
        assert(almostEqual(assigned.X(), 7.0f) && almostEqual(assigned.Y(), 12.0f));

        Point *p = new Point(12, 198);
        assert(almostEqual(p->X(), 12.0f) && almostEqual(p->Y(), 198.0f));
        std::cout << "Heap Point: (" << p->X() << ", " << p->Y() << ")\n";
        delete p;

        std::cout << "Point tests passed!\n\n";
    }

    void testLine() {
        std::cout << "=== TEST LINE ===\n";
        Line defaultLine;
        assert(almostEqual(defaultLine.Length(), 0.0));
        std::cout << "Default Line length: " << defaultLine.Length() << "\n";

        Point a(0, 0), b(3, 4);
        Line l1(&a, &b);
        assert(almostEqual(l1.Length(), 5.0));
        std::cout << "Line (0,0)-(3,4) length: " << l1.Length() << "\n";

        // Test deep copy (copy constructor & operator=)
        Line l2(l1);
        l2.getEnd()->SetX(6);
        l2.getEnd()->SetY(8);
        assert(almostEqual(l1.Length(), 5.0));
        assert(almostEqual(l2.Length(), 10.0));

        Line l3;
        l3 = l1;
        assert(almostEqual(l3.Length(), 5.0));
        l3.getStart()->SetX(3);
        assert(almostEqual(l1.getStart()->X(), 0.0f));

        // Test nullptr handling
        Line lNull(nullptr, &b);
        assert(almostEqual(lNull.getStart()->X(), 0.0f) && almostEqual(lNull.getStart()->Y(), 0.0f));
        assert(almostEqual(lNull.Length(), 5.0));

        std::cout << "Line tests passed!\n\n";
    }

    void testRectangle() {
        std::cout << "=== TEST RECTANGLE ===\n";
        Rectangle defaultRect;
        assert(almostEqual(defaultRect.getWidth(), 0.0));
        assert(almostEqual(defaultRect.getHeight(), 0.0));
        assert(almostEqual(defaultRect.Perimeter(), 0.0));
        assert(almostEqual(defaultRect.Area(), 0.0));

        Point tl(1, 5), br(6, 2);
        Rectangle r1(&tl, &br);
        assert(almostEqual(r1.getWidth(), 5.0));
        assert(almostEqual(r1.getHeight(), 3.0));
        assert(almostEqual(r1.Perimeter(), 16.0));
        assert(almostEqual(r1.Area(), 15.0));
        std::cout << "Rectangle width=" << r1.getWidth()
                  << ", height=" << r1.getHeight()
                  << ", perimeter=" << r1.Perimeter()
                  << ", area=" << r1.Area() << "\n";

        // Test deep copy
        Rectangle r2(r1);
        r2.getBottomRight()->SetX(11);
        assert(almostEqual(r1.getWidth(), 5.0));
        assert(almostEqual(r2.getWidth(), 10.0));

        Rectangle r3;
        r3 = r1;
        assert(almostEqual(r3.Area(), 15.0));

        // Test invalid nullptr argument
        bool threw = false;
        try {
            Rectangle invalid(nullptr, &br);
        } catch (const std::invalid_argument &e) {
            threw = true;
            std::cout << "Caught expected Rectangle error: " << e.what() << "\n";
        }
        assert(threw);

        std::cout << "Rectangle tests passed!\n\n";
    }

    void testTriangle() {
        std::cout << "=== TEST TRIANGLE ===\n";
        Triangle defaultTri;
        assert(almostEqual(defaultTri.Perimeter(), 0.0));
        assert(almostEqual(defaultTri.Area(), 0.0));

        Point a(0, 0), b(3, 0), c(0, 4);
        Triangle t1(&a, &b, &c);
        std::vector<double> edges = t1.getThreeLengthEdge();
        assert(edges.size() == 3);
        assert(almostEqual(edges[0], 3.0));
        assert(almostEqual(edges[1], 4.0));
        assert(almostEqual(edges[2], 5.0));
        assert(almostEqual(t1.Perimeter(), 12.0));
        assert(almostEqual(t1.Area(), 6.0));

        Point *centroid = t1.GetCentroid();
        assert(almostEqual(centroid->X(), 1.0f));
        assert(almostEqual(centroid->Y(), 4.0f / 3.0f));
        std::cout << "Triangle edges: " << edges[0] << ", " << edges[1] << ", " << edges[2] << "\n";
        std::cout << "Triangle perimeter=" << t1.Perimeter()
                  << ", area=" << t1.Area()
                  << ", centroid=(" << centroid->X() << ", " << centroid->Y() << ")\n";
        delete centroid;

        // Test deep copy & assignment
        Triangle t2(t1);
        std::vector<Point*> pts = t2.getThreePoint();
        pts[1]->SetX(6);
        assert(almostEqual(t1.Perimeter(), 12.0));
        assert(!almostEqual(t2.Perimeter(), 12.0));

        Triangle t3;
        t3 = t1;
        assert(almostEqual(t3.Area(), 6.0));

        // Test invalid nullptr argument
        bool threw = false;
        try {
            Triangle invalid(&a, nullptr, &c);
        } catch (const std::invalid_argument &e) {
            threw = true;
            std::cout << "Caught expected Triangle error: " << e.what() << "\n";
        }
        assert(threw);

        std::cout << "Triangle tests passed!\n\n";
    }

    void testCircle() {
        std::cout << "=== TEST CIRCLE ===\n";
        Circle defaultCircle;
        assert(almostEqual(defaultCircle.getRadius(), 1.0));
        assert(almostEqual(defaultCircle.getCenter()->X(), 0.0f));
        assert(almostEqual(defaultCircle.getCenter()->Y(), 0.0f));

        Circle c1(5.0);
        assert(almostEqual(c1.getRadius(), 5.0));
        assert(almostEqual(c1.Perimeter(), 2.0 * 5.0 * 3.14159265358979323846));
        assert(almostEqual(c1.Area(), 25.0 * 3.14159265358979323846));

        Point center(2, -3);
        Circle c2(&center, 3.0);
        assert(almostEqual(c2.getCenter()->X(), 2.0f));
        assert(almostEqual(c2.getCenter()->Y(), -3.0f));
        std::cout << "Circle center=(" << c2.getCenter()->X() << ", " << c2.getCenter()->Y()
                  << "), R=" << c2.getRadius()
                  << ", perimeter=" << c2.Perimeter()
                  << ", area=" << c2.Area() << "\n";

        // Test deep copy & assignment
        Circle c3(c2);
        c3.getCenter()->SetX(100);
        assert(almostEqual(c2.getCenter()->X(), 2.0f));

        Circle c4;
        c4 = c2;
        assert(almostEqual(c4.getRadius(), 3.0));
        assert(almostEqual(c4.getCenter()->Y(), -3.0f));

        // Test invalid radius and nullptr
        bool threwRadius = false;
        try {
            Circle invalidR(0);
        } catch (const std::invalid_argument &e) {
            threwRadius = true;
            std::cout << "Caught expected Circle radius error: " << e.what() << "\n";
        }
        assert(threwRadius);

        bool threwNull = false;
        try {
            Circle invalidCenter(nullptr, 2.0);
        } catch (const std::invalid_argument &e) {
            threwNull = true;
            std::cout << "Caught expected Circle center error: " << e.what() << "\n";
        }
        assert(threwNull);

        std::cout << "Circle tests passed!\n\n";
    }
}

int main() {
    testPoint();
    testLine();
    testRectangle();
    testTriangle();
    testCircle();

    std::cout << "ALL CLASS TESTS PASSED!\n";
    return 0;
}

