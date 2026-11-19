// Candidate for 0x00719F90 CCCreatureStats::GetStringAttr_0x7C. Check: python tools/daocheck.py <this file>

class LocString {
public:
    void* GetText();
};

class Stub {
public:
    LocString* GetAddress_0xC();
};

namespace std {
    class wstring {
    public:
        void* wstring_copy(void* source);
    };
}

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
    ((std::wstring*)out)->wstring_copy(text);
    return out;
}
