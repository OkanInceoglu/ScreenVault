#include "TVSet.h"
#include "Exceptions.h"

TVSet::TVSet(const std::string& model, int widthCm, int heightCm, int price, int verticalResolution)
    : Monitor(model, widthCm, heightCm, price), verticalResolution(verticalResolution) {
    if (verticalResolution < 0) {
        throw InvalidDimensionException("TV vertical resolution cannot be negative.");
    }
}

int TVSet::getVerticalResolution() const {
    return verticalResolution;
}

std::ostream& operator<<(std::ostream& os, const TVSet& tv) {
    os << static_cast<const Monitor&>(tv)
       << " | Resolution: " << tv.verticalResolution << "p";
    return os;
}
