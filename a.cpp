#include <iostream>
using namespace std;

// Pure interface class
class Shape
{
public:
    virtual void draw() = 0;
    virtual double area() = 0;

    // Polymorphic clone
    virtual Shape *clone() = 0;

    virtual ~Shape()
    {
        cout << "Shape destructor called for type: " << typeid(*this).name() << "\n";
    }
};

// ---------------- Circle ----------------
class Circle : public Shape
{
    double r;

public:
    Circle(double radius) { r = radius; }

    void draw() override
    {
        cout << "Drawing Circle\n";
    }

    double area() override
    {
        return 3.14 * r * r;
    }

    Shape *clone() override
    {

        return new Circle(*this); // copy constructor clone
    }

    ~Circle()
    {
        cout << "Circle destructor called.\n";
    }
};

// ---------------- Rectangle ----------------
class Rectangle : public Shape
{
    double l, w;

public:
    Rectangle(double L, double W)
    {
        l = L;
        w = W;
    }

    void draw() override
    {
        cout << "Drawing Rectangle\n";
    }

    double area() override
    {
        return l * w;
    }

    Shape *clone() override
    {
        return new Rectangle(*this);
    }

    ~Rectangle()
    {
        cout << "Rectangle destructor called.\n";
    }
};

// ---------------- Triangle ----------------
class Triangle : public Shape
{
    double b, h;

public:
    Triangle(double B, double H)
    {
        b = B;
        h = H;
    }

    void draw() override
    {
        cout << "Drawing Triangle\n";
    }

    double area() override
    {
        return 0.5 * b * h;
    }

    Shape *clone() override
    {
        return new Triangle(*this);
    }

    ~Triangle()
    {
        cout << "Triangle destructor called.\n";
    }
};

// -------- Factory Function --------
Shape *createShape(int type)
{
    if (type == 1)
        return new Circle(3);
    if (type == 2)
        return new Rectangle(4, 5);
    if (type == 3)
        return new Triangle(6, 2);

    return nullptr;
}

// ---------------- MAIN ----------------
int main()
{
    cout << "\n=== Factory Runtime Creation ===\n";

    Shape *s1 = createShape(1);
    Shape *s2 = createShape(2);
    Shape *s3 = createShape(3);

    Shape *arr[3] = {s1, s2, s3};

    for (int i = 0; i < 3; i++)
    {
`
        arr[i]->draw();
        cout << "Area = " << arr[i]->area() << endl;
        cout << "----\n";
    }

    cout << "\n=== Polymorphic Cloning ===\n";

    Shape *copy1 = arr[0]->clone();
    copy1->draw();
    cout << "Cloned Area = " << copy1->area() << endl;

    cout << "\n=== Destructor Sequence ===\n";

    for (int i = 0; i < 3; i++)
        delete arr[i];

    delete copy1;

    return 0;
}
