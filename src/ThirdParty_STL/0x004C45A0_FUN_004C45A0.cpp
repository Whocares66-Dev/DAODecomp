#include <string>
#include <ostream>
// Inserts a wide string into a wide output stream.
// FUNCTION: 0x004C45A0 std::operator<<
std::wostream& invoke(std::wostream& os, const std::wstring& s) { return std::operator<<(os, s); }
