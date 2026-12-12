#include "Messages/InputStringDataStream.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"

namespace Messages
{
std::wistream *StreamReadInt2(std::wistream *stream, int *value);
std::wistream *StreamReadInt4(std::wistream *stream, int *values);
std::wistream *StreamReadFloat4(std::wistream *stream, float *value);

// Messages::DataStream's virtual destructor is the header's inline empty body;
// this unit emits its out-of-line copy for DataStream's vftable, which the
// constructor below needs.
// FUNCTION: 0x004EA390 Messages::DataStream::~DataStream

// FUNCTION: 0x004EA3C0
InputStringDataStream::~InputStringDataStream()
{
}

// FUNCTION: 0x004EA430
void InputStringDataStream::ReadUInt8(unsigned char *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EA450
void InputStringDataStream::ReadInt2(int *out)
{
    StreamReadInt2(&InputStringDataStream_data, out);
}

// FUNCTION: 0x004EA470
void InputStringDataStream::ReadInt4(int *out)
{
    StreamReadInt4(&InputStringDataStream_data, out);
}

// FUNCTION: 0x004EA490
void InputStringDataStream::ReadFloat4(float *out)
{
    StreamReadFloat4(&InputStringDataStream_data, out);
}

// FUNCTION: 0x004EA4D0
void InputStringDataStream::SetText(const ECBase::ECString &text)
{
    InputStringDataStream_data.str(std::wstring(text.c_str()));
}

// FUNCTION: 0x004EA5A0 std::operator>><wchar_t,std::char_traits<wchar_t> >

// FUNCTION: 0x004EA6E0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::getline

// FUNCTION: 0x004EA8A0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::unget

// FUNCTION: 0x004EA9E0
void InputStringDataStream::ReadWChar(wchar_t *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAA00 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::operator>>(unsigned short &)

// FUNCTION: 0x004EAB70
void InputStringDataStream::ReadString(ECBase::ECString *out)
{
    wchar_t c = 0;
    InputStringDataStream_data >> c;
    if (c == L'"')
    {
        wchar_t buf[256];
        InputStringDataStream_data.getline(buf, _countof(buf), L'"');
        out->Assign(buf);
    }
    else
    {
        InputStringDataStream_data.unget();
        out->ReadFrom(InputStringDataStream_data);
    }
}

// FUNCTION: 0x004EAC00
void InputStringDataStream::ReadBool(bool *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC10
void InputStringDataStream::ReadInt16(short *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC20
void InputStringDataStream::ReadUInt16(unsigned short *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC30
void InputStringDataStream::ReadInt32(int *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC40
void InputStringDataStream::ReadUInt32(unsigned int *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC50
void InputStringDataStream::ReadFloat(float *out)
{
    InputStringDataStream_data >> *out;
}

// FUNCTION: 0x004EAC60
InputStringDataStream::InputStringDataStream()
{
}

// FUNCTION: 0x004EACC0
void InputStringDataStream::ReadLine(ECBase::ECString *out)
{
    wchar_t buf[256];
    std::wistream &input = InputStringDataStream_data;
    input.getline(buf, _countof(buf), input.widen('\n'));
    out->Assign(buf);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool InputStringDataStream::vf04()
{
    return true;
}

} // namespace Messages
