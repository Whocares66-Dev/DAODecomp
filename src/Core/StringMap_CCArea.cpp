#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

// From src/Core/0x00680000_StringMap_FindOrDefault.cpp
typedef StringMap<int> IntStringMap;

// FUNCTION: 0x00680000 StringMap<?>::FindOrDefault
template int *IntStringMap::FindOrDefault(const std::wstring &);

template unsigned int *StringMap<unsigned int, ECBase::ECString>::FindOrDefault(const ECBase::ECString &);
