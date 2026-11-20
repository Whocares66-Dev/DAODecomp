namespace std { class wstring; }
namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(const std::wstring& other);
};
}

namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t buf[10];
    int size;
    int reserved;
    wstring(const char* text);
    ~wstring();
};
}

class ScriptVariableTable {
public:
    std::wstring ForScript_GetLocalString(const void* key);
};

static __forceinline bool IsSetAndNotNone(std::wstring& s)
{
    return s.size != 0 && !s.EqualsNoCase("none");
}

class CCPlaceable {
public:
    char pad0[0x638];
    unsigned char baseType;
    bool HasLosMask();
};

// FUNCTION: 0x0074D250
bool CCPlaceable::HasLosMask()
{
    bool r;
    if (baseType == 1) {
        ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2e0);
        if (sb != 0) {
            int key[2];
            key[0] = 0;
            key[1] = 0xc;
            {
                std::wstring s = sb->ForScript_GetLocalString(key);
                r = IsSetAndNotNone(s);
            }
            if (r)
                return true;
        }
    }
    return false;
}
