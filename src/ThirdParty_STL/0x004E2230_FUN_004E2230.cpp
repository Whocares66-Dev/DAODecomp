#include <locale>
// Returns the character classification facet for a locale.
// FUNCTION: 0x004E2230 std::use_facet
const std::ctype<char>& (__cdecl *force_facet)(const std::locale&) = &std::use_facet<std::ctype<char> >;
