// Candidate for 0x006920B0 GameModeCutscene::ClearSubtitle. Check: python tools/daocheck.py <this file>

#include "ECBase/ECString.h"

// Integer storage preserves VC8's original buffer-security classification.
// Construction and destruction still use the real engine string.
class SubtitleString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline SubtitleString(const wchar_t* text) {
        // VC8's explicit construction avoids placement-new unwind temporaries.
        get()->ECBase::ECString::ECString(text);
    }
    __forceinline ~SubtitleString() { get()->~ECString(); }
    __forceinline ECBase::ECString* get() {
        return reinterpret_cast<ECBase::ECString*>(storage);
    }
};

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
    virtual void GetText(ECBase::ECString* out);
    void* GetAddress_0xC();
};

class GameModeCutscene {
public:
    char pad0[0xa4];
    SubtitleAttr subtitleText;
    void ClearSubtitle(ECBase::ECString* text);
};

#pragma inline_depth(255)
// FUNCTION: 0x006920B0
void GameModeCutscene::ClearSubtitle(ECBase::ECString* text)
{
    if (!text->empty()) {
        ECBase::ECString* other = (ECBase::ECString*)subtitleText.GetAddress_0xC();
        if (!(*text == *other)) return;
    }
    SubtitleString s(L"");
    subtitleText.GetText(s.get());
}
