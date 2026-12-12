#pragma once

#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

class GFxValue;

namespace Messages
{
class GFxValueDataStream : public Messages::DataStream
{
  public:
    virtual ~GFxValueDataStream();                  // slot 0, 0x00527280
    virtual bool vf04();                            // slot 1, 0x004137C0
    virtual void ReadFloat4(float *out);            // slot 2, 0x00455850
    virtual void ReadInt4(int *out);                // slot 3, 0x00455850
    virtual void ReadInt2(int *out);                // slot 4, 0x00455850
    virtual void ReadString(ECBase::ECString *out); // slot 5, 0x005270A0
    virtual void ReadWChar(wchar_t *out);           // slot 6, 0x00455850
    virtual void ReadFloat(float *out);             // slot 7, 0x00527260
    virtual void ReadUInt32(unsigned int *out);     // slot 8, 0x00527210
    virtual void ReadInt32(int *out);               // slot 9, 0x005271E0
    virtual void ReadUInt16(unsigned short *out);   // slot 10, 0x00527190
    virtual void ReadInt16(short *out);             // slot 11, 0x00527160
    virtual void ReadUInt8(unsigned char *out);     // slot 12, 0x00527110
    virtual void ReadBool(bool *out);               // slot 13, 0x005270F0
    virtual void ReadLine(ECBase::ECString *out);   // slot 14, folded with ReadString
    GFxValueDataStream();
    void SetValues(const GFxValue *values, unsigned int count);

    const GFxValue *values; // +0x04
    unsigned int count;     // +0x08
    unsigned int index;     // +0x0C
};
} // namespace Messages

namespace Messages
{
class Message;
// 0x00524D40: the message named name (the "Message" suffix added when missing), read from the
// count GFxValues at values
Message *FromGFxValues(const ECBase::ECString &name, const GFxValue *values, unsigned int count);
} // namespace Messages
