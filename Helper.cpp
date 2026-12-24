#include "Helper.h"
#include <string>

std::string Helper::toUpperCase(std::string s)
{   
    std::string upper;
    for (char c : s) {
        upper += std::toupper(static_cast<unsigned char>(c));
    }
    return upper;
}
