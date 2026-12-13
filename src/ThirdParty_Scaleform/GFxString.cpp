// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFunctions.h"
// GFxString: reference-counted UTF-8 strings, and GFxWStringBuffer, a growable
// wide-character buffer.
#include <ctype.h>
#include <wctype.h>
#include "GFxString.h"
#include "GStd.h"

static const UPInt SingleByteFlag = UPInt(1) << GFxString::Flag_LengthIsSizeShift;

GFxString::DataDesc GFxString::NullData = {SingleByteFlag, 0, 1, {0}};

// FUNCTION: 0x0090EE90
static UPInt RoundUp(UPInt count)
{
    return 2 * count;
}

// Character count. Strings found to hold only single-byte characters remember
// it in the size's top bit, so the UTF-8 scan runs at most once.
// FUNCTION: 0x0090EEA0
UPInt GFxString::GetLength() const
{
    const UPInt bytes = GetSize();
    if (pData->Size & SingleByteFlag)
        return bytes;

    const UPInt chars = GUTF8Util::GetLength(pData->Data, GetSize());
    if (chars == GetSize())
        pData->Size |= SingleByteFlag;
    return chars;
}

// The character at charIndex (0 past the end).
// FUNCTION: 0x0090EEE0
UInt32 GFxString::GetCharAt(UPInt charIndex) const
{
    SPInt remaining = charIndex;
    const char *cursor = ToCStr();
    UInt32 ch;
    do
    {
        ch = GUTF8Util::DecodeNextChar(&cursor);
        --remaining;
        if (ch == 0)
            return ch;
    } while (remaining >= 0);
    return ch;
}

// The character at charIndex, and where the next one starts.
// FUNCTION: 0x0090EF10
UInt32 GFxString::GetFirstCharAt(UPInt charIndex, const char **next) const
{
    SPInt remaining = charIndex;
    const char *cursor = ToCStr();
    UInt32 ch;
    do
    {
        ch = GUTF8Util::DecodeNextChar(&cursor);
        --remaining;
        if (ch == 0)
            return ch;
    } while (remaining >= 0);
    *next = cursor;
    return ch;
}

// FUNCTION: 0x0090EF50
UInt32 GFxString::GetNextChar(const char **offset) const
{
    return GUTF8Util::DecodeNextChar(offset);
}

// FUNCTION: 0x0090EF60
void GFxString::DataDesc::SetSize(UPInt byteCount, bool singleByteChars)
{
    Size = byteCount;
    if (singleByteChars)
        Size |= SingleByteFlag;
}

// Makes room for byteCount bytes in a buffer this string owns alone,
// reallocating only when it is too small.
// FUNCTION: 0x0090EF80
void GFxString::ResizeInternal(UPInt byteCount, bool singleByteChars)
{
    if (byteCount < pData->BuffSize)
    {
        pData->SetSize(byteCount, singleByteChars);
        return;
    }
    UPInt capacity = RoundUp(byteCount);
    pData = static_cast<DataDesc *>(GMemory::Realloc(pData, sizeof(DataDesc) + capacity));
    pData->BuffSize = capacity;
    pData->SetSize(byteCount, singleByteChars);
}

// A fresh buffer with room for allocBytes characters.
// FUNCTION: 0x0090EFD0
GFxString::DataDesc *GFxString::AllocNewNode(UPInt allocBytes, int refCount, UPInt byteCount, bool singleByteChars)
{
    DataDesc *node = static_cast<DataDesc *>(GMemory::Alloc(sizeof(DataDesc) + allocBytes));
    node->RefCount = refCount;
    node->BuffSize = allocBytes;
    node->SetSize(byteCount, singleByteChars);
    return node;
}

// FUNCTION: 0x0090F000
int GFxString::CompareNoCase(const char *a, const char *b)
{
    return gfc_stricmp(a, b);
}

