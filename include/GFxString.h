#pragma once
#include <string.h>
#include <windows.h>
#include "GTypes.h"
#include "GMemory.h"
#include "GUTF8Util.h"

// A reference-counted UTF-8 string. Copies share one buffer (pData) until one of them changes it.
class GFxString
{
    // The shared buffer: a header followed by the characters and a terminating zero.
    struct DataDesc
    {
        UPInt Size;              // bytes in use; the top bit means "every character is one byte"
        UPInt BuffSize;          // bytes allocated for characters
        volatile SInt32 RefCount;
        char Data[1];

        void AddRef() { InterlockedExchangeAdd((LONG volatile*)&RefCount, 1); }
        void Release()
        {
            if (InterlockedExchangeAdd((LONG volatile*)&RefCount, -1) - 1 == 0)
                GMemory::Free(this);
        }
        void SetSize(UPInt byteCount, bool singleByteChars);
    };

    enum { SingleByteFlagShift = sizeof(UPInt) * 8 - 1 };

    DataDesc* pData;

    static DataDesc NullData;  // the shared empty string

public:
    GFxString();
    GFxString(const char* text);
    GFxString(const char* text, UPInt byteCount);
    GFxString(const GFxString& other) : pData(other.pData) { pData->AddRef(); }
    ~GFxString() { pData->Release(); }

    const char* ToCStr() const { return pData->Data; }
    UPInt GetSize() const { return pData->Size & ~(UPInt(1) << SingleByteFlagShift); }
    bool IsEmpty() const { return GetSize() == 0; }

    UPInt GetLength() const;
    UInt32 GetCharAt(UPInt charIndex) const;
    UInt32 GetFirstCharAt(UPInt charIndex, const char** next) const;

    void Clear();
    void Resize(UPInt byteCount);
    void AppendChar(UInt32 codePoint);
    void AppendString(const wchar_t* wide, SPInt charCount = -1);
    void AppendString(const char* text, SPInt byteCount = -1);
    void Remove(UPInt charIndex, SPInt charCount = 1);
    GFxString& Insert(const char* text, UPInt charIndex, SPInt byteCount = -1);
    GFxString Substring(UPInt startChar, UPInt endChar);
    GFxString ToUpper() const;
    GFxString ToLower() const;

    void operator=(const char* text);
    void operator=(const wchar_t* wide);
    void operator=(const GFxString& other);
    void operator+=(const GFxString& other);
    void operator+=(const char* text);
    GFxString operator+(const char* text) const;
    GFxString operator+(const GFxString& other) const;
    bool operator==(const char* text) const { return strcmp(pData->Data, text) == 0; }
    int CompareNoCase(const GFxString& other) const { return CompareNoCase(pData->Data, other.ToCStr()); }

    static int __stdcall CompareNoCase(const char* a, const char* b);
    static int __stdcall CompareNoCase(const char* a, const char* b, SPInt count);
    static UPInt __stdcall BernsteinHashFunction(const void* data, UPInt size, UPInt seed);
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* data, UPInt size, UPInt seed);
    static void EscapeSpecialHTML(const char* text, UPInt byteCount, GFxString* escaped);
    static void UnescapeSpecialHTML(const char* text, UPInt byteCount, GFxString* unescaped);

private:
    DataDesc* AllocNewNode(UPInt allocBytes, int refCount, UPInt byteCount, bool singleByteChars);
    void ResizeInternal(UPInt byteCount, bool singleByteChars);
    void InternalRemove(UPInt charIndex, SPInt charCount);

    // Copies count bytes and terminates the copy.
    void CopyTerminated(char* dest, const char* src, UPInt count)
    {
        memcpy(dest, src, count);
        dest[count] = 0;
    }
};

// A growable wide-character buffer; it may start in caller-provided storage (Reserved), never freed by it.
class GFxWStringBuffer
{
public:
    struct ReserveHeader
    {
        wchar_t* pBuffer;
        UPInt Size;

        ReserveHeader() : pBuffer(0), Size(0) {}
        ReserveHeader(wchar_t* buffer, UPInt size) : pBuffer(buffer), Size(size) {}
    };

private:
    wchar_t* pText;
    UPInt Length;
    ReserveHeader Reserved;

public:
    GFxWStringBuffer() : pText(0), Length(0), Reserved(0, 0) {}
    GFxWStringBuffer(const ReserveHeader& reserve) : pText(reserve.pBuffer), Length(0), Reserved(reserve) {}
    ~GFxWStringBuffer();

    bool Resize(UPInt length);
    void SetString(const wchar_t* text, UPInt length = ~UPInt(0));
    void StripTrailingNewLines();

    const wchar_t* ToWStr() const { return pText ? pText : L""; }
    UPInt GetLength() const { return Length; }
    wchar_t* GetBuffer() const { return pText; }
};
