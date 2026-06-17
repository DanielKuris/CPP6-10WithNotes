#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Animal.hpp"
#include "Mammal.hpp"
#include "Bird.hpp"
#include "Reptile.hpp"
#include "Zoo.hpp"

using namespace zoo;

// ---------------- BASIC CREATION + COUNTERS ----------------

TEST_CASE("1 - Animal counter increases and decreases correctly") {
    int before = Animal::getAnimalCount();
    {
        Mammal m("A", 2, "Lion", false);
        CHECK(Animal::getAnimalCount() == before + 1);
    }
    CHECK(Animal::getAnimalCount() == before);
}

TEST_CASE("2 - Mammal counter tracks instances") {
    int before = Mammal::getMammalCount();
    Mammal a("M1", 1, "Cat", true);
    Mammal b("M2", 2, "Dog", false);

    CHECK(Mammal::getMammalCount() == before + 2);
}

TEST_CASE("3 - Bird counter tracks instances") {
    int before = Bird::getBirdCount();
    Bird b1("B1", 3, "Eagle", true, 2.0);
    Bird b2("B2", 4, "Penguin", false, 0.5);

    CHECK(Bird::getBirdCount() == before + 2);
}

TEST_CASE("4 - Reptile counter tracks instances") {
    int before = Reptile::getReptileCount();
    Reptile r1("R1", 5, "Snake", true, 100);
    CHECK(Reptile::getReptileCount() == before + 1);
}

// ---------------- POLYMORPHISM + CLONE ----------------

TEST_CASE("5 - Clone creates independent object") {
    Mammal m("Leo", 5, "Lion", false);

    Animal* copy = m.clone();

    CHECK(copy->getName() == "Leo");
    CHECK(copy->makeSound() == "Roar!");

    delete copy;
}

TEST_CASE("6 - Clone preserves dynamic type (Bird)") {
    Bird b("Sky", 2, "Eagle", true, 1.5);
    Animal* a = b.clone();

    CHECK(a->getAnimalType() == "Bird");
    CHECK(a->makeSound() == "Tweet tweet!");

    delete a;
}

TEST_CASE("7 - Clone preserves Reptile behavior") {
    Reptile r("Snake", 3, "Cobra", true, 120);
    Animal* a = r.clone();

    CHECK(a->getDiet() == "Rodents and eggs");

    delete a;
}

// ---------------- EXCEPTIONS ----------------

TEST_CASE("8 - Negative age throws in constructor") {
    CHECK_THROWS_AS(Mammal("X", -1, "Cat", true), std::invalid_argument);
}

TEST_CASE("9 - setAge throws on invalid input") {
    Mammal m("X", 2, "Cat", true);
    CHECK_THROWS_AS(m.setAge(-10), std::invalid_argument);
}

TEST_CASE("10 - invalid Bird wingspan throws") {
    CHECK_THROWS_AS(Bird("B", 1, "Eagle", true, 0), std::invalid_argument);
}

// ---------------- ZOO BASICS ----------------

TEST_CASE("11 - Zoo add and count works") {
    Zoo z("Test");
    Mammal m("A", 1, "Cat", true);

    z.addAnimal(m);

    CHECK(z.getCount() == 1);
}

TEST_CASE("12 - Zoo resize triggers correctly") {
    Zoo z("Resize", 1);

    Mammal m1("A", 1, "Cat", true);
    Mammal m2("B", 2, "Dog", true);

    z.addAnimal(m1);
    z.addAnimal(m2);

    CHECK(z.getCapacity() >= 2);
    CHECK(z.getCount() == 2);
}

// ---------------- FIND / REMOVE ----------------

TEST_CASE("13 - findAnimal returns correct object") {
    Zoo z("Find");

    Bird b("Sky", 2, "Eagle", true, 1.0);
    z.addAnimal(b);

    Animal* found = z.findAnimal("Sky");

    CHECK(found != nullptr);
    CHECK(found->getSpecies() == "Eagle");
}

TEST_CASE("14 - findAnimal returns null if missing") {
    Zoo z("Find");

    CHECK(z.findAnimal("Ghost") == nullptr);
}

TEST_CASE("15 - removeAnimal shifts correctly") {
    Zoo z("Remove");

    Mammal a("A", 1, "Cat", true);
    Mammal b("B", 2, "Dog", true);

    z.addAnimal(a);
    z.addAnimal(b);

    z.removeAnimal(0);

    CHECK(z.getAnimal(0).getName() == "B");
}

// ---------------- EDGE CASES ----------------

TEST_CASE("16 - removing invalid index throws") {
    Zoo z("Edge");

    CHECK_THROWS_AS(z.removeAnimal(99), std::out_of_range);
}

TEST_CASE("17 - getAnimal invalid index throws") {
    Zoo z("Edge");

    CHECK_THROWS_AS(z.getAnimal(0), std::out_of_range);
}

// ---------------- POLYMORPHIC BEHAVIOR ----------------

TEST_CASE("18 - polymorphic sound dispatch") {
    Mammal m("Leo", 5, "Lion", false);
    Bird b("Sky", 2, "Eagle", true, 1.0);
    Reptile r("Snake", 3, "Cobra", true, 100);

    Animal* a1 = &m;
    Animal* a2 = &b;
    Animal* a3 = &r;

    CHECK(a1->makeSound() == "Roar!");
    CHECK(a2->makeSound() == "Tweet tweet!");
    CHECK(a3->makeSound() == "Hisss!");
}

// ---------------- DESCRIPTION ----------------

TEST_CASE("19 - getDescription check") {
    Mammal m("Leo", 5, "Lion", false);

    std::string desc = m.getDescription();

    CHECK(desc.find("Leo") != std::string::npos);
    CHECK(desc.find("Mammal") != std::string::npos);
}

// ---------------- ZOO STATISTICS (SELF ADDITIONS) ----------------

TEST_CASE("20 - Zoo statistics function runs") {
    Zoo::printZooStatistics();
    CHECK(true); // just ensures no crash
}

// ---------------- EXTRA EDGE CASE ----------------

TEST_CASE("21 - multiple zoos increase counter") {
    int before = Zoo::getTotalZoosCreated();

    Zoo a("A");
    Zoo b("B");

    CHECK(Zoo::getTotalZoosCreated() == before + 2);
}