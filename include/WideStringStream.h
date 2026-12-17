#pragma once

// The engine's string-stream wrapper. The class name is INFERRED: nothing in
// the exe names it; the library's free name ResetWideStringStream (0x0050F440)
// is the string insertion member, taking the stream in ecx and returning it in eax.
// - 0x004D2A20 is `push 1; push 3; mov esi,ecx; call
// basic_stringstream(openmode, vbase flag); mov eax,esi; ret`:
//   an out-of-line default constructor building one std::wstringstream (in|out)
//   as a complete object at +0, with no virtual base of its own (no flag
//   argument, plain ret), so the stream is a member, not a base.
// - 0x004D2640 is its destructor (identical code to, and folded with, the
// stream's `vbase destructor').
// - Its users keep it 0x88 bytes on the stack and pass it in ecx to 0x0050F440,
// then by address to the readers.
#include <sstream>
#include "ECBase/ECString.h"

// VC8 only extracts unsigned char directly on narrow streams.
// The engine reads an unsigned integer on wide streams and stores its low byte.
std::wistream &__cdecl operator>>(std::wistream &stream, unsigned char &value); // 0x004D29F0

class WideStringStream
{
  public:
    WideStringStream();  // 0x004D2A20
    ~WideStringStream(); // 0x004D2640
    // 0x0050F440: clears the stream state, writes text into it (through
    // ECString's unnamed member 0x004C4BC0) and returns this; the string is
    // passed by value (ret 0x1C).
    WideStringStream &ResetWideStringStream(ECBase::ECString text);
    WideStringStream *WideIostreamClearAndWrite(const wchar_t *text); // 0x00454F20
    // Clears the stream state and writes the value, by value. Mostly inline in
    // the exe (GameModeDialog::AddResponse 0x00690810 builds its "(" and ") "
    // this way, around the out-of-line ECString insertion, in one chained
    // expression); two copies are out of line (__thiscall, ret 4): const char *
    // at 0x00520660 and unsigned long at 0x00705A30 (CCObject::StepCommands
    // 0x0073D320 calls both).
    template <class T> WideStringStream &operator<<(T value)
    {
        stream.clear();
        stream << value;
        return *this;
    }
    // 0x004D2660: the stream's text as an ECString (default-constructed, then
    // Assign(stream.str().c_str())).
    ECBase::ECString str() const;
    // 0x004D29D0 (unnamed upstream; name INFERRED): __thiscall, true when the
    // stream's eof bit is set or the next character is WEOF (`test [vbase+8],1`,
    // then a peek compared with 0xFFFF); Joint::SetProperty 0x0083A760.
    bool AtEnd();
    WideStringStream *GetLine(ECBase::ECString &line); // 0x004D2A30: std::getline on the stream, returns this
    // 0x004D29C0 (std::wistream::peek thunk): __thiscall on the wrapper, one `jmp
    // 0x004D2870` (std::wistream::peek); AtEnd calls it (0x004D29DD) and
    // compares ax with WEOF; XML parsers pass its wint_t result to iswdigit.
    wint_t Peek();
    // 0x004D29A0: get(wchar_t &) on the stream (its body expanded: get(), the character stored unless WEOF),
    // returns the stream; out of line like Peek, so the XML readers call it in their scanning loops.
    std::wistream &Get(wchar_t &ch);

    std::wstringstream stream;
};
