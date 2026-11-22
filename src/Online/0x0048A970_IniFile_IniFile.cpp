#include <windows.h>
#include "ListWithDefault.h"

// ABI storage for default construction, which the verified header does not
// declare. Sizes and destruction use the verified types.
struct FUN_004C0D90 {
    int data[sizeof(std::wstring) / sizeof(int)];
    FUN_004C0D90();
    ~FUN_004C0D90() { reinterpret_cast<std::wstring*>(this)->~wstring(); }
};

struct FUN_00483920 {
    int data[sizeof(ListDefault) / sizeof(int)];
    FUN_00483920();
    FUN_00483920(const FUN_00483920&);
};

struct FUN_0048A880 {
    int data[sizeof(ListWithDefault) / sizeof(int)];
    FUN_0048A880(FUN_00483920 d);
    ~FUN_0048A880() { reinterpret_cast<ListWithDefault*>(this)->~ListWithDefault(); }
};

class IniFile {
public:
    IniFile();
    void Clear();
    ~IniFile();
    FUN_004C0D90 unk0;
    FUN_0048A880 unk1C;
};

// FUNCTION: 0x0048A970
IniFile::IniFile()
    : unk1C(FUN_00483920())
{
}