// Case-insensitive comparison of at most count characters of a with b.
// FUNCTION: 0x0090F020
int GFxString::CompareNoCase(const char *a, const char *b, SPInt count)
{
    if (count)
    {
        int ca, cb;
        SPInt fullCount = count;
        const char *bStart = b;
        do
        {
            ca = tolower(*a++);
            cb = tolower(*b++);
        } while (--count && ca && ca == cb && *b != 0);

        if (ca == cb && (count != 0 || *b != 0))
        {
            return fullCount - SPInt(strlen(bStart));
        }
        return ca - cb;
    }
    else
        return -int(strlen(b));
}

// Bernstein's hash, over the bytes from last to first.
// FUNCTION: 0x0090F0D0
UPInt GFxString::BernsteinHashFunction(const void *data, UPInt size, UPInt seed)
{
    const UByte *bytes = static_cast<const UByte *>(data);
    UPInt hash = seed;
    while (size > 0)
    {
        size--;
        hash = (hash * 33) ^ bytes[size];
    }
    return hash;
}

// The same hash, ignoring case.
// FUNCTION: 0x0090F100
UPInt GFxString::BernsteinHashFunctionCIS(const void *data, UPInt size, UPInt seed)
{
    const UByte *bytes = static_cast<const UByte *>(data);
    UPInt hash = seed;
    while (size > 0)
    {
        size--;
        hash = (hash * 33) ^ tolower(bytes[size]);
    }
    return hash;
}

// FUNCTION: 0x0090F140
GFxWStringBuffer::~GFxWStringBuffer()
{
    if (pText != Reserved.pBuffer && pText)
        GMemory::Free(pText);
}

// Sets the length; growing past the reserved storage moves the text to the
// heap.
// FUNCTION: 0x0090F160
bool GFxWStringBuffer::Resize(UPInt length)
{
    if (length > Length && length >= Reserved.Size)
    {
        wchar_t *grown = static_cast<wchar_t *>(GMemory::Alloc(sizeof(wchar_t) * (length + 1)));
        if (grown)
        {
            if (pText)
                memcpy(grown, pText, (Length + 1) * sizeof(wchar_t));
            grown[length] = 0;
            if (pText != Reserved.pBuffer && pText)
                GMemory::Free(pText);
            pText = grown;
            Length = length;
            return true;
        }
        return false;
    }
    if (pText)
        pText[length] = 0;
    Length = length;
    return true;
}

// Copies length characters of text (all of it when length is ~0).
// FUNCTION: 0x0090F1E0
void GFxWStringBuffer::SetString(const wchar_t *text, UPInt length)
{
    if (length == ~UPInt(0))
        length = gfc_wcslen(text);
    if (Resize(length) && length)
        memcpy(pText, text, (length + 1) * sizeof(wchar_t));
}

// Removes line breaks from the end of the text.
// FUNCTION: 0x0090F230
void GFxWStringBuffer::StripTrailingNewLines()
{
    SPInt end = SPInt(Length);
    if (end > 0 && pText[end - 1] == 0)
        --end;
    for (SPInt i = end - 1; i >= 0 && (pText[i] == '\n' || pText[i] == '\r'); --i)
    {
        --Length;
        pText[i] = 0;
    }
}

// FUNCTION: 0x0090F280
GFxString::GFxString()
{
    pData = &NullData;
    pData->AddRef();
}

// FUNCTION: 0x0090F2A0
GFxString::GFxString(const char *text)
{
    if (!text)
    {
        pData = &NullData;
        pData->AddRef();
        return;
    }
    UPInt bytes = strlen(text);
    pData = static_cast<DataDesc *>(GMemory::Alloc(sizeof(DataDesc) + bytes));
    memcpy(pData->Data, text, bytes);
    pData->Data[bytes] = 0;
    pData->RefCount = 1;
    pData->Size = bytes;
    pData->BuffSize = bytes;
}

// FUNCTION: 0x0090F320
GFxString::GFxString(const char *text, UPInt byteCount)
{
    if (!text)
    {
        pData = &NullData;
        pData->AddRef();
        return;
    }
    pData = static_cast<DataDesc *>(GMemory::Alloc(sizeof(DataDesc) + byteCount));
    memcpy(pData->Data, text, byteCount);
    pData->Data[byteCount] = 0;
    pData->RefCount = 1;
    pData->Size = byteCount;
    pData->BuffSize = byteCount;
}

