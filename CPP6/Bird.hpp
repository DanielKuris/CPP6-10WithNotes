#ifndef BIRD_HPP
#define BIRD_HPP

#include "Animal.hpp"

namespace zoo {

class Bird : public Animal {
private:
    bool canFly;
    double wingspanMeters;

    static int birdCount;

public:
    // Constructors
    Bird(const std::string& name, int age, const std::string& species,
         bool canFly, double wingspanMeters);
    Bird(const Bird& other);

    // Destructor
    ~Bird();

    // Getters Inline
    bool getCanFly() const{
        return canFly;
    }
    double getWingspanMeters() const{
        return wingspanMeters;
    }

    // Setters Inline
    void setCanFly(bool value){
        canFly = value;
    }

    // Setters Outline
    void setWingspanMeters(double wingspan);

    // Static method Inline
    static int getBirdCount(){
        return birdCount;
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