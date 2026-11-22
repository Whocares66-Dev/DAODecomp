#pragma strict_gs_check(on)
namespace std {
class wstring {
public:
    wstring(const wstring&);
    ~wstring();
private:
    int pad[7];
};
}

namespace GUI {
class GUIPaperdoll {
public:
    struct TattooEntry {
        std::wstring name;
        int component;
        __forceinline TattooEntry(const std::wstring& value, const int& part)
            : name(value), component(part) {}
    };
};
}

typedef GUI::GUIPaperdoll::TattooEntry TattooEntry;

// FUNCTION: 0x007FEC70
TattooEntry __cdecl FUN_007FEC70(std::wstring name, int component)
{
    return TattooEntry(name, component);
}
