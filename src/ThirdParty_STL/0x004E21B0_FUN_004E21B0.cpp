#include <locale>
// Returns the ctype category and initializes the facet when needed.
// FUNCTION: 0x004E21B0 std::ctype<char>::_Getcat
size_t instantiate(const std::locale::facet** p) { return std::ctype<char>::_Getcat(p); }
