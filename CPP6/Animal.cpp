#include "Animal.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;
namespace zoo {

// Static variable
int Animal::animalCount = 0;

// Constructor
Animal::Animal(const string& name, int age, const string& species)
    : name(name)
    , age(age)
    , species(species)
{
    if (age < 0)
        throw invalid_argument("Age cannot be negative");

    animalCount++;
    cout << species << " Animal constructed: " << name << endl;
}

// Copy constructor
Animal::Animal(const Animal& other)
    : name(other.name)
    , age(other.age)
    , species(other.species)
{
    animalCount++;
    cout << species << " Animal copy-constructed: " << name << endl;
}

// Destructor
Animal::~Animal() {
    animalCount--;
    cout << species << " Animal destructed: " << name << endl;
}

// Setters Outline
void Animal::setAge(int age) {
    if (age < 0)
        throw invalid_argument("Age cannot be negative");
    this->age = age;
}

// Description
string Animal::getDescription() const{
    return "[" + getAnimalType() + "] " + name +
           " (" + species + "), Age: " + to_string(age) +
           ", Sound: " + makeSound() +
           ", Diet: " + getDiet();
}

} // namespace zoo