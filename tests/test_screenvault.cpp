#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "../src/Exceptions.h"
#include "../src/Monitor.h"
#include "../src/TVSet.h"

namespace {

template <typename ExceptionType, typename Func>
void assertThrows(Func&& func, const std::string& testName) {
    bool caught = false;
    try {
        func();
    } catch (const ExceptionType&) {
        caught = true;
    } catch (...) {
        assert(false && "Wrong exception type thrown");
    }
    if (!caught) {
        std::cerr << "[FAIL] Expected exception not thrown: " << testName << "\n";
        assert(false);
    }
    std::cout << "[PASS] " << testName << "\n";
}

void testMonitorConstructor() {
    Monitor m("Dell U2723QE", 60, 35, 500);
    assert(m.getModel() == "Dell U2723QE");
    assert(m.getWidth() == 60);
    assert(m.getHeight() == 35);
    assert(m.getPrice() == 500);
    assert(static_cast<int>(m) == 2100);
    std::cout << "[PASS] Monitor constructor & getters\n";
}

void testTVSetConstructorAndInheritance() {
    TVSet tv("Sony Bravia", 120, 70, 1100, 2160);
    assert(tv.getModel() == "Sony Bravia");
    assert(tv.getWidth() == 120);
    assert(tv.getHeight() == 70);
    assert(tv.getPrice() == 1100);
    assert(tv.getVerticalResolution() == 2160);

    // Inheritance check: TVSet can be referenced as Monitor
    const Monitor& baseRef = tv;
    assert(static_cast<int>(baseRef) == 8400);
    std::cout << "[PASS] TVSet constructor & inheritance\n";
}

void testExceptions() {
    assertThrows<InvalidModelNameException>([] {
        Monitor m("", 50, 30, 200);
    }, "Empty model name throws InvalidModelNameException");

    assertThrows<InvalidDimensionException>([] {
        Monitor m("Test", -10, 30, 200);
    }, "Negative width throws InvalidDimensionException");

    assertThrows<InvalidDimensionException>([] {
        Monitor m("Test", 50, -5, 200);
    }, "Negative height throws InvalidDimensionException");

    assertThrows<InvalidPriceException>([] {
        Monitor m("Test", 50, 30, -100);
    }, "Negative price throws InvalidPriceException");

    assertThrows<InvalidDimensionException>([] {
        TVSet tv("Test TV", 100, 60, 800, -1080);
    }, "Negative TV resolution throws InvalidDimensionException");
}

void testOperators() {
    Monitor a("Model A", 50, 30, 300);
    Monitor b("Model B", 60, 40, 500);

    assert(a < b);
    assert(b > a);

    a += 100;
    assert(a.getPrice() == 400);

    a -= 150;
    assert(a.getPrice() == 250);

    const std::string text = static_cast<std::string>(a);
    assert(text.find("Model A") != std::string::npos);
    assert(text.find("$250") != std::string::npos);

    assertThrows<InvalidPriceException>([&] {
        a += -10;
    }, "Negative extra in operator+= throws InvalidPriceException");

    assertThrows<InvalidPriceException>([&] {
        a -= -10;
    }, "Negative extra in operator-= throws InvalidPriceException");

    assertThrows<InvalidPriceException>([&] {
        a -= 9999;
    }, "Discount below zero in operator-= throws InvalidPriceException");

    std::cout << "[PASS] Operator overloading\n";
}

void testOverflowProtection() {
    assertThrows<std::overflow_error>([] {
        Monitor m("Huge", 100000, 100000, 500);
    }, "width * height overflow throws std::overflow_error");

    assertThrows<std::overflow_error>([] {
        Monitor m("Expensive", 50, 30, std::numeric_limits<int>::max() - 10);
        m += 100;
    }, "price += delta overflow throws std::overflow_error");
}

}  // namespace

int main() {
    std::cout << "=== Running ScreenVault Unit Tests ===\n";
    testMonitorConstructor();
    testTVSetConstructorAndInheritance();
    testExceptions();
    testOperators();
    testOverflowProtection();
    std::cout << "=== ALL TESTS PASSED ===\n";
    return 0;
}
