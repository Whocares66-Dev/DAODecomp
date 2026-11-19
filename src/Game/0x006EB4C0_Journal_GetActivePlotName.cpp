namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    wstring(const char* text);
    ~wstring();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

struct JournalEntry {
    int pad0[0x58 / 4];
    Stub resRef;
};

namespace SmartData {
template <class T>
struct Attribute {
    T Get();
};
}

class Journal {
public:
    int pad0[0xd8 / 4];
    SmartData::Attribute<JournalEntry*> activePlot;
    void* GetActivePlotName(void* outString);
};

// FUNCTION: 0x006EB4C0
void* Journal::GetActivePlotName(void* outString) {
    volatile int tmp = 0;
    std::wstring* out = (std::wstring*)outString;
    if (activePlot.Get()) {
        void* source = ((Stub*)((char*)activePlot.Get() + 0x58))->GetAddress_0xC();
        out->std::wstring::wstring(*(std::wstring*)source);
        return outString;
    }
    out->std::wstring::wstring((const char*)"");
    return outString;
}
