#ifndef TVSET_H
#define TVSET_H

#include "Monitor.h"
#include <iostream>

class TVSet : public Monitor {
private:
    int verticalResolution;

public:
    TVSet(const std::string& model, int widthCm, int heightCm, int price, int verticalResolution);

    int getVerticalResolution() const;

    friend std::ostream& operator<<(std::ostream& os, const TVSet& tv);
};

#endif
