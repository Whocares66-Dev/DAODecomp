// Candidate for 0x0069E5B0 CCCreature::OnAttachPointEvent.

#include "CCCreature.h"
#include "ECBase/ECString.h"




// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(void* event)
{
    static int s_syncAlignAttachPointEnabled;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0)
    {
        bool flag = *(int*)event == 0x25;
        const wchar_t* str = *(const wchar_t**)((char*)event + 0x1c);
        ECBase::ECString s(str);
        float f = ((ECBase::ECString*)&s)->WideToFloat();
        float zero = 0.0f;
        if (f > zero)
        {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}