// Sets the byte size: a sole owner truncates or grows in place; a shared buffer
// is copied first.
// FUNCTION: 0x0090F390
void GFxString::Resize(UPInt byteCount)
{
    if (pData->RefCount == 1)
    {
        if (byteCount < GetSize())
        {
            pData->Data[byteCount] = 0;
            pData->SetSize(byteCount, false);
        }
        else if (byteCount > pData->BuffSize)
        {
            UPInt capacity = RoundUp(byteCount);
            pData = static_cast<DataDesc *>(GMemory::Realloc(pData, sizeof(DataDesc) + capacity));
            pData->BuffSize = capacity;
            pData->SetSize(byteCount, false);
        }
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(byteCount), 1, byteCount);
        copy(fresh->Data, ToCStr(), byteCount);
        pData->Release();
        pData = fresh;
    }
}

// Appends one character, encoded as UTF-8.
// FUNCTION: 0x0090F450
void GFxString::AppendChar(UInt32 codePoint)
{
    char encoded[8];
    const UPInt start = 0;
    UPInt oldSize = GetSize();

    SPInt end = 0;
    GUTF8Util::EncodeChar(encoded, &end, codePoint);
    UPInt added = end - start;
    encoded[added] = 0;
    UPInt newSize = oldSize + added;

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, false);
        copy(pData->Data + oldSize, encoded, added);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize);
        copy(fresh->Data, ToCStr(), GetSize());
        copy(fresh->Data + GetSize(), encoded, added);
        pData->Release();
        pData = fresh;
    }
}

// Appends a wide string, converted to UTF-8 (charCount -1: up to its
// terminator).
// FUNCTION: 0x0090F560
void GFxString::AppendString(const wchar_t *wide, SPInt charCount)
{
    if (!wide)
        return;

    SPInt addedBytes = GUTF8Util::GetEncodeStringSize(wide, charCount);
    UPInt oldSize = GetSize();
    UPInt newSize = addedBytes + oldSize;

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, false);
        GUTF8Util::EncodeString(pData->Data + oldSize, wide, charCount);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize);
        copy(fresh->Data, ToCStr(), oldSize);
        GUTF8Util::EncodeString(fresh->Data + oldSize, wide, charCount);
        pData->Release();
        pData = fresh;
    }
}

// Appends byteCount bytes of UTF-8 text (-1: up to its terminator).
// FUNCTION: 0x0090F610
void GFxString::AppendString(const char *text, SPInt byteCount)
{
    if (!text || !byteCount)
        return;
    if (byteCount == -1)
        byteCount = strlen(text);

    UPInt oldSize = GetSize();
    UPInt newSize = byteCount + oldSize;

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, false);
        copy(pData->Data + oldSize, text, byteCount);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize);
        copy(fresh->Data, ToCStr(), oldSize);
        copy(fresh->Data + oldSize, text, byteCount);
        pData->Release();
        pData = fresh;
    }
}

// Assigns UTF-8 text; a null pointer assigns the empty string.
// FUNCTION: 0x0090F6E0
void GFxString::operator=(const char *text)
{
    text = text ? text : "";
    UPInt byteCount = strlen(text);

    if (pData->RefCount == 1)
    {
        ResizeInternal(byteCount, false);
        memcpy(pData->Data, text, strlen(text) + 1);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(byteCount), 1, byteCount);
        copy(fresh->Data, text, byteCount);
        pData->Release();
        pData = fresh;
    }
}

// Assigns a wide string, converted to UTF-8; a null pointer assigns the empty
// string.
// FUNCTION: 0x0090F7A0
void GFxString::operator=(const wchar_t *wide)
{
    wide = wide ? wide : L"";
    UPInt byteCount = GUTF8Util::GetEncodeStringSize(wide);

    if (pData->RefCount == 1)
    {
        ResizeInternal(byteCount, false);
        GUTF8Util::EncodeString(pData->Data, wide);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(byteCount), 1, byteCount);
        GUTF8Util::EncodeString(fresh->Data, wide);
        pData->Release();
        pData = fresh;
    }
}

