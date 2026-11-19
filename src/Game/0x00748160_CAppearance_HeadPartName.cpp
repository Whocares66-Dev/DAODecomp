namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const char* s);
};
}

class CAppearance {
public:
    static bool __stdcall HeadPartName(std::wstring* out, unsigned char part);
};

// FUNCTION: 0x00748160
bool __stdcall CAppearance::HeadPartName(std::wstring* out, unsigned char part)
{
    static std::wstring s_headPartNames[6];
    if (part < 6) {
        *out = s_headPartNames[part];
        return true;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
    return false;
}
