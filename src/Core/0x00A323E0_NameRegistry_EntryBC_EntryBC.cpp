namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace NameRegistry {
class EntryBC {
public:
    std::wstring name0;
    char pad0[0x14];
    std::wstring name30;
    std::wstring name4c;
    char pad1[0x24];
    int* p8c;
    std::wstring* p90;
    int* p94;
    int* p98;
    int* p9c;
    std::wstring* pa0;
    int* pa4;
    int* pa8;
    ~EntryBC();
};
}

// FUNCTION: 0x00A323E0
NameRegistry::EntryBC::~EntryBC()
{
    if (p8c) delete p8c;
    if (p90) delete[] p90;
    if (p94) delete p94;
    if (p98) delete p98;
    if (p9c) delete p9c;
    if (pa0) delete[] pa0;
    if (pa4) delete pa4;
    if (pa8) delete pa8;
}
