#include "ListWithDefault.h"

typedef std::pair<unsigned int, std::wstring> Item;
template<> inline std::pair<unsigned int, std::wstring>::~pair() {}

// FUNCTION: 0x00408320
template<> std::pair<std::list<Item>, Item>::~pair() {}
