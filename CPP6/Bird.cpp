#include "Bird.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;
namespace zoo {

// static init
int Bird::birdCount = 0;

// Constructor
Bird::Bird(const string& name, int age, const string& species,
           bool canFly, double wingspanMeters)
    : Animal(name, age, species),
      canFly(canFly),
      wingspanMeters(wingspanMeters)
{
    if (wingspanMeters <= 0)
        throw invalid_argument("Wingspan must be positive");

    birdCount++;

    cout << species << " Animal constructed: " << name << endl;
    cout << "Bird constructed: " << name << endl;
}

// Copy constructor
Bird::Bird(const Bird& other)
    : Animal(other),
      canFly(other.canFly),
      wingspanMeters(other.wingspanMeters)
{
    birdCount++;

    cout << species << " Animal copy-constructed: " << name << endl;
    cout << "Bird copy-constructed: " << name << endl;
}

// Destructor
Bird::~Bird() {
    birdCount--;
    cout << "Bird destructed: " << name << endl;
}

// ---- Setters ----

void Bird::setWingspanMeters(double wingspan) {
    if (wingspan <= 0)
        throw invalid_argument("Wingspan must be positive");
    wingspanMeters = wingspan;
}

// Clone method
Animal* Bird::clone() const {
    return new Bird(*this);
}

// ---- Overrides ----

string Bird::makeSound() const {
    return canFly ? "Tweet tweet!" : "Squawk!";
}

string Bird::getAnimalType() const {
    return "Bird";
}

string Bird::getDiet() const {
    return "Seeds and insects";
}

} // namespace zoo