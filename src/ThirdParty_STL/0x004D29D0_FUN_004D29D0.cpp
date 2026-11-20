#include <istream>

unsigned short __fastcall FUN_004D29C0(std::basic_istream<wchar_t>* stream);

// Tests eof or a WEOF result from the stream operation.
// FUNCTION: 0x004D29D0
unsigned char __fastcall FUN_004D29D0(std::basic_istream<wchar_t>* stream) {
    if (!stream->eof())
        return FUN_004D29C0(stream) == WEOF;
    return true;
}
