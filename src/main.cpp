#include <iostream>
#include <string>
#include "Exceptions.h"
#include "Utils.h"
#include "Monitor.h"

int main() {
    std::cout << "=== ScreenVault ===\n\n";

    std::cout << "[Template Test: Integer values]\n";
    compareTopThree(350, 1200, 750);

    std::cout << "[Template Test: Double values]\n";
    compareTopThree(52.5, 68.2, 41.8);

    try {
        Monitor m1("Dell UltraSharp U2723QE", 61, 36, 580);
        Monitor m2("LG UltraGear 27GP850", 61, 37, 420);
        Monitor m3("Samsung Odyssey G5", 71, 42, 310);

        std::cout << "[Created Monitors]\n";
        std::cout << m1 << "\n" << m2 << "\n" << m3 << "\n\n";

        m1 += 50;
        m2 -= 20;
        std::cout << "[After Price Adjustments (m1 += 50, m2 -= 20)]\n";
        std::cout << m1 << "\n" << m2 << "\n\n";

        std::cout << "[Comparison by Price]\n";
        std::cout << m1.getModel() << " > " << m2.getModel() << " : "
                  << (m1 > m2 ? "Yes" : "No") << "\n";
        std::cout << m2.getModel() << " < " << m1.getModel() << " : "
                  << (m2 < m1 ? "Yes" : "No") << "\n\n";

        std::cout << "[Template Test: Top 3 Monitors by Price]\n";
        compareTopThree(m1, m2, m3);

        int area1 = static_cast<int>(m1);
        std::cout << "[Conversion to int (Area)]\n";
        std::cout << m1.getModel() << " area: " << area1 << " cm^2\n\n";

        std::string text = static_cast<std::string>(m2);
        std::cout << "[Conversion to string]\n";
        std::cout << text << "\n\n";

        std::cout << "[Exception Tests]\n";
        try {
            Monitor badModel("", 50, 30, 200);
        } catch (const InvalidModelNameException& e) {
            std::cout << "Caught -> " << e.what() << "\n";
        }

        try {
            Monitor badDim("Acer Nitro", -55, 32, 250);
        } catch (const InvalidDimensionException& e) {
            std::cout << "Caught -> " << e.what() << "\n";
        }

    } catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << "\n";
    }

    return 0;
}
