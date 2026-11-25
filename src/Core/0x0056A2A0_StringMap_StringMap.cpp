#include "StringMap.h"
#include "GraphicsStructures/Morph.h"

// the exe calls the key string's destructor out of line (std::wstring::~wstring 0x004C0DB0)
template<> std::basic_string<wchar_t>::~basic_string();

// FUNCTION: 0x0056A2A0
template<class T, class K> StringMap<T, K>::~StringMap()
{
}

template StringMap<GraphicsStructures::Morph::NodeInfo>::~StringMap();
