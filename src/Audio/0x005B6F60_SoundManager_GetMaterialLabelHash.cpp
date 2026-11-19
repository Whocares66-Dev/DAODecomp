#include <windows.h>

namespace std {
struct wstring {
    wchar_t buf[4];
    int pad0[3];
    unsigned int size;
    int pad1[1];
    wstring();
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
};
}

class String;

namespace ECBase {
class ECString : public std::wstring {
public:
    String Trim(void* chars);
    unsigned int Crc32();
};
}

class String : public std::wstring {
public:
    ECBase::ECString ToLowerAscii();
};

class CRules {
public:
    bool GetStringByRowId(int tableId, int rowId, int columnId, void* outString);
};

extern int DAT_00adee0c;

class SoundManager {
public:
    unsigned int GetMaterialLabelHash(int tableId, int row);
};

// FUNCTION: 0x005B6F60
unsigned int SoundManager::GetMaterialLabelHash(int tableId, int row)
{
    std::wstring name;
    ((CRules*)this)->GetStringByRowId(tableId, row, 0xb49ca166, &name);
    if (name.size == 0) {
        name = std::wstring("Unknown");
    }
    return ((ECBase::ECString*)&name)->Trim(&DAT_00adee0c).ToLowerAscii().Crc32();
}
