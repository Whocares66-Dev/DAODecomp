#pragma once

namespace std { class wstring; }
namespace ECBase { class ECString; }
namespace Messages {
class DataStream {
public:
    virtual ~DataStream();
    virtual void Slot1() = 0;
    virtual void ReadFloat4(void* out) = 0;
    virtual void ReadInt4(void* out) = 0;
    virtual void ReadInt2(void* out) = 0;
    virtual void ReadString(std::wstring* out) = 0;
    virtual void ReadWChar(void* out) = 0;
    virtual void ReadFloat(void* out) = 0;
    virtual void ReadUInt32(void* out) = 0;
    virtual void ReadInt32(void* out) = 0;
    virtual void ReadUInt16(void* out) = 0;
    virtual void ReadInt16(void* out) = 0;
    virtual void ReadUInt8(void* out) = 0;
    virtual void ReadBool(void* out) = 0;
    virtual void ReadWString(ECBase::ECString* out) = 0;
};
}
