#include "Reptile.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;
namespace zoo {

// static init
int Reptile::reptileCount = 0;

// Constructor
Reptile::Reptile(const string& name, int age, const string& species,
                 bool isVenomous, double bodyLengthCm)
    : Animal(name, age, species),
      isVenomous(isVenomous),
      bodyLengthCm(bodyLengthCm)
{
    if (bodyLengthCm <= 0)
        throw invalid_argument("Body length must be positive");

    reptileCount++;

    cout << species << " Animal constructed: " << name << endl;
    cout << "Reptile constructed: " << name << endl;
}

// Copy constructor
Reptile::Reptile(const Reptile& other)
    : Animal(other),
      isVenomous(other.isVenomous),
      bodyLengthCm(other.bodyLengthCm)
{
    reptileCount++;

    cout << species << " Animal copy-constructed: " << name << endl;
    cout << "Reptile copy-constructed: " << name << endl;
}

// Destructor
Reptile::~Reptile() {
    reptileCount--;
    cout << "Reptile destructed: " << name << endl;
}

// ---- Setters ----

void Reptile::setVenomous(bool value) {
    isVenomous = value;
}

void Reptile::setBodyLengthCm(double length) {
    if (length <= 0)
        throw invalid_argument("Body length must be positive");
    bodyLengthCm = length;
}

// Clone method
Animal* Reptile::clone() const {
    return new Reptile(*this);
}

// ---- Overrides ----

string Reptile::makeSound() const {
    return isVenomous ? "Hisss!" : "...";
}

string Reptile::getAnimalType() const {
    return "Reptile";
}

string Reptile::getDiet() const {
    return isVenomous ? "Rodents and eggs" : "Insects and plants";
}

} // namespace zoo