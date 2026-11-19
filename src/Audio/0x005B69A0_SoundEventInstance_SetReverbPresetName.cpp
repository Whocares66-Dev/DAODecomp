// Candidate for 0x005B69A0 SoundEventInstance::SetReverbPresetName.

namespace std {
struct wstring {
    int raw[7];
    wstring& operator=(const wstring& other);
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
    virtual void vf35(const std::wstring& name);
};
}

class SoundEventInstance {
public:
    char pad0[0x54];
    std::wstring reverbPreset;
    EclipsePrivate::CContent* content;
    void SetReverbPresetName(const std::wstring& name);
};

// FUNCTION: 0x005B69A0
void SoundEventInstance::SetReverbPresetName(const std::wstring& name)
{
    reverbPreset = name;
    if (content != 0)
        content->vf35(name);
}
