#include "Zoo.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;
namespace zoo {

// static init
int Zoo::totalZoosCreated = 0;
int Zoo::totalAnimalsInAllZoos = 0;

// ---------- Constructor ----------
Zoo::Zoo(const string& name, int capacity)
    : zooName(name)
    , capacity(capacity)
    , count(0)
{
    if (capacity <= 0)
        throw invalid_argument("Capacity must be positive");

    animals = new Animal*[size_t(capacity)];
    totalZoosCreated++;
}

// ---------- Copy Constructor ----------
Zoo::Zoo(const Zoo& other)
    : zooName(other.zooName),
      capacity(other.capacity),
      count(other.count)
{
    animals = new Animal*[size_t(capacity)];

    for (int i = 0; i < count; i++) {
        animals[i] = other.animals[i]->clone(); 
    }

    totalZoosCreated++;
}

// ---------- Assignment Operator ----------
Zoo& Zoo::operator=(const Zoo& other) {
    if (this == &other)
        return *this;

    // delete old data
    for (int i = 0; i < count; i++) {
        delete animals[i];
    }
    delete[] animals;

    // copy new data
    zooName = other.zooName;
    capacity = other.capacity;
    count = other.count;

    animals = new Animal*[size_t(capacity)];

    for (int i = 0; i < count; i++) {
        animals[i] = other.animals[i]->clone();
    }

    return *this;
}

// ---------- Destructor ----------
Zoo::~Zoo() {
    for (int i = 0; i < count; i++) {
        delete animals[i];
    }
    delete[] animals;
}

// ---------- Resize ----------
void Zoo::resize() {
    capacity *= 2;

    Animal** newArr = new Animal*[size_t(capacity)];

    for (int i = 0; i < count; i++) {
        newArr[i] = animals[i];
    }

    delete[] animals;
    animals = newArr;
}

// ---------- Add Animal ----------
void Zoo::addAnimal(const Animal& animal) {
    if (count == capacity)
        resize();

    animals[count++] = animal.clone(); 
    Zoo::incrementTotalAnimals();
}

// ---------- Remove Animal ----------
void Zoo::removeAnimal(int index) {
    if (index < 0 || index >= count)
        throw out_of_range("Invalid index");

    delete animals[index];

    for (int i = index; i < count - 1; i++) {
        animals[i] = animals[i + 1];
    }

    count--;
    Zoo::decrementTotalAnimals();
}

// ---------- Find ----------
Animal* Zoo::findAnimal(const string& name) {
    for (int i = 0; i < count; i++) {
        if (animals[i]->getName() == name)
            return animals[i];
    }
    return nullptr;
}

// ---------- Get ----------
const Animal& Zoo::getAnimal(int index) const {
    if (index < 0 || index >= count)
        throw out_of_range("Invalid index");

    return *animals[index];
}

// ---------- Print ----------
void Zoo::printAllAnimals() const {
    cout << "=== " << zooName << " ===\n";

    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << animals[i]->getDescription() << "\n";
    }
}

// ---------- Sounds ----------
void Zoo::makeAllSounds() const {
    for (int i = 0; i < count; i++) {
        cout << animals[i]->getName()
                  << " says: "
                  << animals[i]->makeSound()
                  << endl;
    }
}

// ---------- Static ----------
int Zoo::getTotalZoosCreated() {
    return totalZoosCreated;
}

// ---------- Extra functions ----------
int Zoo::getTotalAnimalsInAllZoos() {
    return totalAnimalsInAllZoos;
}

void Zoo::printZooStatistics() {
    cout << "Zoos created: " << totalZoosCreated << endl;
    cout << "Animals alive: " << totalAnimalsInAllZoos << endl;
    cout << "Total Mammals: " << Mammal::getMammalCount() << endl;
    cout << "Total Birds: " << Bird::getBirdCount() << endl;
    cout << "Total Reptiles: " << Reptile::getReptileCount() << endl;
}

} // namespace zoo