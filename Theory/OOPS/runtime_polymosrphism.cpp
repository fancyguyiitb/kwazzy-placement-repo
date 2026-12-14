#include <bits/stdc++.h>
using namespace std;

// =====================================================================================
// RUNTIME POLYMORPHISM
// One interface, many behaviours -- and the choice of WHICH function body runs is made
// while the program runs, based on the ACTUAL type of the object, not on the type of the
// pointer/reference used to reach it.
//
// In C++ it needs all three of these together:
//   1. inheritance             Circle IS-A Shape
//   2. a virtual function      Shape::draw() is marked `virtual`
//   3. a base pointer/reference to a derived object     Shape* s = &circle;  Shape& s = circle;
// Remove any one of them and the call is decided at compile time instead.
//
// Terms used below:
//   static type  = the type written in the code         (Shape* s  -> static type Shape)
//   dynamic type = the type of the object really there   (s points at a Circle -> dynamic type Circle)
//   virtual calls follow the DYNAMIC type; everything else follows the STATIC type.
//
// Sections (each one is a small side-by-side demo in main):
//   1. virtual vs non-virtual
//   2. pointer vs reference vs pass-by-value (object slicing)
//   3. `override`, `final`, and calling the base version on purpose
//   4. abstract classes and pure virtual functions
//   5. virtual destructors
//   6. how it works: vtable and vptr
//   7. virtual calls inside constructors
//   8. default arguments are NOT polymorphic
//   9. downcasting: dynamic_cast vs static_cast
//  10. compile-time vs runtime polymorphism
//  11. the payoff: one loop, many types
// =====================================================================================

void section(const string& title) {
    cout << "\n===== " << title << " =====" << endl;
}

// ----------------------------------------------------------------------------------
// Shared hierarchy for sections 1-3, 9-11
// ----------------------------------------------------------------------------------
class Shape {
  public:
    virtual void draw() const { cout << "  Shape::draw" << endl; }        // virtual: runtime choice
    void describe() const { cout << "  Shape::describe" << endl; }        // NOT virtual: compile-time choice
    virtual double area() const { return 0; }
    virtual ~Shape() = default;                                            // why: see section 5
};

class Circle : public Shape {
    double r;
  public:
    Circle(double r) : r(r) {}
    void draw() const override { cout << "  Circle::draw (r = " << r << ")" << endl; }
    // Same name as a NON-virtual base function: this HIDES Shape::describe, it does not override it.
    void describe() const { cout << "  Circle::describe" << endl; }
    double area() const override { return 3.14159 * r * r; }
};

class Rectangle : public Shape {
    double w, h;
  public:
    Rectangle(double w, double h) : w(w), h(h) {}
    void draw() const override { cout << "  Rectangle::draw (" << w << " x " << h << ")" << endl; }
    double area() const override { return w * h; }
};

// Section 3: a typo'd "override". Shape::draw is `const`, this one isn't, so the signatures
// differ and this is a brand-new function that merely hides Shape::draw. Calls through a
// Shape* still run Shape::draw -- a silent bug. (Compiling with -Wall at least warns:
// "'virtual void Shape::draw() const' was hidden by 'void Square::draw()'".)
class Square : public Shape {
  public:
    void draw() { cout << "  Square::draw" << endl; }
    // void draw() override { ... }   // with `override`, the compiler REJECTS this mistake:
    //                                // "marked 'override', but does not override"
};

// Section 3: calling the base version on purpose. `Circle::draw()` with the class name in
// front is an ordinary, non-virtual call -- that's how an override can reuse its parent's code.
class LabelledCircle final : public Circle {      // `final` class: nobody may inherit from it
  public:
    LabelledCircle(double r) : Circle(r) {}
    void draw() const override {
        Circle::draw();                              // explicitly run the parent's version
        cout << "  ...plus a label" << endl;
    }
};
// class BiggerLabelledCircle : public LabelledCircle {};   // error: LabelledCircle is final

