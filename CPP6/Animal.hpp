#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include <string>

namespace zoo {

class Animal {
protected:
    std::string name;
    int age;
    std::string species;

    static int animalCount;

public:
    // Constructors
    Animal(const std::string& name, int age, const std::string& species);
    Animal(const Animal& other);

    // Virtual destructor
    virtual ~Animal();

    // Getters Inline
    std::string getName() const{
        return name;
    }
    int getAge() const{
        return age;
    }
    std::string getSpecies() const{
        return species;
    }

    // Setters Inline
    void setName(const std::string& name){
        this->name = name;
    }

    // Setters Outline
    void setAge(int age);

    // Static Inline 
    static int getAnimalCount(){
        return animalCount;
    }

    // Pure virtual functions
    virtual std::string makeSound() const = 0;
    virtual std::string getAnimalType() const = 0;
    virtual std::string getDiet() const = 0;
    virtual Animal* clone() const = 0;

    // Concrete method Outline
    std::string getDescription() const;
};

} // namespace zoo

#endif // ANIMAL_HPP