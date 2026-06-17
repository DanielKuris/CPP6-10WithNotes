#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Container.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "Algorithms.hpp"

#include <string>

using namespace containers;

// ==================== CONTAINER EDGE + SAFETY TESTS ====================

TEST_CASE(" Container self-assignment") {
    Container<int> c;
    for (int i = 0; i < 10; i++) c.add(i);

    c = c; // self assignment

    CHECK(c.getCount() == 10);
    CHECK(c.get(5) == 5);
}

TEST_CASE(" Container remove until empty stability") {
    Container<int> c;
    c.add(1);
    c.add(2);
    c.add(3);

    c.removeAt(0);
    c.removeAt(0);
    c.removeAt(0);

    CHECK(c.isEmpty());
}

TEST_CASE(" Container remove on last element repeatedly") {
    Container<int> c;
    c.add(42);

    c.removeAt(0);
    CHECK(c.isEmpty());

    CHECK_THROWS_AS(c.removeAt(0), std::out_of_range);
}

TEST_CASE(" Container alternating add/remove correctness") {
    Container<int> c;
    c.add(1);
    c.add(2);
    c.removeAt(0);
    c.add(3);

    CHECK(c.get(0) == 2);
    CHECK(c.get(1) == 3);
}

TEST_CASE(" Container exception boundaries") {
    Container<int> c;

    CHECK_THROWS_AS(c.get(0), std::out_of_range);
    CHECK_THROWS_AS(c.removeAt(0), std::out_of_range);
}

// ==================== ITERATOR EDGE CASES ====================

TEST_CASE(" Iterator stability after modification") {
    Container<int> c;
    c.add(1);
    c.add(2);
    c.add(3);

    auto it = c.begin();
    ++it;

    c.add(4); // resize 

    CHECK(*it == 2);
}

TEST_CASE(" Iterator inequality correctness") {
    Container<int> c;
    c.add(1);
    c.add(2);

    auto it1 = c.begin();
    auto it2 = c.begin();

    ++it2;

    CHECK(it1 != it2);
}

TEST_CASE(" Range loop sum verification after mutation") {
    Container<int> c;
    c.add(1);
    c.add(2);
    c.add(3);

    int sum = 0;
    for (auto& x : c) x += 1;

    for (const auto& x : c) sum += x;

    CHECK(sum == 9); // (2 + 3 + 4)
}

// ==================== STACK EDGE CASES ====================

TEST_CASE(" Stack top mutation consistency") {
    Stack<int> s;
    s.push(10);
    s.top() = 99;

    CHECK(s.pop() == 99);
}

TEST_CASE(" Stack alternating empty-full cycles") {
    Stack<int> s;

    for (int i = 0; i < 5; i++) {
        s.push(i);
        s.pop();
    }

    CHECK(s.isEmpty());
}

TEST_CASE(" Stack underflow repeated exceptions") {
    Stack<int> s;

    for (int i = 0; i < 3; i++) {
        CHECK_THROWS_AS(s.pop(), std::underflow_error);
    }
}

// ==================== QUEUE EDGE CASES ====================

TEST_CASE(" Queue partial drain stability") {
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    q.dequeue();
    q.enqueue(4);

    CHECK(q.front() == 2);
    CHECK(q.back() == 4);
}

TEST_CASE(" Queue full cycle correctness") {
    Queue<int> q;

    for (int i = 0; i < 5; i++) q.enqueue(i);

    for (int i = 0; i < 3; i++) q.dequeue();

    q.enqueue(99);

    CHECK(q.front() == 3);
    CHECK(q.back() == 99);
}

TEST_CASE(" Queue underflow safety loop") {
    Queue<int> q;

    CHECK_THROWS_AS(q.front(), std::underflow_error);
    CHECK_THROWS_AS(q.back(), std::underflow_error);
    CHECK_THROWS_AS(q.dequeue(), std::underflow_error);
}

// ==================== ALGORITHMS EDGE BEHAVIOR ====================

TEST_CASE(" find after structural mutation") {
    Container<int> c;
    c.add(1);
    c.add(2);
    c.add(3);

    c.removeAt(1);

    CHECK(find(c, 3) == 1);
}

TEST_CASE(" count after repeated insert/remove cycles") {
    Container<int> c;

    for (int i = 0; i < 3; i++) {
        c.add(7);
        c.add(7);
        c.removeAt(0);
    }

    CHECK(count(c, 7) == 3);
}

TEST_CASE(" transform preserves size invariants") {
    Container<int> c;
    c.add(1);
    c.add(2);

    transform(c, [](int& x) { x *= x; });

    CHECK(c.getCount() == 2);
    CHECK(c.get(0) == 1);
    CHECK(c.get(1) == 4);
}

TEST_CASE(" filter emptiness correctness") {
    Container<int> c;
    c.add(1);
    c.add(3);
    c.add(5);

    auto res = filter(c, [](int x) { return x % 2 == 0; });

    CHECK(res.isEmpty());
}

// ==================== REVERSE EDGE CASES ====================

TEST_CASE(" reverse preserves single element identity") {
    Container<int> c;
    c.add(999);

    reverse(c);

    CHECK(c.get(0) == 999);
}

TEST_CASE(" reverse large even/odd robustness") {
    Container<int> c;
    for (int i = 0; i < 7; i++) c.add(i);

    reverse(c);

    CHECK(c.get(0) == 6);
    CHECK(c.get(6) == 0);
}

// ==================== TYPE FLEXIBILITY TESTS ====================

TEST_CASE(" string algorithm ") {
    Container<std::string> c;
    c.add("x");
    c.add("yy");
    c.add("zzz");

    transform(c, [](std::string& s) { s += "!"; });

    CHECK(c.get(2) == "zzz!");
}

TEST_CASE(" mixed comparison correctness (strings)") {
    Container<std::string> c;
    c.add("apple");
    c.add("banana");

    CHECK(max(c) == "banana");
    CHECK(min(c) == "apple");
}