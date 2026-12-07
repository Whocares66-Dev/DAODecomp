#pragma once
#include <sstream>
#include <string>
#include "Messages/DataStream.h"

namespace ECBase
{
class ECString;
}

namespace Messages
{
class InputStringDataStream : public Messages::DataStream
{
  public:
    virtual ~InputStringDataStream();           // slot 0, 0x004EA4B0
    virtual bool vf04();                        /* override slot 1, not yet matched */
    virtual void ReadFloat4(float *out);         // override slot 2, matched, 0x004EA490
    virtual void ReadInt4(int *out);           // override slot 3, matched, 0x004EA470
    virtual void ReadInt2(int *out);           // override slot 4, matched, 0x004EA450
    virtual void ReadString(ECBase::ECString *out);         // override slot 5, matched, 0x004EAB70
    virtual void ReadWChar(wchar_t *out);          // override slot 6, matched, 0x004EA9E0
    virtual void ReadFloat(float *out);          // override slot 7, matched, 0x004EAC50
    virtual void ReadUInt32(unsigned int *out);         // override slot 8, matched, 0x004EAC40
    virtual void ReadInt32(int *out);          // override slot 9, matched, 0x004EAC30
    virtual void ReadUInt16(unsigned short *out);         // override slot 10, matched, 0x004EAC20
    virtual void ReadInt16(short *out);          // override slot 11, matched, 0x004EAC10
    virtual void ReadUInt8(unsigned char *out);          // override slot 12, matched, 0x004EA430
    virtual void ReadBool(bool *out);           // override slot 13, matched, 0x004EAC00
    virtual void ReadLine(ECBase::ECString *out);           // override slot 14, matched, 0x004EACC0
    void SetText(const ECBase::ECString &text); // 0x004EA4D0
    InputStringDataStream();
    std::wstringstream InputStringDataStream_data; // +0x4
};
} // namespace Messages