// Shares the other string's buffer.
// FUNCTION: 0x0090F830
void GFxString::operator=(const GFxString &other)
{
    other.pData->AddRef();
    pData->Release();
    pData = other.pData;
}

// Appends another string; the result keeps the single-byte flag when both had
// it.
// FUNCTION: 0x0090F880
void GFxString::operator+=(const GFxString &other)
{
    UPInt addedBytes = other.GetSize();
    UPInt oldSize = GetSize();
    UPInt newSize = addedBytes + oldSize;
    bool singleByteChars = (other.pData->Size & pData->Size & SingleByteFlag) == SingleByteFlag;

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, singleByteChars);
        copy(pData->Data + oldSize, other.ToCStr(), addedBytes);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize, singleByteChars);
        copy(fresh->Data, ToCStr(), oldSize);
        copy(fresh->Data + oldSize, other.ToCStr(), other.GetSize());
        pData->Release();
        pData = fresh;
    }
}

// Appends UTF-8 text; a null pointer appends nothing.
// FUNCTION: 0x0090F970
void GFxString::operator+=(const char *text)
{
    text = text ? text : "";
    UPInt addedBytes = strlen(text);
    UPInt oldSize = GetSize();
    UPInt newSize = addedBytes + oldSize;

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, false);
        copy(pData->Data + oldSize, text, addedBytes);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize);
        copy(fresh->Data, ToCStr(), oldSize);
        copy(fresh->Data + oldSize, text, addedBytes);
        pData->Release();
        pData = fresh;
    }
}

// FUNCTION: 0x0090FA40
GFxString GFxString::operator+(const char *text) const
{
    text = text ? text : "";
    GFxString sum = *this;
    sum += text;
    return sum;
}

// FUNCTION: 0x0090FA80
GFxString GFxString::operator+(const GFxString &other) const
{
    GFxString sum = *this;
    sum += other;
    return sum;
}

// Removes charCount characters at charIndex from a buffer this string owns
// alone.
// FUNCTION: 0x0090FAB0
void GFxString::InternalRemove(UPInt charIndex, SPInt charCount)
{
    UPInt length = GetLength();
    if ((SPInt)(length - charIndex) < charCount)
        return;

    if (length == 1)
    {
        GMemory::Free(pData);
        pData = &NullData;
        pData->AddRef();
        return;
    }

    if (pData->Size & SingleByteFlag)
    {
        memcpy(pData->Data + charIndex, pData->Data + charIndex + charCount, GetSize() - charIndex - charCount + 1);
        pData->Size -= charCount;
        return;
    }

    const UPInt from = GetByteIndex(charIndex);
    const UPInt to = GetByteIndex(charIndex + charCount);
    if (to == from)
        return;
    const UPInt removed = to - from;
    memcpy(pData->Data + from, pData->Data + from + removed, GetSize() - to + 1);
    pData->Size -= removed;
}

// Characters [startChar, endChar) as a new string; empty if endChar is past the
// end.
// FUNCTION: 0x0090FB90
GFxString GFxString::Substring(UPInt startChar, UPInt endChar)
{
    if (endChar > GetLength())
        return NULL; // The UTF-8 constructor maps null to NullData.

    if (pData->Size & SingleByteFlag)
    {
        GFxString part(ToCStr() + startChar, endChar - startChar);
        return part;
    }

    const UPInt from = GetByteIndex(startChar);
    const UPInt to = GetByteIndex(endChar);
    GFxString part(ToCStr() + from, to - from);
    return part;
}

// FUNCTION: 0x0090FC30
void GFxString::Clear()
{
    NullData.AddRef();
    pData->Release();
    pData = &NullData;
}

// FUNCTION: 0x0090FC70
GFxString GFxString::ToUpper() const
{
    const char *cursor = ToCStr();
    GFxString result;
    while (UInt32 ch = GUTF8Util::DecodeNextChar(&cursor))
        result.AppendChar(towupper(wchar_t(ch)));
    return result;
}

