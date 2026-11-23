#pragma once
#include "ECBase/ECString.h"

#include <string>

// Verified nonmember dependencies of the matched class functions.
bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
unsigned int __cdecl Crc32Wide(void*, int);
void* operator_new(unsigned int);
void operator_delete(void*) throw();

namespace ECBase {

}


// Attribute<ECString> spacing proves a 0x1C-byte value with no extra fields.
typedef char ECString_size_must_be_0x1C[sizeof(ECBase::ECString) == 0x1C ? 1 : -1];
