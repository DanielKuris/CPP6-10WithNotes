#include "Mammal.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;
namespace zoo {

// static init
int Mammal::mammalCount = 0;

// Constructor
Mammal::Mammal(const string& name, int age, const string& species,
               bool isDomesticated, int numberOfLegs)
    : Animal(name, age, species),
      isDomesticated(isDomesticated),
      numberOfLegs(numberOfLegs)
{
    if (numberOfLegs < 0)
        throw invalid_argument("Number of legs cannot be negative");

    mammalCount++;

    cout << species << " Animal constructed: " << name << endl;
    cout << "Mammal constructed: " << name << endl;
}

// Copy constructor
Mammal::Mammal(const Mammal& other)
    : Animal(other),
      isDomesticated(other.isDomesticated),
      numberOfLegs(other.numberOfLegs)
{
    mammalCount++;

    cout << species << " Animal copy-constructed: " << name << endl;
    cout << "Mammal copy-constructed: " << name << endl;
}

// Destructor
Mammal::~Mammal() {
    mammalCount--;

    cout << "Mammal destructed: " << name << endl;
}

// Setters Outline
void Mammal::setNumberOfLegs(int legs) {
    if (legs < 0)
        throw invalid_argument("Number of legs cannot be negative");  
    numberOfLegs = legs;
}

// Clone method
Animal* Mammal::clone() const {
    return new Mammal(*this);
}

// ---- Overrides ----

string Mammal::makeSound() const {
    return isDomesticated ? "Purr..." : "Roar!";
}

string Mammal::getAnimalType() const {
    return "Mammal";
}

string Mammal::getDiet() const {
    return isDomesticated ? "Meat and plants" : "Meat";
}

} // namespace zoo