#pragma once

// Note: constexpr is used for functions and constants that can be evaluated at compile time

namespace metaengine {

    
// ================= CONSTANTS =================
constexpr double PI = 3.14159265358979323846;
constexpr double GRAVITY = 9.80665;
constexpr double SPEED_OF_LIGHT = 299792458.0;

// ================= Core Methods =================
constexpr double power(double base, int exp) {
    double result = 1.0;

    for (int i = 0; i < exp; ++i) {
        result *= base;
    }

    return result;
}

constexpr double absVal(double x) {
    return (x < 0) ? -x : x;
}

// ================= TEMPERATURE =================
constexpr double celsiusToFahrenheit(double c) {
    return (c * 9.0 / 5.0) + 32.0;
}

constexpr double fahrenheitToCelsius(double f) {
    return (f - 32.0) * 5.0 / 9.0;
}

// ================= DISTANCE =================
constexpr double kmToMiles(double km) {
    return km * 0.621371;
}

constexpr double milesToKm(double miles) {
    return miles * 1.60934;
}

// ================= ANGLES =================
constexpr double degreesToRadians(double deg) {
    return deg * PI / 180.0;
}

constexpr double radiansToDegrees(double rad) {
    return rad * 180.0 / PI;
}

// ================= PHYSICS =================
constexpr double kineticEnergy(double m, double v) {
    return 0.5 * m * power(v, 2);
}

constexpr double potentialEnergy(double m, double h) {
    return m * GRAVITY * h;
}

constexpr double massEnergy(double m) {
    return m * power(SPEED_OF_LIGHT, 2);
}

constexpr double freeFallDistance(double t) {
    return 0.5 * GRAVITY * power(t, 2);
}

} // namespace metaengine