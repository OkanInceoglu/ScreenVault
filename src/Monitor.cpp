#include "Monitor.h"
#include "Exceptions.h"

#include <limits>
#include <stdexcept>

Monitor::Monitor(const std::string& model, int widthCm, int heightCm, int price)
    : model(model), widthCm(widthCm), heightCm(heightCm), price(price) {
    if (model.empty()) {
        throw InvalidModelNameException("Monitor model name cannot be empty.");
    }
    if (widthCm < 0 || heightCm < 0) {
        throw InvalidDimensionException("Monitor width and height cannot be negative.");
    }
    if (widthCm > 0 && heightCm > std::numeric_limits<int>::max() / widthCm) {
        throw std::overflow_error("Monitor screen area (width * height) exceeds integer limit.");
    }
    if (price < 0) {
        throw InvalidPriceException("Monitor price cannot be negative.");
    }
}

std::string Monitor::getModel() const {
    return model;
}

int Monitor::getWidth() const {
    return widthCm;
}

int Monitor::getHeight() const {
    return heightCm;
}

int Monitor::getPrice() const {
    return price;
}

void Monitor::operator+=(int extra) {
    if (extra < 0) {
        throw InvalidPriceException("Price increase amount cannot be negative.");
    }
    if (extra > std::numeric_limits<int>::max() - price) {
        throw std::overflow_error("Price increase would cause integer overflow.");
    }
    price += extra;
}

void Monitor::operator-=(int extra) {
    if (extra < 0) {
        throw InvalidPriceException("Discount amount cannot be negative.");
    }
    if (extra > price) {
        throw InvalidPriceException("Discount cannot reduce price below zero.");
    }
    price -= extra;
}

bool Monitor::operator<(const Monitor& other) const {
    return this->price < other.price;
}

bool Monitor::operator>(const Monitor& other) const {
    return this->price > other.price;
}

Monitor::operator std::string() const {
    return "Model: " + model +
           " | Size: " + std::to_string(widthCm) + "x" + std::to_string(heightCm) + " cm" +
           " | Area: " + std::to_string(static_cast<int>(*this)) + " cm^2" +
           " | Price: $" + std::to_string(price);
}

Monitor::operator int() const {
    return widthCm * heightCm;
}

std::ostream& operator<<(std::ostream& os, const Monitor& m) {
    os << static_cast<std::string>(m);
    return os;
}
