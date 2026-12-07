#pragma once

#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

namespace Messages
{
class GFxValueDataStream : public Messages::DataStream
{
  public:
    virtual ~GFxValueDataStream();      // slot 0, 0x00527280
    virtual bool vf04();                /* override slot 1, not yet matched */
    virtual void ReadFloat4(float *out); /* override slot 2, not yet matched, named after
                                           Messages::InputStringDataStream::ReadFloat4 */
    virtual void ReadInt4(int *out);   /* override slot 3, not yet matched, named after
                                           Messages::InputStringDataStream::ReadInt4 */
    virtual void ReadInt2(int *out);   /* override slot 4, not yet matched, named after
                                           Messages::InputStringDataStream::ReadInt2 */
    virtual void ReadString(ECBase::ECString *out); // override slot 5, matched, 0x005270A0
    virtual void ReadWChar(wchar_t *out);  /* override slot 6, not yet matched, named after
                                           Messages::InputStringDataStream::ReadWChar */
    virtual void ReadFloat(float *out);  // override slot 7, matched, 0x00527260
    virtual void ReadUInt32(unsigned int *out); // override slot 8, matched, 0x00527210
    virtual void ReadInt32(int *out);  // override slot 9, matched, 0x005271E0
    virtual void ReadUInt16(unsigned short *out); // override slot 10, matched, 0x00527190
    virtual void ReadInt16(short *out);  // override slot 11, matched, 0x00527160
    virtual void ReadUInt8(unsigned char *out);  // override slot 12, matched, 0x00527110
    virtual void ReadBool(bool *out);   // override slot 13, matched, 0x005270F0
    void SetValues(char *values, unsigned int count);
    virtual void ReadLine(ECBase::ECString *out); // override slot 14; folded with ReadString in the exe
    GFxValueDataStream();
    struct Entry
    {
        int unk0;
        int unk4;
        union {
            double value;
            const wchar_t *str;
        };
    };
    union {
        Entry *entries;
        char *values;
    };
    unsigned int count;
    union {
        unsigned int index;
        unsigned int unk0C;
    };
};
} // namespace Messages

namespace Messages
{
class Message;
// 0x00524D40: the message named name (the "Message" suffix added when missing), read from the
// count GFxValues at values
Message *FromGFxValues(const ECBase::ECString &name, char *values, unsigned int count);
} // namespace Messages
