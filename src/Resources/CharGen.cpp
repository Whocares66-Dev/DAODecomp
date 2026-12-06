#include "PCH/ResourcesPCH.h"
#include "CharGen.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"

namespace CharGen
{
wchar_t *s_rimNames[2] = {L"chargen.rim", L"chargentexturepack.gpu.rim"};
unsigned int s_rimCount = 2;
} // namespace CharGen

// The resource manager's pointer APIs receive a string for the duration of the
// call.
static __forceinline ECBase::ECString *RimNameArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->LoadRim(RimNameArgument(s_rimNames[i]), false, 0, 0, -1, -1, -1);
    }
}

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        int state;
        do
        {
            state = ECResMan::Manager()->GetRimLoadState(RimNameArgument(s_rimNames[i]));
        } while (state == 1);
    }
}

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->ReleaseRim(static_cast<const ECBase::ECString &>(s_rimNames[i]));
    }
}

// FUNCTION: 0x007B1910
void *Gff4::FlatRef::GetFieldRefById(FieldRef *out, unsigned int key)
{
    Gff4::TemplateView buf;
    void *field = ((TemplateView *)GetTemplateView(&buf))->FindFieldById(key);
    GetFieldRef(out, field);
    return out;
}
