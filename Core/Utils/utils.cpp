#include "utils.h"

std::string ToString(double value, int undercount)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(undercount) << value;
    return oss.str();
}
std::string ToString(int value)
{
    return std::to_string(value);
}
std::string ToString(unsigned int value)
{
    return std::to_string(value);
}

std::string ToString(long value)
{
    return std::to_string(value);
}
std::string ToString(unsigned long value)
{
    return std::to_string(value);
}