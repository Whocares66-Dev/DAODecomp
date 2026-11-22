#define wstring VC8_wstring
#include <list>
#undef wstring
#include "Resources.h"

inline Resources::~Resources() { Release(); }
struct NamedEntry { std::wstring name; Resources resource; bool operator==(const NamedEntry&) const; bool operator<(const NamedEntry&) const; };
// FUNCTION: 0x006AE380 std::list<NamedEntry>::clear
template class std::list<NamedEntry>;

