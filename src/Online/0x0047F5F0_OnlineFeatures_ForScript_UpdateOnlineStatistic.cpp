#include "OnlineFeatures.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/FeslStatService.h"
#include "ATL/CW2AEX.h"
#include "Stub.h"

Fesl::FeslUnknown_0042F830 *FUN_0041E250();

// FUNCTION: 0x0047F5F0
bool OnlineFeatures::ForScript_UpdateOnlineStatistic(ECBase::ECString name, int type, int flags, float value,
                                                     ECBase::ECString text)
{
    if (unkDE)
    {
        Fesl::StatUpdate update;
        Fesl::StatValue stat;
        if (name.size() > 0x40)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat name specified is too long. Truncating to %d characters", 0x40);
            msg.ToNarrow();
            name = name.Left(0x40);
        }
        if (text.size() > 0xff)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat Text specified is too long. Truncating to %d characters", 0xff);
            msg.ToNarrow();
            text = text.Left(0xff);
        }
        update.owner =
            Fesl::StatOwner(static_cast<Fesl::AccountManager *>(FUN_0041E250()->GetManager5())->vf28()->vf08(), 1);
        update.count = 1;
        ATL::CW2AEX<128> narrowName(name.c_str());
        ATL::CW2AEX<128> narrowText(text.c_str());
        stat.name = narrowName;
        stat.type = type;
        stat.flags = flags;
        if (type != 5)
        {
            stat.value = value;
            stat.text = text.size() ? (char *)narrowText : 0;
        }
        else
        {
            stat.value = 0.0f;
            stat.text = 0;
        }
        update.stats = &stat;
        static_cast<Fesl::StatService *>(FUN_0041E250()->GetService16())->vf0C(p6D0C, &update, 1);
        if (((Stub *)p6D0C)->IsDwordSet_0x20() != 1 && ((Stub *)p6D0C)->GetDword_0x20() == 0)
        {
            static_cast<Fesl::StatService *>(FUN_0041E250()->GetService16())
                ->vf00()
                ->FUN_00433700(p6D0C, this, &OnlineFeatures::FormatFeslResultError, 0, 10000);
            return true;
        }
        GetFeslErrorText((int)((Stub *)p6D0C)->GetDword_0x20(), 0, 0);
    }
    return false;
}
