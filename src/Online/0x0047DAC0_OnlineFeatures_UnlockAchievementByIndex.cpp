#include "ECBase/ECString.h"
namespace std
{
// the pool char string is freed out of line (0x004013F0, folded with
// std::string's destructor)
template <>
__declspec(noinline) basic_string<char, char_traits<char>, ECMemory::StringAllocator<char> >::~basic_string();
} // namespace std
#pragma inline_depth(2)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Achievement
{
  public:
    ECBase::ECString name;
    char pad1[0x3C - 0x1C];
    int unk3C;
    char pad2[0x10C - 0x40];
    unsigned char unk10C;
    char pad3[0x10F - 0x10D];
    unsigned char unk10F;
    char pad4[0x124 - 0x110];
};

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    T *begin;
    T *end;
    __forceinline unsigned int size() const
    {
        return begin ? end - begin : 0;
    }
    T *At(unsigned int index);
};

} // namespace ECBase

class OnlineFeatures
{
  public:
    unsigned char UnlockAchievementByIndex(unsigned int index);
    unsigned char SendOnlineRecords(void *data, int count);
    void SendOnlineTelemetry(unsigned int, unsigned int, ECBase::ECString *, int);

  private:
    char pad0[0x6EF0];
    ECBase::ECDynArray<Achievement> achievements;
};

__forceinline void *operator new(unsigned, unsigned *storage) throw()
{
    return storage;
}

struct StringAccess : ECBase::PoolCharString
{
    using ECBase::PoolCharString::_Bx;
    using ECBase::PoolCharString::_Myres;
};

__forceinline void CopyName(char (&dstBuffer)[32], const ECBase::PoolCharString &value)
{
    const StringAccess *s = (const StringAccess *)&value;
    const char *src;
    if (s->_Myres >= 16)
    {
        src = s->_Bx._Ptr;
    }
    else
    {
        src = (const char *)s->_Bx._Buf;
    }
    char *dst = dstBuffer;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

struct TelemetryText
{
    char storage[sizeof(ECBase::ECString)];
    __forceinline TelemetryText()
    {
        new ((unsigned *)storage) ECBase::ECString;
    }
    __forceinline ~TelemetryText()
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::~ECString();
    }
};

// FUNCTION: 0x0047DAC0
unsigned char OnlineFeatures::UnlockAchievementByIndex(unsigned int index)
{
    char buf[32];
    ECBase::ECDynArray<Achievement> *arr = &achievements;
    if (index < arr->size())
    {
        if (arr->At(index)->unk10C != 0)
        {
            return 1;
        }
        if (arr->At(index)->name.size() != 0)
        {
            arr->At(index)->unk10C = 1;
            arr->At(index)->unk10F = 1;
            _ReadWriteBarrier();
            struct
            {
                char *record;
                unsigned storage[sizeof(ECBase::PoolCharString) / sizeof(unsigned)];
            } frame;
            CopyName(buf, *new (frame.storage) ECBase::PoolCharString(achievements.At(index)->name.ToNarrow()));
            ((ECBase::PoolCharString *)frame.storage)->~basic_string();
            frame.record = buf;
            unsigned char sent = SendOnlineRecords(&frame.record, 1);
            if (sent != 0)
            {
                TelemetryText text;
                ECBase::ECString &w = *(ECBase::ECString *)text.storage;
                ECBase::ECString::Format(&w, L"%d", achievements.At(index)->unk3C);
                SendOnlineTelemetry(0x47414d45, 0x41434849, &w, 0);
            }
            return sent;
        }
    }
    return 0;
}
