// Candidate for 0x00719F90 CCCreatureStats::GetStringAttr_0x7C

#include <LocString.h>

class Stub {
public:
    LocString* GetAddress_0xC();
};


class CCCreatureStats {
public:
    char pad0[0x7c];
    Stub className;
    void* GetStringAttr_0x7C(void* out);
};

// FUNCTION: 0x00719F90
void* CCCreatureStats::GetStringAttr_0x7C(void* out) {
    volatile int tmp = 0;
    LocString* s = className.GetAddress_0xC();
    void* text = s->GetText();
    std::wstring* dst = (std::wstring*)out;
    dst->std::wstring::wstring(*(std::wstring*)text);
    return out;
}
