namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
    int pad0[(0xB8 - 0x4) / 4 - 0];
    std::wstring tagText;
    int pad1[(0x7D4 - 0xD4) / 4];
    unsigned char unk7D4;
    void SetTag(void* tagWstring);
};

// FUNCTION: 0x00696590
void CCObject::SetTag(void* tagWstring)
{
    void* pvVar2 = vf10();
    bool bVar1 = ((ECBase::ECString*)tagWstring)->operator==((unsigned short*)L"player");
    if (!bVar1 || (pvVar2 != 0 && ((CCObject*)pvVar2)->unk7D4 == 1)) {
        tagText = *(std::wstring*)tagWstring;
    }
}