// Section 2 helpers: three ways of handing a Shape to a function
void drawByPointer(const Shape* s)   { s->draw(); }
void drawByReference(const Shape& s) { s.draw(); }
void drawByValue(Shape s)            { s.draw(); }   // copies ONLY the Shape part of the argument

// ----------------------------------------------------------------------------------
// Section 4: abstract class
// ----------------------------------------------------------------------------------
class Animal {
  public:
    // `= 0` makes it PURE virtual: no body here, every concrete child must provide one.
    // A class with at least one pure virtual function is ABSTRACT -- you can't create one.
    virtual void speak() const = 0;
    virtual ~Animal() = default;

    // A normal (non-virtual) function can still call a virtual one, and that call dispatches
    // to the child's version. Fixed steps, customisable pieces ("template method" pattern).
    void introduce() const {
        cout << "  Hello, I say: ";
        speak();
    }
};

class Dog : public Animal {
  public:
    void speak() const override { cout << "Woof" << endl; }
};

class Cat : public Animal {
  public:
    void speak() const override { cout << "Meow" << endl; }
};

// ----------------------------------------------------------------------------------
// Section 5: virtual destructors
// ----------------------------------------------------------------------------------
class BaseNoVirtualDtor {
  public:
    ~BaseNoVirtualDtor() { cout << "  ~BaseNoVirtualDtor" << endl; }
};
class DerivedOfNonVirtual : public BaseNoVirtualDtor {
    vector<int> buffer = vector<int>(1000);
  public:
    ~DerivedOfNonVirtual() { cout << "  ~DerivedOfNonVirtual" << endl; }
};

class BaseVirtualDtor {
  public:
    virtual ~BaseVirtualDtor() { cout << "  ~BaseVirtualDtor" << endl; }
};
class DerivedOfVirtual : public BaseVirtualDtor {
    vector<int> buffer = vector<int>(1000);
  public:
    ~DerivedOfVirtual() override { cout << "  ~DerivedOfVirtual" << endl; }
};

// ----------------------------------------------------------------------------------
// Section 6: vtable / vptr
// ----------------------------------------------------------------------------------
class Plain {
    int x = 0;
  public:
    void f() {}
};
class WithVirtual {
    int x = 0;
  public:
    virtual void f() {}
};

// ----------------------------------------------------------------------------------
// Section 7: virtual calls inside constructors
// ----------------------------------------------------------------------------------
class Base7 {
  public:
    Base7() {
        cout << "  Base7 constructor calls whoAmI() -> ";
        whoAmI();
    }
    virtual void whoAmI() const { cout << "Base7" << endl; }
    virtual ~Base7() = default;
};
class Derived7 : public Base7 {
    string name = "Derived7";      // doesn't exist yet while Base7's constructor is running
  public:
    Derived7() {
        cout << "  Derived7 constructor calls whoAmI() -> ";
        whoAmI();
    }
    void whoAmI() const override { cout << name << endl; }
};

// ----------------------------------------------------------------------------------
// Section 8: default arguments
// ----------------------------------------------------------------------------------
class Printer {
  public:
    virtual void print(int copies = 1) const { cout << "  Printer printing " << copies << " copies" << endl; }
    virtual ~Printer() = default;
};
class ColorPrinter : public Printer {
  public:
    void print(int copies = 5) const override { cout << "  ColorPrinter printing " << copies << " copies" << endl; }
};

// ----------------------------------------------------------------------------------
// Section 10: overloading (compile time) vs virtual (runtime)
// ----------------------------------------------------------------------------------
void identify(const Shape&)  { cout << "  overload picked: identify(const Shape&)" << endl; }
void identify(const Circle&) { cout << "  overload picked: identify(const Circle&)" << endl; }


