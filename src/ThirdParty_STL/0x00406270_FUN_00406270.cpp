#include <stdexcept>
// FUNCTION: 0x00406270 std::logic_error::what
std::logic_error* make_error(const std::string& s) { return new std::logic_error(s); }
