#include "ListWithDefault.h"  // verified class header (tools/adopt.py)

// ABI storage for the default string constructor absent from the header.
struct FUN_004C0D90 {
    int data[sizeof(std::wstring) / sizeof(int)];
    FUN_004C0D90();
    FUN_004C0D90(const FUN_004C0D90&);
    ~FUN_004C0D90() { reinterpret_cast<std::wstring*>(this)->~wstring(); }
};

// This constructor takes a string, unlike ListWithDefault's ListDefault overload.
struct FUN_00482350 {
    int data[sizeof(ListWithDefault) / sizeof(int)];
    FUN_00482350(FUN_004C0D90 d);
    ~FUN_00482350() { reinterpret_cast<ListWithDefault*>(this)->~ListWithDefault(); }
};

class IniFile {
public:
    IniFile();
    FUN_004C0D90 unk0;
    FUN_00482350 unk1C;
};
// Constructs the string and default-initialized list.
// FUNCTION: 0x00483920
IniFile::IniFile() : unk1C(FUN_004C0D90()) {}
