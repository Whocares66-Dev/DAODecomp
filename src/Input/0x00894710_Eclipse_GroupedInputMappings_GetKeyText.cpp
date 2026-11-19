namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& source);
    ~wstring();
    int data[7];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    int pad0[2];
    std::wstring text;
    int pad1;
    void* GetText();
};

class Stub {
public:
    int pad[10];
    void* GetAddress_0xC();
};

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        char pad0[0xa0];
        Stub f_a0;
        Stub f_c8;
    };
    GroupedInputs* GetAction(std::wstring key);
    void* GetKeyText(const std::wstring& name);
};
}

// FUNCTION: 0x00894710
void* Eclipse::GroupedInputMappings::GetKeyText(const std::wstring& name)
{
    GroupedInputs* g = GetAction(name);
    void* p = g->f_a0.GetAddress_0xC();
    if (*(int*)((char*)p + 0x14) == 0) {
        p = g->f_c8.GetAddress_0xC();
        if (*(int*)((char*)p + 0x14) == 0) {
            static std::wstring s_noKeyMappedText(*(const std::wstring*)LocString(0x61727).GetText());
            p = &s_noKeyMappedText;
        }
    }
    return p;
}