int main() {
    Circle circle(2);
    Rectangle rect(3, 4);

    // ------------------------------------------------------------------------------
    section("1. virtual vs non-virtual");
    // Same pointer, same object -- the only difference is whether the function is virtual.
    {
        Shape* s = &circle;            // static type Shape, dynamic type Circle
        cout << "  s->draw()     (virtual):" << endl;
        s->draw();                     // Circle::draw  -- looks at the OBJECT
        cout << "  s->describe() (non-virtual):" << endl;
        s->describe();                 // Shape::describe -- looks at the POINTER's type
        cout << "  circle.describe() (called directly on a Circle):" << endl;
        circle.describe();             // Circle::describe -- static type is Circle here
    }

    // ------------------------------------------------------------------------------
    section("2. pointer vs reference vs pass-by-value");
    // Pointers and references keep the whole object, so virtual calls still reach Circle.
    // Pass-by-value COPIES the object into a plain Shape: the Circle part is sliced off
    // ("object slicing"), and the copy really is just a Shape.
    drawByPointer(&circle);
    drawByReference(circle);
    drawByValue(circle);

    // ------------------------------------------------------------------------------
    section("3. override, final, and calling the base version");
    {
        Square sq;
        Shape* s = &sq;
        cout << "  Square's draw() lacks `const`, so it never overrode anything:" << endl;
        s->draw();                     // Shape::draw -- silent bug
        cout << "  calling it directly on a Square does find it:" << endl;
        sq.draw();                     // Square::draw

        LabelledCircle lc(1);
        Shape* t = &lc;
        cout << "  LabelledCircle::draw reuses Circle::draw explicitly:" << endl;
        t->draw();
    }

    // ------------------------------------------------------------------------------
    section("4. abstract classes / pure virtual functions");
    {
        // Animal a;                   // error: cannot declare an object of abstract type Animal
        Dog dog;
        Cat cat;
        const Animal* animals[] = {&dog, &cat};
        for (const Animal* a : animals)
            a->introduce();            // same introduce(), different speak()
    }

    // ------------------------------------------------------------------------------
    section("5. virtual destructors");
    // Deleting a derived object through a base pointer only works properly if the base
    // destructor is virtual.
    //
    //   BaseNoVirtualDtor* p = new DerivedOfNonVirtual();
    //   delete p;     // UNDEFINED BEHAVIOUR. Typically only ~BaseNoVirtualDtor runs, so
    //                 // ~DerivedOfNonVirtual never runs and its buffer leaks. (Not executed
    //                 // here, because undefined behaviour is not something to demo.)
    {
        cout << "  non-virtual base, destroyed through a DERIVED pointer (fine, both run):" << endl;
        DerivedOfNonVirtual* ok = new DerivedOfNonVirtual();
        delete ok;

        cout << "  virtual base, destroyed through a BASE pointer (fine, both run):" << endl;
        unique_ptr<BaseVirtualDtor> p = make_unique<DerivedOfVirtual>();
        p.reset();                     // ~DerivedOfVirtual, then ~BaseVirtualDtor
    }
    // Rule of thumb: if a class has any virtual function (or will be deleted through a base
    // pointer), give it a virtual destructor.

    // ------------------------------------------------------------------------------
    section("6. how it works: vtable and vptr");
    // Every class with virtual functions gets ONE vtable: a table of pointers to that class's
    // versions of each virtual function. Every OBJECT of such a class carries a hidden pointer
    // (the vptr) to its class's table. A virtual call = follow the object's vptr, look up the
    // function's slot, jump there. That's how the call "knows" the real type at runtime.
    //
    //   Circle object: [vptr]-----> Circle vtable: [ &Circle::draw | &Circle::area | &~Circle ]
    //   Rect object:   [vptr]-----> Rect vtable:   [ &Rect::draw   | &Rect::area   | &~Rect   ]
    //
    // The cost: one extra pointer per object, plus an indirect call that usually can't be inlined.
    cout << "  sizeof(Plain)       = " << sizeof(Plain) << " bytes  (just the int)" << endl;
    cout << "  sizeof(WithVirtual) = " << sizeof(WithVirtual)
         << " bytes  (the int + a hidden vptr + padding)" << endl;

    // ------------------------------------------------------------------------------
    section("7. virtual calls inside constructors");
    // Objects are built base-first. While Base7's constructor runs, the Derived7 part (and its
    // `name` member) doesn't exist yet, so C++ deliberately treats the object as a Base7: the
    // virtual call runs Base7::whoAmI, not the override. Same thing in destructors, in reverse.
    {
        Derived7 d;
    }

    // ------------------------------------------------------------------------------
    section("8. default arguments are NOT polymorphic");
    // The function BODY is picked at runtime (dynamic type), but the DEFAULT ARGUMENT is filled
    // in by the compiler from the static type. Mixing them gives a surprising combination.
    {
        ColorPrinter cp;
        Printer* p = &cp;
        cout << "  p->print() through a Printer*:" << endl;
        p->print();                    // ColorPrinter's body, but Printer's default (1)
        cout << "  cp.print() directly on a ColorPrinter:" << endl;
        cp.print();                    // ColorPrinter's body and default (5)
    }
    // Advice: never give an override a different default value than the base.

    // ------------------------------------------------------------------------------
    section("9. downcasting: dynamic_cast vs static_cast");
    // Upcasting (Circle* -> Shape*) is always safe and automatic.
    // Downcasting (Shape* -> Circle*) is only valid if the object REALLY is a Circle.
    //   dynamic_cast checks this at runtime: wrong type -> nullptr (or std::bad_cast for references).
    //                It only works on polymorphic classes (at least one virtual function).
    //   static_cast / C-style casts don't check: if the object isn't really a Circle, using the
    //                result is undefined behaviour.
    {
        Shape* shapes[] = {&circle, &rect};
        for (Shape* s : shapes) {
            if (Circle* c = dynamic_cast<Circle*>(s)) {
                cout << "  dynamic_cast succeeded, it's a Circle -> can now call Circle-only code:" << endl;
                c->describe();
            } else {
                cout << "  dynamic_cast returned nullptr: not a Circle" << endl;
            }
        }
        // Circle* bad = static_cast<Circle*>(shapes[1]);   // compiles, but shapes[1] is a
        // bad->describe();                                // Rectangle -> undefined behaviour
    }

    // ------------------------------------------------------------------------------
    section("10. compile-time vs runtime polymorphism");
    // Compile-time (static) polymorphism: function overloading, operator overloading, templates.
    // The compiler picks the function from the STATIC types. Runtime polymorphism: virtual
    // functions, picked from the DYNAMIC type. Same reference, two different answers:
    {
        Shape& ref = circle;
        identify(ref);                 // Shape& overload -- overloading only sees "Shape&"
        ref.draw();                    // Circle::draw    -- virtual dispatch sees the Circle
    }
    //                    compile-time                          runtime
    //   mechanism        overloading, templates, operators     virtual functions + base ptr/ref
    //   decided by       static type (what the code says)      dynamic type (what the object is)
    //   decided when     while compiling                       while running
    //   cost             none at runtime, can be inlined       vptr per object + indirect call
    //   extending        types must be known when compiling    new subclasses work with old code

    // ------------------------------------------------------------------------------
    section("11. the payoff: one loop, many types");
    // Code written against Shape works with every Shape subclass -- including ones written
    // later -- without being changed or recompiled. That's what runtime polymorphism buys.
    {
        vector<unique_ptr<Shape>> shapes;
        shapes.push_back(make_unique<Circle>(1));
        shapes.push_back(make_unique<Rectangle>(2, 5));
        shapes.push_back(make_unique<LabelledCircle>(3));

        double total = 0;
        for (const auto& s : shapes) {
            s->draw();
            total += s->area();
        }
        cout << "  total area = " << total << endl;
    }   // unique_ptr deletes each shape through a Shape* -- safe because ~Shape is virtual

    return 0;
}
