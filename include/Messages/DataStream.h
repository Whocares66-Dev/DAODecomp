#pragma once
namespace ECBase
{
class ECString;
}

namespace Messages
{
class DataStream
{
  public:
    virtual ~DataStream()
    {
    }
    virtual bool vf04() = 0;
    virtual void ReadFloat4(float *out) = 0;
    virtual void ReadInt4(int *out) = 0;
    virtual void ReadInt2(int *out) = 0;
    virtual void ReadString(ECBase::ECString *out) = 0;
    virtual void ReadWChar(wchar_t *out) = 0;
    virtual void ReadFloat(float *out) = 0;
    virtual void ReadUInt32(unsigned int *out) = 0;
    virtual void ReadInt32(int *out) = 0;
    virtual void ReadUInt16(unsigned short *out) = 0;
    virtual void ReadInt16(short *out) = 0;
    virtual void ReadUInt8(unsigned char *out) = 0;
    virtual void ReadBool(bool *out) = 0;
    virtual void ReadLine(ECBase::ECString *out) = 0;
};
} // namespace Messages
