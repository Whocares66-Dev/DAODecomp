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
    __forceinline CResRef(const char* s) { FromCString((char*)s); }
    CResRef(const std::wstring& name);  // CResRef::FromWString 0x00A2A2B0

    __forceinline operator ResRef*() { return reinterpret_cast<ResRef*>(this); }

    // Signatures as the matched definitions declare them (classview.py over the matched src/ files).
    bool IsNotEmpty() const;  // 0x00A29F60
    unsigned char GetLength() const;  // 0x00A29F70
    int IsNotEqualNoCase(char* name);  // 0x00A29F90
    int Equals(void* other);  // 0x00A29FE0
    void* CopyLowered(void* out, void* src);  // 0x00A2A090
    void* SetFromCString(void* out, char* name);  // 0x00A2A0D0
    void* SetFromWideCString(void* out, unsigned short* name);  // 0x00A2A140
    void* FromCString(char* name);  // 0x00A2A1C0
    CResRef* FromWideCString(unsigned short* name);  // 0x00A2A1E0
    bool IsNotEqual(void* other);  // 0x00A2A200
    void* SetFromWString(void* out, void* wstring);  // 0x00A2A220
    int EqualsWString(void* wstring);  // 0x00A2A2D0
    int NotEqualsWString(void* wstring);  // 0x00A2A3D0
};

typedef char chk_sizeof_CResRef[sizeof(CResRef) == 0x41 ? 1 : -1];
