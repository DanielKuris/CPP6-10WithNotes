#ifndef MAMMAL_HPP
#define MAMMAL_HPP

#include "Animal.hpp"

namespace zoo {

class Mammal : public Animal {
private:
    bool isDomesticated;
    int numberOfLegs;

    static int mammalCount;
    static const int DEFAULT_LEGS = 4;

public:
    // Constructors
    Mammal(const std::string& name, int age, const std::string& species,
           bool isDomesticated, int numberOfLegs = DEFAULT_LEGS);
    Mammal(const Mammal& other);

    // Destructor
    ~Mammal();

    // Getters Inline
    bool getIsDomesticated() const{
        return isDomesticated;
    }
    int getNumberOfLegs() const{
        return numberOfLegs;
    }

    // Setters Inline
    void setDomesticated(bool value){
        isDomesticated = value;
    }

    // Setters Outline
    void setNumberOfLegs(int legs);

    // Static Inline
    static int getMammalCount(){
        return mammalCount;
    }
    static int getDefaultLegs(){
        return DEFAULT_LEGS;
    }

    // Clone method
    Animal* clone() const override;

    // Overrides
    std::string makeSound() const override;
    std::string getAnimalType() const override;
    std::string getDiet() const override;
};

} // namespace zoo

#endif