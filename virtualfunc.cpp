#include <iostream>
using namespace std;

// Base class (Abstract class)
class Shape
{
public:
    // Pure virtual function
    virtual void draw() = 0;

    // Normal function
    void message()
    {
        cout << "This is Shape base class." << endl;
    }
};

// Derived class 1
class Circle : public Shape
{
public:
    void draw()
    {
        cout << "Drawing Circle." << endl;
    }
    void message()
    {
        cout << "This is circle derived class." << endl;
    }
};

// Derived class 2
class Rectangle : public Shape
{
public:
    void draw()
    {
        cout << "Drawing Rectangle." << endl;
    }
};

int main()
{
    // Shape s; ❌ Error: Cannot create object of abstract class

    Shape *s1; // Base class pointer

    Circle c;
    Rectangle r;

    s1 = &c;
    s1->draw();
    s1->message();

    s1 = &r;
    s1->draw();

    return 0;
}
