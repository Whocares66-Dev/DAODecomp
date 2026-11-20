#include <locale>
struct CtypeAccess : std::ctype<wchar_t> {
 const wchar_t* invoke(const wchar_t* first, const wchar_t* last, char def, char* dest) const {
  return std::ctype<wchar_t>::do_narrow(first, last, def, dest);
 }
};
// Forwards narrowing of a range to the length-aware virtual overload.
// FUNCTION: 0x00407990 std::ctype<wchar_t>::do_narrow
const wchar_t* force(CtypeAccess* p, const wchar_t* first, const wchar_t* last, char def, char* dest) {
 return p->invoke(first, last, def, dest);
}
