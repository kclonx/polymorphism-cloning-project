#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <typeinfo>
using namespace std;

// Abstract Base Class
class Shape
{
protected:
    string name;
    static int totalShapes;

public:
    // Constructor with member initializer list
    Shape(const string& shapeName) : name(shapeName) {
        totalShapes++;
        cout << "Shape constructor called for: " << name << endl;
    }

    // Copy constructor
    Shape(const Shape& other) : name(other.name) {
        cout << "Shape copy constructor called for: " << name << endl;
    }

    // Assignment operator
    Shape& operator=(const Shape& other) {
        if (this != &other) {
            name = other.name;
            cout << "Shape assignment operator called for: " << name << endl;
        }
        return *this;
    }

    // Pure virtual function
    virtual void draw() = 0;

    // Virtual function
    virtual void area()
    {
        cout << "Shape area calculation." << endl;
    }

    // Virtual function with const
    virtual void displayInfo() const {
        cout << "Shape: " << name << endl;
    }

    // Non-virtual function
    void message()
    {
        cout << "This is Shape base class message." << endl;
    }

    // Static function
    static int getTotalShapes() {
        return totalShapes;
    }

    // Virtual destructor
    virtual ~Shape()
    {
        cout << "Shape destructor called for: " << name << endl;
        totalShapes--;
    }

    // Friend function declaration
    friend void printShapeDetails(const Shape& shape);
};

// Initialize static member
int Shape::totalShapes = 0;

// Friend function definition
void printShapeDetails(const Shape& shape) {
    cout << "Friend function - Shape name: " << shape.name << endl;
}

// Derived class 1
class Circle : public Shape
{
private:
    float radius;
    const float pi; // const member

public:
    // Constructor with member initializer list
    Circle(float r, const string& name = "Circle") 
        : Shape(name), radius(r), pi(3.14159f) {
        cout << "Circle constructor called with radius: " << radius << endl;
    }

    // Override with final (prevents further override)
    void draw() override final {
        cout << "Drawing Circle with radius " << radius << endl;
    }

    void area() override {
        cout << "Circle Area = " << pi * radius * radius << endl;
    }

    // Function hiding (not virtual in base)
    void message() {
        cout << "Circle class message." << endl;
    }

    // Override const function
    void displayInfo() const override {
        cout << "Circle: " << name << ", Radius: " << radius << endl;
    }

    // Method demonstrating move semantics
    Circle(Circle&& other) noexcept 
        : Shape(move(other)), radius(other.radius), pi(other.pi) {
        cout << "Circle move constructor called" << endl;
    }

    // Lambda demonstration
    void demonstrateLambda() {
        auto circumference = [this]() -> float {
            return 2 * pi * radius;
        };
        cout << "Circumference (lambda): " << circumference() << endl;
    }

    ~Circle() {
        cout << "Circle destructor called. Radius: " << radius << endl;
    }

    // Exception handling demonstration
    void validateRadius() {
        if (radius <= 0) {
            throw invalid_argument("Radius must be positive");
        }
    }
};

// Derived class 2
class Rectangle : public Shape
{
protected:
    float length, width;

public:
    // Constructor with delegation
    Rectangle(float l, float w, const string& name = "Rectangle") 
        : Shape(name), length(l), width(w) {
        cout << "Rectangle constructor called with dimensions: " << length << "x" << width << endl;
    }

    void draw() override {
        cout << "Drawing Rectangle with dimensions " << length << "x" << width << endl;
    }

    void area() override {
        cout << "Rectangle Area = " << length * width << endl;
    }

    // Override const function
    void displayInfo() const override {
        cout << "Rectangle: " << name << ", Dimensions: " << length << "x" << width << endl;
    }

    // Template method demonstration
    template<typename T>
    T getPerimeter() const {
        return 2 * (length + width);
    }

    ~Rectangle() {
        cout << "Rectangle destructor called. Length: " << length << endl;
    }
};

// Multiple inheritance demonstration
class ColoredShape : public Shape {
protected:
    string color;

public:
    ColoredShape(const string& name, const string& col) 
        : Shape(name), color(col) {
        cout << "ColoredShape constructor called" << endl;
    }

