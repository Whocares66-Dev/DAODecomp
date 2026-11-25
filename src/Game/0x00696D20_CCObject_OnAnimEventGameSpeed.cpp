#include "CCObject.h"
#include "ECBase/ECString.h"
// Candidate for 0x00696D20 CCObject::OnAnimEventGameSpeed.




namespace SmartData {
}

#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00696D20
unsigned char CCObject::OnAnimEventGameSpeed(void* eventRecord)
{
    static const float s_rampSeconds = 0.1f;
    ECBase::ECString name(*(const wchar_t**)((char*)eventRecord + 0x1c));
    float scale = ((ECBase::ECString*)&name)->WideToFloat();
    if (scale > 0.0f) {
        unsigned int id = CGameObject_data.Get();
        g_clientExoApp->SetTimeScale(scale, s_rampSeconds, id);
    }
    return 1;
}
