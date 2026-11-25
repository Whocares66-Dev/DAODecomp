#pragma once

#include <string>
#include "ResRef.h"

// Resource reference: 0x41 bytes (ResRef::ResRef 0x00A29E50 stores the last dword at +0x3D;
// CResRef::CopyLowered 0x00A2A090 copies 0x10 dwords and one byte). The name is a NUL-terminated
// string of up to 0x20 characters at +0x21 (ResRef::name, ResRef::Set 0x00A29E70).
class CResRef {
public:
    char data[65];  // +0x0

    CResRef() {}
    __forceinline CResRef(const char* s) { FromCString(s); }
    CResRef(const std::wstring& name);  // CResRef::FromWString 0x00A2A2B0

    __forceinline operator ResRef*() { return reinterpret_cast<ResRef*>(this); }

    bool IsNotEmpty() const;  // 0x00A29F60
    unsigned char GetLength() const;  // 0x00A29F70
    int IsNotEqualNoCase(const char* name);  // 0x00A29F90
    int Equals(const CResRef& other);  // 0x00A29FE0
    CResRef CopyLowered(const CResRef& src);  // 0x00A2A090
    CResRef SetFromCString(const char* name);  // 0x00A2A0D0
    CResRef SetFromWideCString(const wchar_t* name);  // 0x00A2A140
    void* FromCString(const char* name);  // 0x00A2A1C0
    CResRef* FromWideCString(const wchar_t* name);  // 0x00A2A1E0
    bool IsNotEqual(const CResRef& other);  // 0x00A2A200
    CResRef SetFromWString(const std::wstring& name);  // 0x00A2A220
    int EqualsWString(const std::wstring& name);  // 0x00A2A2D0
    int NotEqualsWString(const std::wstring& name);  // 0x00A2A3D0
};

typedef char chk_sizeof_CResRef[sizeof(CResRef) == 0x41 ? 1 : -1];
