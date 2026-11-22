#include <ostream>
// FUNCTION: 0x0051FEF0 std::operator<<
std::wostream& (*force_it)(std::wostream&, const char*) = &std::operator<<;
