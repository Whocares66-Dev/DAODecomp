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
            if (vec6EF0[i].isUnlocked)
                return 1;
            vec6EF0[i].isUnlocked = 1;
            vec6EF0[i].isNew = 1;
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
                ECBase::ECString::Format(&text, L"%d", vec6EF0[i].id);
                SendOnlineTelemetry('GAME', 'ACHI', &text, 0);
            }
            return sent;
        }
    }
}

// From src/Online/0x0047DAC0_OnlineFeatures_UnlockAchievementByIndex.cpp
// The pool char string's and the name's words, read inline (the function is
// compiled with inlining off so the narrowed copy's destructor stays out of
// line, 0x004013F0)
struct NarrowAccess : ECBase::PoolCharString
{
    using ECBase::PoolCharString::_Bx;
    using ECBase::PoolCharString::_Myres;
};
struct WideAccess : ECBase::ECString
{
    using ECBase::ECString::_Mysize;
};

static __forceinline void CopyNarrow(char (&buffer)[32], const ECBase::PoolCharString &value)
{
    const NarrowAccess *s = (const NarrowAccess *)&value;
    const char *src;
    if (s->_Myres >= 16)
        src = s->_Bx._Ptr;
    else
        src = s->_Bx._Buf;
    char *dst = buffer;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

#pragma inline_depth(0)
// FUNCTION: 0x0047DAC0
unsigned char OnlineFeatures::UnlockAchievementByIndex(unsigned int index)
{
    char buffer[32];
    ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
    if (index < arr->Count())
    {
        if (((Achievement *)arr->At(index))->isUnlocked)
            return 1;
        if (((const WideAccess *)&((Achievement *)arr->At(index))->str00)->_Mysize != 0)
        {
            ((Achievement *)arr->At(index))->isUnlocked = 1;
            ((Achievement *)arr->At(index))->isNew = 1;
            CopyNarrow(buffer, ((Achievement *)vec6EF0.At(index))->str00.ToNarrow());
            char *record = buffer;
            unsigned char sent = SendOnlineRecords(&record, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", ((Achievement *)vec6EF0.At(index))->id);
                SendOnlineTelemetry('GAME', 'ACHI', &text, 0);
            }
            return sent;
        }
    }
    return 0;
}
#pragma inline_depth()