// FUNCTION: 0x0090FCC0
GFxString GFxString::ToLower() const
{
    const char *cursor = ToCStr();
    GFxString result;
    while (UInt32 ch = GUTF8Util::DecodeNextChar(&cursor))
        result.AppendChar(towlower(wchar_t(ch)));
    return result;
}

// Inserts byteCount bytes of text (-1: up to its terminator) before character
// charIndex.
// FUNCTION: 0x0090FD10
GFxString &GFxString::Insert(const char *text, UPInt charIndex, SPInt byteCount)
{
    UPInt addedBytes = (byteCount < 0) ? strlen(text) : byteCount;
    UPInt oldSize = GetSize();
    UPInt newSize = oldSize + addedBytes;
    UPInt at;

    if (pData->Size & SingleByteFlag)
        at = charIndex;
    else
        at = GetByteIndex(charIndex);

    if (pData->RefCount == 1)
    {
        ResizeInternal(newSize, false);
        char *buffer = pData->Data;
        memmove(buffer + at + addedBytes, buffer + at, oldSize - at + 1);
        memcpy(buffer + at, text, addedBytes);
    }
    else
    {
        DataDesc *fresh = AllocNewNode(RoundUp(newSize), 1, newSize);
        copy(fresh->Data, ToCStr(), GetSize());
        char *buffer = fresh->Data;
        memmove(buffer + at + addedBytes, buffer + at, oldSize - at + 1);
        memcpy(buffer + at, text, addedBytes);
        pData->Release();
        pData = fresh;
    }
    return *this;
}

// Appends text to escaped with the characters HTML gives a meaning (< > " ' &)
// written as entities.
// FUNCTION: 0x0090FE40
void GFxString::EscapeSpecialHTML(const char *text, UPInt /*byteCount*/, GFxString *escaped)
{
    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&text)) != 0)
    {
        if (ch == '<')
            escaped->AppendString("&lt;", 4);
        else if (ch == '>')
            escaped->AppendString("&gt;", 4);
        else if (ch == '"')
            escaped->AppendString("&quot;", 6);
        else if (ch == '\'')
            escaped->AppendString("&apos;", 6);
        else if (ch == '&')
            escaped->AppendString("&amp;", 5);
        else
            escaped->AppendChar(ch);
    }
}

// Appends text to unescaped, turning the first of those entities back into its
// character (and stopping there).
// FUNCTION: 0x0090FED0
void GFxString::UnescapeSpecialHTML(const char *text, UPInt /*byteCount*/, GFxString *unescaped)
{
    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&text)) != 0)
    {
        if (ch == '&')
        {
            if (strncmp(text, "quot;", 5) == 0)
            {
                unescaped->AppendChar('"');
                return;
            }
            if (strncmp(text, "apos;", 5) == 0)
            {
                unescaped->AppendChar('\'');
                return;
            }
            if (strncmp(text, "amp;", 4) == 0)
            {
                unescaped->AppendChar('&');
                return;
            }
            if (strncmp(text, "lt;", 3) == 0)
            {
                unescaped->AppendChar('<');
                return;
            }
            if (strncmp(text, "gt;", 3) == 0)
            {
                unescaped->AppendChar('>');
                return;
            }
            unescaped->AppendChar(ch);
        }
        else
            unescaped->AppendChar(ch);
    }
}

// Removes charCount characters at charIndex, copying a shared buffer first.
// FUNCTION: 0x0090FFD0
void GFxString::Remove(UPInt charIndex, SPInt charCount)
{
    bool singleByteChars = (pData->Size & SingleByteFlag) == SingleByteFlag;
    if (pData->RefCount == 1)
    {
        InternalRemove(charIndex, charCount);
        return;
    }
    UPInt bytes = GetSize();
    UPInt capacity = pData->BuffSize;
    DataDesc *fresh = AllocNewNode(capacity, 1, bytes, singleByteChars);
    copy(fresh->Data, ToCStr(), GetSize());
    pData->Release();
    pData = fresh;
    InternalRemove(charIndex, charCount);
}
