#include <windows.h>

namespace std {
struct wstring {
    int unk0[5];
    ~wstring();
};

template<class T> class list {
public:
    char unk0[8];
    int size;
    char unk1[28];
    T pop_front();
    void clear();
    ~list();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring unk0;
    void Assign(const wchar_t* s);
};
}

struct IniPopped {
    std::wstring key;
    int gap[2];
    std::list<std::wstring> items;
};

class IniFile {
public:
    ECBase::ECString base;
    int unk14[2];
    std::list<IniPopped> unk1C;
    void Clear();
};

// FUNCTION: 0x004E2900
void IniFile::Clear()
{
    while (unk1C.size != 0) {
        IniPopped p = unk1C.pop_front();
        p.items.clear();
    }
    unk1C.clear();
    base.Assign(L"");
}
