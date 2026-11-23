#pragma once
#include "GTypes.h"

// UTF-8 helpers: lengths count characters, sizes count bytes; a length of -1 means "up to the terminator".
class GUTF8Util
{
public:
    static SPInt __stdcall GetLength(const char* text, SPInt byteCount = -1);
    static UInt32 __stdcall GetCharAt(SPInt charIndex, const char* text, SPInt byteCount = -1);
    static SPInt __stdcall GetByteIndex(SPInt charIndex, const char* text, SPInt byteCount = -1);
    static SPInt __stdcall GetEncodeStringSize(const wchar_t* wide, SPInt charCount = -1);
    static void __stdcall EncodeString(char* out, const wchar_t* wide, SPInt charCount = -1);
    static void __stdcall DecodeString(wchar_t* out, const char* text, SPInt byteCount = -1);
    static int __stdcall GetEncodeCharSize(UInt32 codePoint);
    static void __stdcall EncodeChar(char* out, SPInt* offset, UInt32 codePoint);
    static UInt32 __stdcall DecodeNextChar(const char** cursor);
};
