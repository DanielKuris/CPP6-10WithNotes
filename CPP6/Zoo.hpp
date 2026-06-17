#ifndef ZOO_HPP
#define ZOO_HPP

#include <string>
#include "Animal.hpp"
#include "Mammal.hpp"
#include "Bird.hpp"
#include "Reptile.hpp"

namespace zoo {

class Zoo {
private:
    std::string zooName;

    Animal** animals;
    int capacity;
    int count;

    static int totalZoosCreated;
    static int totalAnimalsInAllZoos;

    static const int INITIAL_CAPACITY = 4;

    void resize();

public:
    // Constructors
    Zoo(const std::string& name = "Unnamed Zoo", int capacity = INITIAL_CAPACITY);

    // Rule of 3 (important for dynamic memory)
    Zoo(const Zoo& other);
    Zoo& operator=(const Zoo& other);

    ~Zoo();

    // Getters Inline
    std::string getZooName() const{
        return zooName;
    }
    int getCapacity() const{
        return capacity;
    }
    int getCount() const{
        return count;
    }

    bool isEmpty() const{
        return count == 0;
    }

    // Setters Inline
    void setZooName(const std::string& name){
        zooName = name;
    }

    // Core functionality
    void addAnimal(const Animal& animal);
    void removeAnimal(int index);

    Animal* findAnimal(const std::string& name);
    const Animal& getAnimal(int index) const;

    void printAllAnimals() const;
    void makeAllSounds() const;

    // Static Outline
    static int getTotalZoosCreated();
    
    // Self made functions
    static int getTotalAnimalsInAllZoos();
    static void printZooStatistics();

    // Static Inline
    static int getInitialCapacity() {
        return INITIAL_CAPACITY;
    }
    static int getTotalAnimals() {
        return totalAnimalsInAllZoos;
    }
    static void incrementTotalAnimals() {
        totalAnimalsInAllZoos++;
    }
    static void decrementTotalAnimals() {
        totalAnimalsInAllZoos--;
    }
};

} // namespace zoo

#endif