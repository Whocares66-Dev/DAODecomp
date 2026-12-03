#include "WideStringStream.h"

// FUNCTION: 0x00454F20
WideStringStream *WideStringStream::WideIostreamClearAndWrite(const wchar_t *text)
{
    stream.clear();
    std::operator<<(stream, text);
    return this;
}

// FUNCTION: 0x004D2660
ECBase::ECString WideStringStream::str() const
{
    ECBase::ECString text;
    text.Assign(stream.str().c_str());
    return text;
}

// NONMATCHING: 9 bytes differ; the exe forwards with one jmp to peek (0x004D2870) and leaves ax unextended, ours calls peek and zero-extends
// FUNCTION: 0x004D29C0
int WideStringStream::FUN_004D29C0()
{
    return stream.peek();
}

// FUNCTION: 0x004D29D0
bool WideStringStream::AtEnd()
{
    bool atEnd;
    if (stream.eof())
        atEnd = true;
    else
        atEnd = (wint_t)FUN_004D29C0() == WEOF;
    return atEnd;
}

// FUNCTION: 0x004D2A30
WideStringStream *WideStringStream::GetLine(ECBase::ECString &line)
{
    std::getline(stream, line, stream.widen(L'\n'));
    return this;
}

// FUNCTION: 0x004D2A20
WideStringStream::WideStringStream()
{
}

// FUNCTION: 0x0050F440
WideStringStream *WideStringStream::ResetWideStringStream(ECBase::ECString text)
{
    stream.clear();
    std::wostream &os = stream;
    text.WriteTo(os);
    return this;
}
