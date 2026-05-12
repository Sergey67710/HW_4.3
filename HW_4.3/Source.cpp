#include <iostream>
#include <string>
#include <vector>
#include <cmath> 
#include <locale> 

using namespace std;

const double EPSILON = 1e-9;

class Shape {
protected:
    virtual bool check_basic() const {
        return true; 
    }

public:
    virtual string get_type() const = 0;
    virtual int get_sides_count() const = 0;

    virtual void print_info() const {
        cout << get_type() << ":" << endl;
        cout << (check() ? "Правильная" : "Неправильная") << endl;
        cout << "Количество сторон: " << get_sides_count() << endl;
    }

    virtual bool check() const {
        return check_basic();
    }
};

class BasicShape : public Shape {
public:
    string get_type() const override { return "Фигура"; }
    int get_sides_count() const override { return 0; }
};

class Triangle : public Shape {
protected:
    double a, b, c;
    double A, B, C;

    bool check_basic() const override {
        if (a <= 0 || b <= 0 || c <= 0) return false;
        if (A <= 0 || B <= 0 || C <= 0) return false;
        if (abs(A + B + C - 180.0) > EPSILON) return false;
        return true;
    }

public:
    Triangle(double a_, double b_, double c_, double A_, double B_, double C_)
        : a(a_), b(b_), c(c_), A(A_), B(B_), C(C_) {}

    string get_type() const override { return "Треугольник"; }
    int get_sides_count() const override { return 3; }

    void print_info() const override {
        Shape::print_info();
        cout << "Стороны: a=" << a << " b=" << b << " c=" << c << endl;
        cout << "Углы: A=" << A << " B=" << B << " C=" << C << endl;
    }

    bool check() const override {
        return check_basic();
    }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(double a_, double b_, double c_, double A_, double B_)
        : Triangle(a_, b_, c_, A_, B_, 90) {}

    string get_type() const override { return "Прямоугольный треугольник"; }

    bool check() const override {
        if (!Triangle::check()) return false;
        return abs(C - 90.0) < EPSILON;
    }
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(double a_, double b_, double A_, double B_)
        : Triangle(a_, b_, a_, A_, B_, A_) {}

    string get_type() const override { return "Равнобедренный треугольник"; }

    bool check() const override {
        if (!Triangle::check()) return false;
        return (abs(a - c) < EPSILON) && (abs(A - C) < EPSILON);
    }
};

class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(double side)
        : Triangle(side, side, side, 60, 60, 60) {}

    string get_type() const override { return "Равносторонний треугольник"; }

    bool check() const override {
        if (!Triangle::check()) return false;
        return (abs(a - b) < EPSILON) &&
            (abs(b - c) < EPSILON) &&
            (abs(A - 60.0) < EPSILON) &&
            (abs(B - 60.0) < EPSILON) &&
            (abs(C - 60.0) < EPSILON);
    }
};

class Quadrilateral : public Shape {
protected:
    double a, b, c, d;
    double A, B, C, D;

    bool check_basic() const override {
        if (a <= 0 || b <= 0 || c <= 0 || d <= 0) return false;
        if (A <= 0 || B <= 0 || C <= 0 || D <= 0) return false;
        if (abs(A + B + C + D - 360.0) > EPSILON) return false;
        return true;
    }

public:
    Quadrilateral(double a_, double b_, double c_, double d_,
        double A_, double B_, double C_, double D_)
        : a(a_), b(b_), c(c_), d(d_), A(A_), B(B_), C(C_), D(D_) {}

    string get_type() const override { return "Четырёхугольник"; }
    int get_sides_count() const override { return 4; }

    void print_info() const override {
        Shape::print_info();
        cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << endl;
        cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << endl;
    }

    bool check() const override {
        return check_basic();
    }
};

class Parallelogram : public Quadrilateral {
public:
    Parallelogram(double a_, double b_, double A_, double B_)
        : Quadrilateral(a_, b_, a_, b_, A_, B_, A_, B_) {}

    string get_type() const override { return "Параллелограмм"; }

    bool check() const override {
        if (!Quadrilateral::check()) return false;
        return (abs(a - c) < EPSILON) &&
            (abs(b - d) < EPSILON) &&
            (abs(A - C) < EPSILON) &&
            (abs(B - D) < EPSILON);
    }
};

class Rectangle : public Parallelogram {
public:
    Rectangle(double a_, double b_)
        : Parallelogram(a_, b_, 90, 90) {}

    string get_type() const override { return "Прямоугольник"; }

    bool check() const override {
        if (!Parallelogram::check()) return false;
        return (abs(A - 90.0) < EPSILON) &&
            (abs(B - 90.0) < EPSILON) &&
            (abs(C - 90.0) < EPSILON) &&
            (abs(D - 90.0) < EPSILON);
    }
};

class Square : public Rectangle {
public:
    Square(double side) : Rectangle(side, side) {}

    string get_type() const override { return "Квадрат"; }

    bool check() const override {
        if (!Rectangle::check()) return false;
        return (abs(a - b) < EPSILON) &&
            (abs(b - c) < EPSILON) &&
            (abs(c - d) < EPSILON);
    }
};

class Rhombus : public Parallelogram {
public:
    Rhombus(double side, double A_, double B_)
        : Parallelogram(side, side, A_, B_) {}

    string get_type() const override { return "Ромб"; }

    bool check() const override {
        if (!Parallelogram::check()) return false;
        return (abs(a - b) < EPSILON) &&
            (abs(b - c) < EPSILON) &&
            (abs(c - d) < EPSILON);
    }
};

int main() {

    setlocale(LC_ALL, "ru_RU.UTF-8");

    vector<Shape*> shapes;

    shapes.push_back(new BasicShape());

    shapes.push_back(new Triangle(10, 20, 30, 50, 60, 70));

    shapes.push_back(new RightTriangle(10, 20, 30, 50, 60));

    shapes.push_back(new RightTriangle(10, 20, 30, 50, 40));

    shapes.push_back(new IsoscelesTriangle(10, 20, 50, 60));

    shapes.push_back(new EquilateralTriangle(30));

    shapes.push_back(new Quadrilateral(10, 20, 30, 40, 50, 60, 70, 80));

    shapes.push_back(new Rectangle(10, 20));

    shapes.push_back(new Square(20));

    shapes.push_back(new Parallelogram(20, 30, 30, 40));

    shapes.push_back(new Rhombus(30, 30, 40));

    for (Shape* shape : shapes) {
        shape->print_info();
        cout << endl;
    }

    for (Shape* shape : shapes) {
        delete shape;
    }
    shapes.clear();

    return EXIT_SUCCESS;
}