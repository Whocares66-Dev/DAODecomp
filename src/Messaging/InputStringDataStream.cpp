#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include "ECBase/ECString.h"
namespace std { template<> istreambuf_iterator<wchar_t> num_get<wchar_t>::do_get(istreambuf_iterator<wchar_t>, istreambuf_iterator<wchar_t>, ios_base&, ios_base::iostate&, bool&) const; }
#include "../../include/Messages/InputStringDataStream.h"
extern template class std::basic_istream<wchar_t>;
// The recovered helper is defined as a member in the ThirdParty_STL translation unit.
struct WideStringExtraction {
    void* FUN_004C4BE0(void* stream);
};
#pragma comment(linker, "/alternatename:?FUN_004C4BE0@WideStringExtraction@@QAEPAXPAX@Z=?FUN_004C4BE0@wstring@std@@QAEPAXPAX@Z")

namespace std {
basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& s, unsigned char& v);
}

namespace Messages {
void StreamReadInt2(void* stream, void* out);
}

namespace Messages {
void StreamReadInt4(void* stream, void* out);
}

namespace Messages {
void StreamReadFloat4(void* stream, void* out);
}

namespace std {
template<class C, class T> basic_istream<C, T>& operator>>(basic_istream<C, T>& stream, wchar_t& c);
}

namespace std {
basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& s, wchar_t& v);
}


struct BasicIosStub {
    wchar_t FUN_00409CC0(int c);
};

extern unsigned int __security_cookie;

void __fastcall __security_check_cookie(unsigned int cookie);

// From src/Messaging/0x004EA3C0_Messages_InputStringDataStream_InputStringDataStream.cpp
namespace Messages {
// FUNCTION: 0x004EA3C0
InputStringDataStream::~InputStringDataStream() {}
}

// From src/Messaging/0x004EA430_Messages_InputStringDataStream_ReadUInt8.cpp
// FUNCTION: 0x004EA430
namespace Messages {
void InputStringDataStream::ReadUInt8(void* out) {
    std::operator>>(InputStringDataStream_data, *(unsigned char*)out);
}
}

// From src/Messaging/0x004EA450_Messages_InputStringDataStream_ReadInt2.cpp
// FUNCTION: 0x004EA450
namespace Messages {
void InputStringDataStream::ReadInt2(void* out) {
    StreamReadInt2(&InputStringDataStream_data, out);
}
}

// From src/Messaging/0x004EA470_Messages_InputStringDataStream_ReadInt4.cpp
// FUNCTION: 0x004EA470
namespace Messages {
void InputStringDataStream::ReadInt4(void* out) {
    StreamReadInt4(&InputStringDataStream_data, out);
}
}

// From src/Messaging/0x004EA490_Messages_InputStringDataStream_ReadFloat4.cpp
// FUNCTION: 0x004EA490
namespace Messages {
void InputStringDataStream::ReadFloat4(void* out) {
    StreamReadFloat4(&InputStringDataStream_data, out);
}
}

// From src/Messaging/0x004EA4D0_Messages_InputStringDataStream_SetText.cpp
namespace Messages {
// FUNCTION: 0x004EA4D0
void InputStringDataStream::SetText(const std::wstring* text) {
    InputStringDataStream_data.str(std::wstring(text->c_str()));
}
}

// From src/Messaging/0x004EA9E0_Messages_InputStringDataStream_ReadWChar.cpp
// FUNCTION: 0x004EA9E0
namespace Messages {
void InputStringDataStream::ReadWChar(void* out) {
    std::operator>>(InputStringDataStream_data, *(wchar_t*)out);
}
}

// From src/Messaging/0x004EAB70_Messages_InputStringDataStream_ReadString.cpp
// FUNCTION: 0x004EAB70
namespace Messages {
void InputStringDataStream::ReadString(void* out) {
    wchar_t c = 0;
    std::operator>>(InputStringDataStream_data, c);
    if (c == 0x22) {
        wchar_t buf[256];
        InputStringDataStream_data.getline(buf, 0x100, 0x22);
        ((ECBase::ECString*)out)->Assign(buf);
    } else {
        InputStringDataStream_data.unget();
        reinterpret_cast<WideStringExtraction*>(&static_cast<ECBase::ECString*>(out)->textref())->FUN_004C4BE0(&InputStringDataStream_data);
    }
}
}

// From src/Messaging/0x004EAC00_Messages_InputStringDataStream_ReadBool.cpp
// FUNCTION: 0x004EAC00
namespace Messages {
void InputStringDataStream::ReadBool(void* out) {
    InputStringDataStream_data.operator>>(*(bool*)out);
}
}

// From src/Messaging/0x004EAC10_Messages_InputStringDataStream_ReadInt16.cpp
// FUNCTION: 0x004EAC10
void Messages::InputStringDataStream::ReadInt16(void* out)
{
    InputStringDataStream_data >> *(short*)out;
}

// From src/Messaging/0x004EAC20_Messages_InputStringDataStream_ReadUInt16.cpp
// FUNCTION: 0x004EAC20
void Messages::InputStringDataStream::ReadUInt16(void* out)
{
    InputStringDataStream_data >> *(unsigned short*)out;
}

// From src/Messaging/0x004EAC30_Messages_InputStringDataStream_ReadInt32.cpp
// FUNCTION: 0x004EAC30
namespace Messages {
void InputStringDataStream::ReadInt32(void* out) {
    InputStringDataStream_data.operator>>(*(int*)out);
}
}

// From src/Messaging/0x004EAC40_Messages_InputStringDataStream_ReadUInt32.cpp
// FUNCTION: 0x004EAC40
namespace Messages {
void InputStringDataStream::ReadUInt32(void* out) {
    InputStringDataStream_data.operator>>(*(unsigned int*)out);
}
}

// From src/Messaging/0x004EAC50_Messages_InputStringDataStream_ReadFloat.cpp
// FUNCTION: 0x004EAC50
namespace Messages {
void InputStringDataStream::ReadFloat(void* out) {
    InputStringDataStream_data.operator>>(*(float*)out);
}
}

// From src/Messaging/0x004EAC60_Messages_InputStringDataStream_InputStringDataStream.cpp
// FUNCTION: 0x004EAC60
namespace Messages {
InputStringDataStream::InputStringDataStream() : InputStringDataStream_data(3) {
}
}

// From src/Messaging/0x004EACC0_Messages_InputStringDataStream_ReadLine.cpp
// FUNCTION: 0x004EACC0
namespace Messages {
void InputStringDataStream::ReadLine(void* out) {
    wchar_t buf[256];
    ECBase::ECString* dst = (ECBase::ECString*)out;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = &InputStringDataStream_data;
    s->getline(buf, 0x100, ((BasicIosStub*)((char*)s + *(int*)(*(int*)s + 4)))->FUN_00409CC0(10));
    dst->Assign(buf);
}
}