    void setColor(const string& newColor) {
        color = newColor;
    }

    string getColor() const { return color; }

    ~ColoredShape() {
        cout << "ColoredShape destructor called" << endl;
    }
};

// Diamond problem solution with virtual inheritance
class Square : virtual public Rectangle, virtual public ColoredShape {
public:
    Square(float side, const string& col = "Red") 
        : Rectangle(side, side, "Square"), 
          ColoredShape("Square", col) {
        cout << "Square constructor called" << endl;
    }

    void draw() override {
        cout << "Drawing Square with side " << length << " and color " << color << endl;
    }

    ~Square() {
        cout << "Square destructor called" << endl;
    }
};

// Function demonstrating RTTI
void demonstrateRTTI(Shape* shape) {
    cout << "\n--- RTTI Demonstration ---" << endl;
    cout << "Type name: " << typeid(*shape).name() << endl;
    
    if (Circle* circle = dynamic_cast<Circle*>(shape)) {
        cout << "Successfully cast to Circle" << endl;
        circle->demonstrateLambda();
    } else if (Rectangle* rect = dynamic_cast<Rectangle*>(shape)) {
        cout << "Successfully cast to Rectangle" << endl;
        cout << "Perimeter: " << rect->getPerimeter<float>() << endl;
    }
}

// Function demonstrating smart pointers
void demonstrateSmartPointers() {
    cout << "\n--- Smart Pointers Demonstration ---" << endl;
    
    // Unique pointer
    unique_ptr<Shape> uniqueCircle = make_unique<Circle>(3.0f, "UniqueCircle");
    uniqueCircle->draw();
    
    // Shared pointer
    shared_ptr<Shape> sharedRect = make_shared<Rectangle>(4.0f, 5.0f, "SharedRect");
    shared_ptr<Shape> anotherShared = sharedRect;
    cout << "Shared count: " << sharedRect.use_count() << endl;
    
    // Vector of shapes
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(2.5f));
    shapes.push_back(make_unique<Rectangle>(3.0f, 4.0f));
    
    for (const auto& shape : shapes) {
        shape->draw();
    }
}

int main()
{
    cout << "=== Advanced C++ Concepts Demonstration ===" << endl;
    cout << "Total shapes created: " << Shape::getTotalShapes() << endl;

    Shape *s1; // Base pointer

    Circle c(5, "MyCircle");
    Rectangle r(4, 6, "MyRectangle");

    cout << "\nTotal shapes after creation: " << Shape::getTotalShapes() << endl;

    cout << "\n--- Circle Binding ---" << endl;
    s1 = &c;
    s1->draw();    // Runtime binding
    s1->area();    // Runtime binding
    s1->message(); // Compile-time binding
    s1->displayInfo(); // Const virtual function

    cout << "\nDirect object call:" << endl;
    c.message(); // Circle version
    c.demonstrateLambda(); // Lambda demonstration

    try {
        c.validateRadius(); // Exception handling
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }

    cout << "\n--- Rectangle Binding ---" << endl;
    s1 = &r;
    s1->draw();
    s1->area();
    s1->message();
    s1->displayInfo();

    cout << "\n--- Friend Function ---" << endl;
    printShapeDetails(c);

    cout << "\n--- Copy Constructor and Assignment ---" << endl;
    Circle c2 = c; // Copy constructor
    Circle c3(2, "Temp");
    c3 = c; // Assignment operator

    cout << "\n--- Move Semantics ---" << endl;
    Circle c4 = move(c3); // Move constructor

    cout << "\n--- Multiple Inheritance ---" << endl;
    Square sq(4, "Blue");
    sq.draw();

    cout << "\n--- RTTI Demonstration ---" << endl;
    demonstrateRTTI(&c);
    demonstrateRTTI(&r);

    cout << "\n--- Smart Pointers ---" << endl;
    demonstrateSmartPointers();

    cout << "\n--- Destructor Test ---" << endl;
    Shape *s2 = new Circle(3, "DynamicCircle");
    s2->area();

    delete s2; // Virtual destructor test

    cout << "\nTotal shapes remaining: " << Shape::getTotalShapes() << endl;

    return 0;
}
