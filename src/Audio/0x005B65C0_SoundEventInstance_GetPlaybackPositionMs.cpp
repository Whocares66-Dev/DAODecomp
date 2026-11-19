// Candidate for 0x005B65C0 SoundEventInstance::GetPlaybackPositionMs. Check: python tools/daocheck.py <this file>

namespace EclipsePrivate {
class CContent {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual bool GetPlaybackPositionMs(unsigned long long* position);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char GetPlaybackPositionMs(unsigned long long* position);
};

// FUNCTION: 0x005B65C0
unsigned char SoundEventInstance::GetPlaybackPositionMs(unsigned long long* position)
{
    if (content == 0)
        return 0;
    return content->GetPlaybackPositionMs(position);
}
