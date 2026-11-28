#include "OnlineFeatures.h"
#include <string.h>

// FUNCTION: 0x0047D7C0
unsigned char OnlineFeatures::UnlockAchievementByName(const ECBase::ECString &name)
{
    if (name.empty())
        return 0;
    for (unsigned i = 0;; ++i)
    {
        if (i >= vec6EF0.size())
            return 0;
        if (vec6EF0[i].str00 == name)
        {
            if (vec6EF0[i].unk10C)
                return 1;
            vec6EF0[i].unk10C = 1;
            vec6EF0[i].unk10F = 1;
            ECBase::ECString &recordName = const_cast<ECBase::ECString &>(name);
            if (recordName.GetLength() > 32)
                recordName = recordName.Left(32);
            char buffer[32];
            strcpy(buffer, recordName.ToNarrow().c_str());
            char *record = buffer;
            unsigned char sent = SendOnlineRecords(&record, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", vec6EF0[i].unk3C);
                SendOnlineTelemetry('GAME', 'ACHI', &text, 0);
            }
            return sent;
        }
    }
}
