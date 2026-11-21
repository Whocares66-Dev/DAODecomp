#pragma once
#include <sstream>
#include <string>
namespace Messages { class DataStream { public:
    virtual ~DataStream() {}
    virtual void vf04();
    virtual void ReadFloat4(void*);
    virtual void ReadInt4(void*);
    virtual void ReadInt2(void*);
    virtual void ReadString(void*);
    virtual void ReadWChar(void*);
    virtual void ReadFloat(void*);
    virtual void ReadUInt32(void*);
    virtual void ReadInt32(void*);
    virtual void ReadUInt16(unsigned short&);
    virtual void ReadInt16(short*);
    virtual void ReadByte(void*);
    virtual void ReadBool(void*);
    virtual void ReadLine(void*);
}; }

namespace Messages {
class InputStringDataStream : public Messages::DataStream {
public:
    virtual ~InputStringDataStream();  // slot 0, 0x004EA4B0
    virtual void vf04();  /* override slot 1, not yet matched */
    virtual void ReadFloat4(void* out);  // override slot 2, matched, 0x004EA490
    virtual void ReadInt4(void* out);  // override slot 3, matched, 0x004EA470
    virtual void ReadInt2(void* out);  // override slot 4, matched, 0x004EA450
    virtual void ReadString(void* out);  // override slot 5, matched, 0x004EAB70
    virtual void ReadWChar(void* out);  // override slot 6, matched, 0x004EA9E0
    virtual void ReadFloat(void* out);  // override slot 7, matched, 0x004EAC50
    virtual void ReadUInt32(void* out);  // override slot 8, matched, 0x004EAC40
    virtual void ReadInt32(void* out);  // override slot 9, matched, 0x004EAC30
    virtual void ReadUInt16(unsigned short& out);  // override slot 10, matched, 0x004EAC20
    virtual void ReadInt16(short* out);  // override slot 11, matched, 0x004EAC10
    virtual void ReadByte(void* out);  // override slot 12, matched, 0x004EA430
    virtual void ReadBool(void* out);  // override slot 13, matched, 0x004EAC00
    virtual void ReadLine(void* out);  // override slot 14, matched, 0x004EACC0
    void SetText(const std::wstring* text);
    InputStringDataStream();
    std::wstringstream InputStringDataStream_data;  // +0x4 own, 8 files [width from tsv]; also: std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > InputStringDataStream_data (own, 2 files), char[16] InputStringDataStream_data (own, 1 files), int unk4 (own, 1 files)
};
}
