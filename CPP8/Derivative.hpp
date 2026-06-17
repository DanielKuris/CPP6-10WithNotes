#pragma once

#include <string>

// Note: This class provides template meta-programming logic
// to compute derivatives of simple mathematical expressions at compile time.

namespace metaengine {

// ================= EXPRESSIONS =================
template<int N>
// The Const struct represents a constant value in an expression.
struct Const {
    static constexpr int eval(int) {
        return N;
    }

    static std::string toString() {
        return std::to_string(N);
    }
};
// The Var struct represents a variable (x) in an expression.
struct Var {
    static constexpr int eval(int x) {
        return x;
    }

    static std::string toString() {
        return "x";
    }
};

template<typename L, typename R>
// The Add struct represents the addition of two expressions.
struct Add {
    static constexpr int eval(int x) {
        return L::eval(x) + R::eval(x);
    }

    static std::string toString() {
        return "(" + L::toString() + " + " + R::toString() + ")";
    }
};

template<typename L, typename R>
// The Mul struct represents the multiplication of two expressions. 
struct Mul {
    static constexpr int eval(int x) {
        return L::eval(x) * R::eval(x);
    }

    static std::string toString() {
        return "(" + L::toString() + " * " + R::toString() + ")";
    }
};

template<typename Base, int Exp>
// The Power struct represents the exponentiation of an expression to a constant power.
struct Power {
    static constexpr int eval(int x) {
        int result = 1;
        for (int i = 0; i < Exp; ++i) {
            result *= Base::eval(x);
        }
        return result;
    }

    static std::string toString() {
        return "(" + Base::toString() + "^" + std::to_string(Exp) + ")";
    }
};

// ================= DERIVATIVE META-LOGIC =================

template<typename T>
struct Derive;

// d/dx(const) = 0
template<int N>
struct Derive<Const<N>> {
    using type = Const<0>;
};

// d/dx(x) = 1
template<>
struct Derive<Var> {
    using type = Const<1>;
};

// d/dx(f + g) = f' + g'
template<typename L, typename R>
struct Derive<Add<L, R>> {
    using type = Add<typename Derive<L>::type, typename Derive<R>::type>;
};

// d/dx(f * g) = f'g + f g'
template<typename L, typename R>
struct Derive<Mul<L, R>> {
    using type =
        Add<
            Mul<typename Derive<L>::type, R>,
            Mul<L, typename Derive<R>::type>
        >;
};

} // namespace metaengine