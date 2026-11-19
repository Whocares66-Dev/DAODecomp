namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& s);
    int FUN_004C10F0(const wchar_t* s, unsigned pos);
    wstring operator+(const wstring& r);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(int count);
};
}

namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void NoOp_8_A8(int* index, std::wstring* name);
    char pad0[0x18];
    std::wstring eventPath;
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0x4];
    bool GetEventPath(std::wstring* outName);
};

// FUNCTION: 0x005B6860
bool SoundEventInstance::GetEventPath(std::wstring* outName)
{
    if (content != 0) {
        outName->operator=(content->eventPath);
        std::wstring tmp;
        int idx = -1;
        content->NoOp_8_A8(&idx, &tmp);
        if (idx >= 0) {
            idx = outName->FUN_004C10F0(L"/", 0xffffffff);
            if (idx > 0) {
                outName->operator=(((ECBase::ECString*)outName)->Left(idx + 1).operator+(tmp));
            }
        }
        return true;
    }
    return false;
}
