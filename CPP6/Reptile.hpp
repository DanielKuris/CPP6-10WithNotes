#ifndef REPTILE_HPP
#define REPTILE_HPP

#include "Animal.hpp"

namespace zoo {

class Reptile : public Animal {
private:
    bool isVenomous;
    double bodyLengthCm;

    static int reptileCount;

public:
    // Constructors
    Reptile(const std::string& name, int age, const std::string& species,
            bool isVenomous, double bodyLengthCm);
    Reptile(const Reptile& other);

    // Destructor
    ~Reptile();

    // Getters Inline
    bool getIsVenomous() const {
        return isVenomous;
    }

    double getBodyLengthCm() const {
        return bodyLengthCm;
    }

    // Setters
    void setVenomous(bool value);
    void setBodyLengthCm(double length);

    // Static
    static int getReptileCount() {
        return reptileCount;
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