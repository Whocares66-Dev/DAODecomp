#include "ECBase/ECString.h"
// Candidate for 0x00691FF0 GameModeCutscene::SetSubtitle.


namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
}

class ClientOptions {
public:
    char pad0[0x78];
    SmartData::Attribute opt;
};

extern ClientOptions* g_ClientOptions;

class SubtitleAttr {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Set(void* text);
};

class GameModeCutscene {
public:
    char pad0[0xa4];
    SubtitleAttr subtitleText;
    void SetSubtitle(void* text, bool hasVO);
};

extern wchar_t DAT_00adef14[];  // L"" at 0x00ADEF14

// The subtitle attribute takes the caller's string: emptied through a temporary.
static __forceinline void SetSubtitleText(SubtitleAttr& attr, const ECBase::ECString& text) { attr.Set((void*)&text); }

// FUNCTION: 0x00691FF0
void GameModeCutscene::SetSubtitle(void* text, bool hasVO)
{
    if (hasVO) {
        if (g_ClientOptions->opt.Get() <= 0) {
            SetSubtitleText(subtitleText, DAT_00adef14);
            return;
        }
    }
    subtitleText.Set(text);
}
