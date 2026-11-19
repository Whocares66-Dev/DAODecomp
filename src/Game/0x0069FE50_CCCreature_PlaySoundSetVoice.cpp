// Candidate for 0x0069FE50 CCCreature::PlaySoundSetVoice. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    int size;
    int pad1;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
};
}

class SoundEmitter;

class AnimBase {
public:
    bool HasVoice();
    bool StopVoice(bool deleteEmitter, bool cancelFade);
    bool PlayVoice(void* faceAnim, void* faceGroup, void* eventName, bool faceSync, bool keepPrevious, void* reverbPreset);
};

class SEffectsHolder {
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
    virtual AnimBase* GetAnimation();
};

class EclipseGame {
public:
    int pad0[0x254 / 4];
    float f254;
    static EclipseGame* Get();
};

namespace Conversation {
    void BuildVoiceOverName(int lineStrref, void* bankName, void* outEventPath, void* outLineName);
}

class CCCreature {
public:
    int pad0[0x70 / 4];
    SEffectsHolder effects;              // 0x070
    int pad1[(0x870 - 0x74) / 4];
    int soundEmitter[0x60 / 4];          // 0x870
    int pad2[(0x96c - 0x8d0) / 4];
    std::wstring soundSetName;           // 0x96c
    void PlaySoundSetVoice(int strId, unsigned char force);
};

// FUNCTION: 0x0069FE50
void CCCreature::PlaySoundSetVoice(int strId, unsigned char force)
{
    if (soundSetName.size != 0)
    {
        std::wstring local_2c(soundSetName);
        std::wstring local_28;
        std::wstring local_0c;
        Conversation::BuildVoiceOverName(strId, &soundSetName, &local_28, &local_0c);
        local_2c = local_0c;
        AnimBase* anim = effects.GetAnimation();
        if (anim != 0)
        {
            if (force != 0 && anim->HasVoice())
            {
                anim->StopVoice(false, true);
            }
            EclipseGame* game = EclipseGame::Get();
            int nonZero = (game->f254 != 0.0f) ? 1 : 0;
            anim->PlayVoice(&local_2c, &local_0c, &local_28, ((unsigned char)nonZero == 0), true, soundEmitter);
        }
    }
}
