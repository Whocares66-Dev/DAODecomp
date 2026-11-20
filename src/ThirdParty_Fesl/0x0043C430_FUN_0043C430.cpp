#include <string.h>
struct FeslDateTime { int a, b, c; FeslDateTime& operator=(const FeslDateTime&); };
struct FeslCopyObject {
    int pad0[15];
    char text[0x20];
    int unk5C, unk60, unk64;
    FeslDateTime dateTime;
    unsigned char unk74;
    void FUN_0043C190(const FeslCopyObject&);
    FeslCopyObject& FUN_0043C430(const FeslCopyObject&);
};
// FUNCTION: 0x0043C430
FeslCopyObject& FeslCopyObject::FUN_0043C430(const FeslCopyObject& rhs) {
    FUN_0043C190(rhs);
    strcpy(text, rhs.text);
    unk5C = rhs.unk5C;
    unk60 = rhs.unk60;
    unk64 = rhs.unk64;
    dateTime = rhs.dateTime;
    unk74 = rhs.unk74;
    return *this;
}



