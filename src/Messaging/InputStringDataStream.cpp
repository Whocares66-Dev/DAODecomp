#include <xlocale>
namespace std
{
template <> const ctype<wchar_t> &use_facet<ctype<wchar_t> >(const locale &);
}
#include "ECBase/ECString.h"
namespace std
{
template <>
istreambuf_iterator<wchar_t> num_get<wchar_t>::do_get(istreambuf_iterator<wchar_t>, istreambuf_iterator<wchar_t>,
                                                      ios_base &, ios_base::iostate &, bool &) const;
}
#include "Messages/InputStringDataStream.h"
extern template class std::basic_istream<wchar_t>;

// 0x004D29F0: engine wide-stream byte extractor (reads an unsigned int and
// stores its low byte; no standard <istream> template matches
// basic_istream<wchar_t> + unsigned char&).
std::wistream &__cdecl FUN_004D29F0(std::wistream &s, unsigned char &v);

namespace Messages
{
void StreamReadInt2(void *stream, void *out);
void StreamReadInt4(void *stream, void *out);
void StreamReadFloat4(void *stream, void *out);
} // namespace Messages

namespace std
{
template <>
basic_istream<wchar_t, char_traits<wchar_t> > &__cdecl operator>>(basic_istream<wchar_t, char_traits<wchar_t> > &,
                                                                  wchar_t &);
}

extern unsigned int __security_cookie;

void __fastcall __security_check_cookie(unsigned int cookie);

// Messages::DataStream's virtual destructor is the header's inline empty body;
// this unit emits its out-of-line copy for DataStream's vftable, which the
// constructor below needs.
// FUNCTION: 0x004EA390 Messages::DataStream::~DataStream

// From
// src/Messaging/0x004EA3C0_Messages_InputStringDataStream_InputStringDataStream.cpp
namespace Messages
{
// FUNCTION: 0x004EA3C0
InputStringDataStream::~InputStringDataStream()
{
}
} // namespace Messages

// From src/Messaging/0x004EA430_Messages_InputStringDataStream_ReadUInt8.cpp
// FUNCTION: 0x004EA430
namespace Messages
{
void InputStringDataStream::ReadUInt8(void *out)
{
    FUN_004D29F0(InputStringDataStream_data, *(unsigned char *)out);
}
} // namespace Messages

// From src/Messaging/0x004EA450_Messages_InputStringDataStream_ReadInt2.cpp
// FUNCTION: 0x004EA450
namespace Messages
{
void InputStringDataStream::ReadInt2(void *out)
{
    StreamReadInt2(&InputStringDataStream_data, out);
}
} // namespace Messages

// From src/Messaging/0x004EA470_Messages_InputStringDataStream_ReadInt4.cpp
// FUNCTION: 0x004EA470
namespace Messages
{
void InputStringDataStream::ReadInt4(void *out)
{
    StreamReadInt4(&InputStringDataStream_data, out);
}
} // namespace Messages

// From src/Messaging/0x004EA490_Messages_InputStringDataStream_ReadFloat4.cpp
// FUNCTION: 0x004EA490
namespace Messages
{
void InputStringDataStream::ReadFloat4(void *out)
{
    StreamReadFloat4(&InputStringDataStream_data, out);
}
} // namespace Messages

// From src/Messaging/0x004EA4D0_Messages_InputStringDataStream_SetText.cpp
namespace Messages
{
// FUNCTION: 0x004EA4D0
void InputStringDataStream::SetText(const ECBase::ECString &text)
{
    InputStringDataStream_data.str(std::wstring(text.c_str()));
}
} // namespace Messages

// From src/Messaging/0x004EA9E0_Messages_InputStringDataStream_ReadWChar.cpp
// FUNCTION: 0x004EA9E0
namespace Messages
{
void InputStringDataStream::ReadWChar(void *out)
{
    std::operator>>(InputStringDataStream_data, *(wchar_t *)out);
}
} // namespace Messages

// From src/Messaging/0x004EAB70_Messages_InputStringDataStream_ReadString.cpp
// FUNCTION: 0x004EAB70
namespace Messages
{
void InputStringDataStream::ReadString(void *out)
{
    wchar_t c = 0;
    std::operator>>(InputStringDataStream_data, c);
    if (c == 0x22)
    {
        wchar_t buf[256];
        InputStringDataStream_data.getline(buf, 0x100, 0x22);
        ((ECBase::ECString *)out)->Assign(buf);
    }
    else
    {
        InputStringDataStream_data.unget();
        static_cast<ECBase::ECString *>(out)->ReadFrom(InputStringDataStream_data);
    }
}
} // namespace Messages

// From src/Messaging/0x004EAC00_Messages_InputStringDataStream_ReadBool.cpp
// FUNCTION: 0x004EAC00
namespace Messages
{
void InputStringDataStream::ReadBool(void *out)
{
    InputStringDataStream_data.operator>>(*(bool *)out);
}
} // namespace Messages

// From src/Messaging/0x004EAC10_Messages_InputStringDataStream_ReadInt16.cpp
// FUNCTION: 0x004EAC10
void Messages::InputStringDataStream::ReadInt16(void *out)
{
    InputStringDataStream_data >> *(short *)out;
}

// From src/Messaging/0x004EAC20_Messages_InputStringDataStream_ReadUInt16.cpp
// FUNCTION: 0x004EAC20
void Messages::InputStringDataStream::ReadUInt16(void *out)
{
    InputStringDataStream_data >> *(unsigned short *)out;
}

// From src/Messaging/0x004EAC30_Messages_InputStringDataStream_ReadInt32.cpp
// FUNCTION: 0x004EAC30
namespace Messages
{
void InputStringDataStream::ReadInt32(void *out)
{
    InputStringDataStream_data.operator>>(*(int *)out);
}
} // namespace Messages

// From src/Messaging/0x004EAC40_Messages_InputStringDataStream_ReadUInt32.cpp
// FUNCTION: 0x004EAC40
namespace Messages
{
void InputStringDataStream::ReadUInt32(void *out)
{
    InputStringDataStream_data.operator>>(*(unsigned int *)out);
}
} // namespace Messages

// From src/Messaging/0x004EAC50_Messages_InputStringDataStream_ReadFloat.cpp
// FUNCTION: 0x004EAC50
namespace Messages
{
void InputStringDataStream::ReadFloat(void *out)
{
    InputStringDataStream_data.operator>>(*(float *)out);
}
} // namespace Messages

// From
// src/Messaging/0x004EAC60_Messages_InputStringDataStream_InputStringDataStream.cpp
// FUNCTION: 0x004EAC60
namespace Messages
{
InputStringDataStream::InputStringDataStream() : InputStringDataStream_data(3)
{
}
} // namespace Messages

// From src/Messaging/0x004EACC0_Messages_InputStringDataStream_ReadLine.cpp
// FUNCTION: 0x004EACC0
namespace Messages
{
void InputStringDataStream::ReadLine(void *out)
{
    wchar_t buf[256];
    ECBase::ECString *dst = (ECBase::ECString *)out;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > *s = &InputStringDataStream_data;
    s->getline(buf, 0x100, s->widen(10));
    dst->Assign(buf);
}
} // namespace Messages
