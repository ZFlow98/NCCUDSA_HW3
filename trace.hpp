#pragma once
#include <string>
#include <vector>

template<class K>
struct RestructureEvent {
    std::string kind;
    K z, y, x;
    bool operator==(const RestructureEvent&) const = default;
};
