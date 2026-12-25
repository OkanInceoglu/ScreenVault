#ifndef MONITOR_H
#define MONITOR_H

#include <iostream>
#include <string>

class Monitor {
private:
    std::string model;
    int widthCm;
    int heightCm;
    int price;

public:
    Monitor(const std::string& model, int widthCm, int heightCm, int price);
    virtual ~Monitor() = default;

    std::string getModel() const;
    int getWidth() const;
    int getHeight() const;
    int getPrice() const;

    void operator+=(int extra);
    void operator-=(int extra);

    bool operator<(const Monitor& other) const;
    bool operator>(const Monitor& other) const;

    operator std::string() const;
    operator int() const;

    friend std::ostream& operator<<(std::ostream& os, const Monitor& m);
};

#endif
