// Candidate for 0x0069E5B0 CCCreature::OnAttachPointEvent.

// Supply the event member declaration alongside the final CCCreature field.
#define unk7B0 unk7B0; bool OnAttachPointEvent(void* event)
#include "SyncAlign.h"
#undef unk7B0

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class String {
public:
    float WideToFloat();
};

// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(void* event)
{
    SyncAlign& syncAlign = *reinterpret_cast<SyncAlign*>(pad744);
    static int s_syncAlignAttachPointEnabled;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0)
    {
        bool flag = *(int*)event == 0x25;
        const wchar_t* str = *(const wchar_t**)((char*)event + 0x1c);
        std::wstring s(str);
        float f = ((String*)&s)->WideToFloat();
        float zero = 0.0f;
        if (f > zero)
        {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}
