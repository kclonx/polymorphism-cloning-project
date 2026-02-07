#include <iostream>
using namespace std;

// Abstract Base Class
class Shape
{
public:
    // Pure virtual function
    virtual void draw() = 0;

    // Virtual function
    virtual void area()
    {
        cout << "Shape area calculation." << endl;
    }

    // Non-virtual function
    void message()
    {
        cout << "This is Shape base class message." << endl;
    }

    // Virtual destructor
    virtual ~Shape()
    {
        cout << "Shape destructor called." << endl;
    }
};

// Derived class 1
class Circle : public Shape
{
    float radius;

public:
    Circle(float r)
    {
        radius = r;
    }

    void draw()
    {
        cout << "Drawing Circle." << endl;
    }

    void area()
    {
        cout << "Circle Area = " << 3.14 * radius * radius << endl;
    }

    // Function hiding (not virtual in base)
    void message()
    {
        cout << "Circle class message." << endl;
    }

    ~Circle()
    {
        cout << "Circle destructor called." << radius << endl;
    }
};

// Derived class 2
class Rectangle : public Shape
{
    float length, width;

public:
    Rectangle(float l, float w)
    {
        length = l;
        width = w;
    }

    void draw()
    {
        cout << "Drawing Rectangle." << endl;
    }

    void area()
    {
        cout << "Rectangle Area = " << length * width << endl;
    }

    ~Rectangle()
    {
        cout << "Rectangle destructor called." << length << endl;
    }
};

int main()
{
    Shape *s1; // Base pointer

    Circle c(5);
    Rectangle r(4, 6);

    cout << "\n--- Circle Binding ---\n";
    s1 = &c;
    s1->draw();    // Runtime binding
    s1->area();    // Runtime binding
    s1->message(); // Compile-time binding

    cout << "\nDirect object call:\n";
    c.message(); // Circle version

    cout << "\n--- Rectangle Binding ---\n";
    s1 = &r;
    s1->draw();
    s1->area();
    s1->message();

    cout << "\n--- Destructor Test ---\n";

    Shape *s2 = new Circle(3);
    s2->area();

    delete s2; // Virtual destructor test

    return 0;
}
