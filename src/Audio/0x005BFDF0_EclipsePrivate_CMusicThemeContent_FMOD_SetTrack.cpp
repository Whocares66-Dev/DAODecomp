// Candidate for 0x005BFDF0 EclipsePrivate::CMusicThemeContent_FMOD::SetTrack.

extern unsigned short DAT_00adef14;
extern unsigned short DAT_00afed2c;

namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
    bool operator==(unsigned short* text);
    void Assign(const char* s);
    int data;
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0xa0];
    ECBase::ECString unkA0;    // +0xA0
    char pad1[0xd8 - 0xa0 - 4];
    ECBase::ECString unkD8;    // +0xD8
    char pad2[0x128 - 0xd8 - 4];
    int unk128;                // +0x128
    char pad3[0x15c - 0x128 - 4];
    unsigned char unk15C;      // +0x15C
    unsigned char unk15D;      // +0x15D
    bool SetTrack(std::wstring* name, bool p2, bool p3);
};
}

// FUNCTION: 0x005BFDF0
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTrack(std::wstring* name, bool p2, bool p3)
{
    if (unkD8.operator==(&DAT_00adef14) && unkA0.operator==((void*)name) && unk128 == 8)
        return true;
    if (p3 || ((ECBase::ECString*)name)->operator==(&DAT_00afed2c))
        unk15C = 0;
    ((std::wstring*)&unkD8)->operator=(*name);
    unk15D = p2;
    return true;
}
