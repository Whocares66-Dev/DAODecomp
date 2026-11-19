namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class CCIcon {
public:
    void* GetAddress_0xC();
};

class CCItem {
public:
    int pad0[0x570 / 4];
    CCIcon icon;
    void* GetIconName(void* outString);
};

// FUNCTION: 0x00743990
void* CCItem::GetIconName(void* outString)
{
    volatile int zero = 0;
    void* source = icon.GetAddress_0xC();
    ((std::wstring*)outString)->wstring_copy(source);
    return outString;
}
