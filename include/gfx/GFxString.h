#ifndef INC_GFxString_H
#define INC_GFxString_H

#include "GTypes.h"
#include "GTLTypes.h"
#include "GUTF8Util.h"
#include "GAtomic.h"
#include <string.h>
#include "GStd.h"

class GFxString
{
  private:
    struct DataDesc
    {

        UPInt Size;
        UPInt BuffSize;
        volatile SInt32 RefCount;
        char Data[1];

        void AddRef()
        {
            GAtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, 1);
        }

        void Release()
        {
            if ((GAtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                GFREE(this);
        }

        void SetSize(UPInt size, bool flag);
    };

    DataDesc *pData;

  public:
    GFxString(const char *data);
    GFxString(const char *data, UPInt buflen);
    explicit GFxString(const wchar_t *data);
    GFxString();

    static DataDesc NullData;

    enum FlagConstants
    {

        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };

    GFxString(const GFxString &srcArg)
    {
        pData = srcArg.pData;
        pData->AddRef();
    }

    ~GFxString()
    {
        pData->Release();
    }

    void Clear();

    operator const char *() const
    {
        return pData->Data;
    }

    const char *ToCStr() const
    {
        return pData->Data;
    }

    UPInt GetSize() const
    {
        return pData->Size & ~(UPInt(1) << Flag_LengthIsSizeShift);
    }

    bool IsEmpty() const
    {
        return GetSize() == 0;
    }

    UPInt GetLength() const;

    UInt32 GetCharAt(UPInt index) const;
    UInt32 GetFirstCharAt(UPInt index, const char **offset) const;
    UInt32 GetNextChar(const char **offset) const;

    void AppendChar(UInt32 ch);

    void AppendString(const wchar_t *pstr, SPInt len = -1);
    void AppendString(const char *putf8str, SPInt utf8StrSz = -1);

    void Resize(UPInt _size);

    void Remove(UPInt posAt, SPInt len = 1);

    GFxString Substring(UPInt start, UPInt end);

    GFxString ToUpper() const;
    GFxString ToLower() const;

    GFxString &Insert(const char *substr, UPInt posAt, SPInt len = -1);

    UPInt InsertCharAt(UInt32 c, UPInt posAt);

    GFxString &Insert(const UInt32 *substr, UPInt posAt, SPInt len = -1);

    UPInt GetByteIndex(UPInt indexArg) const
    {
        return (UPInt)GUTF8Util::GetByteIndex(indexArg, pData->Data);
    }

    static int GSTDCALL CompareNoCase(const char *a, const char *b);
    static int GSTDCALL CompareNoCase(const char *a, const char *b, SPInt len);

    static size_t GSTDCALL BernsteinHashFunctionCIS(const void *pdataIn, size_t size, size_t seed = 5381);

    static size_t GSTDCALL BernsteinHashFunction(const void *pdataIn, size_t size, size_t seed = 5381);

    static void EscapeSpecialHTML(const char *psrc, UPInt length, GFxString *pescapedStr);
    static void UnescapeSpecialHTML(const char *psrc, UPInt length, GFxString *punescapedStr);

    void operator=(const char *str);
    void operator=(const wchar_t *str);
    void operator=(const GFxString &src);

    void operator+=(const GFxString &src);
    void operator+=(const char *src);
    void operator+=(const wchar_t *src);
    void operator+=(char str);
    GFxString operator+(const char *str) const;
    GFxString operator+(const GFxString &src) const;

    bool operator==(const GFxString &strArg) const
    {
        return (gfc_strcmp(pData->Data, strArg.pData->Data) == 0);
    }

    bool operator!=(const GFxString &strArg) const
    {
        return !operator==(strArg);
    }

    bool operator==(const char *strArg) const
    {
        return gfc_strcmp(pData->Data, strArg) == 0;
    }

    bool operator!=(const char *strArg) const
    {
        return !operator==(strArg);
    }

    bool operator<(const char *strArg) const
    {
        return gfc_strcmp(pData->Data, strArg) < 0;
    }

    bool operator<(const GFxString &strArg) const
    {
        return *this < strArg.pData->Data;
    }

    bool operator>(const char *strArg) const
    {
        return gfc_strcmp(pData->Data, strArg) > 0;
    }

    bool operator>(const GFxString &strArg) const
    {
        return *this > strArg.pData->Data;
    }

    int CompareNoCase(const char *strArg) const
    {
        return CompareNoCase(pData->Data, strArg);
    }
    int CompareNoCase(const GFxString &strArg) const
    {
        return CompareNoCase(pData->Data, strArg.ToCStr());
    }

    char &operator[](int indexArg) const
    {
        GASSERT(indexArg >= 0 && (UPInt)indexArg < GetSize());
        return pData->Data[indexArg];
    }
    char &operator[](UPInt indexArg) const
    {
        GASSERT(indexArg < GetSize());
        return pData->Data[indexArg];
    }

    struct NoCaseKey
    {
        const GFxString *pStr;
        NoCaseKey(const GFxString &strArg) : pStr(&strArg) {};
    };

    bool operator==(const NoCaseKey &strKeyArg) const
    {
        return (CompareNoCase(ToCStr(), strKeyArg.pStr->ToCStr()) == 0);
    }
    bool operator!=(const NoCaseKey &strKeyArg) const
    {
        return !(CompareNoCase(ToCStr(), strKeyArg.pStr->ToCStr()) == 0);
    }

    struct HashFunctor
    {
        size_t operator()(const GFxString &dataArg) const
        {
            size_t sizeVar = dataArg.GetSize();
            return GFxString::BernsteinHashFunction((const char *)dataArg, sizeVar);
        }
    };

    struct NoCaseHashFunctor
    {
        size_t operator()(const GFxString &dataArg) const
        {
            size_t sizeVar = dataArg.GetSize();
            return GFxString::BernsteinHashFunctionCIS((const char *)dataArg, sizeVar);
        }
        size_t operator()(const NoCaseKey &dataArg) const
        {
            size_t sizeVar = dataArg.pStr->GetSize();
            return GFxString::BernsteinHashFunctionCIS((const char *)dataArg.pStr->ToCStr(), sizeVar);
        }
    };

  private:
    DataDesc *AllocNewNode(UPInt newSizeRounded, int refCount, UPInt newSize, bool flag = false);

    void copy(char *destArg, const char *srcArg, UPInt sizeArg)
    {
        memcpy(destArg, srcArg, sizeArg);
        destArg[sizeArg] = 0;
    }

    void ResizeInternal(UPInt size, bool flag);

    void InternalRemove(UPInt posAt, SPInt len = 1);
};

class GFxWStringBuffer
{
  public:
    struct ReserveHeader
    {
        wchar_t *pBuffer;
        UPInt Size;

        ReserveHeader() : pBuffer(0), Size(0)
        {
        }
        ReserveHeader(wchar_t *bufferArg, UPInt sizeArg) : pBuffer(bufferArg), Size(sizeArg)
        {
        }
        ReserveHeader(const ReserveHeader &otherArg) : pBuffer(otherArg.pBuffer), Size(otherArg.Size)
        {
        }
    };

    template <unsigned int size> struct Reserve : public ReserveHeader
    {
        wchar_t Buffer[size];
        Reserve() : ReserveHeader(Buffer, size)
        {
        }
    };

  private:
    wchar_t *pText;
    UPInt Length;
    ReserveHeader Reserved;

  public:
    GFxWStringBuffer() : pText(0), Length(0), Reserved(0, 0)
    {
    }
    GFxWStringBuffer(const ReserveHeader &reserveArg) : pText(reserveArg.pBuffer), Length(0), Reserved(reserveArg)
    {
    }
    GFxWStringBuffer(const GFxWStringBuffer &other);

    ~GFxWStringBuffer();

    bool Resize(UPInt size);

    void Clear()
    {
        Resize(0);
    }

    inline const wchar_t *ToWStr() const
    {
        return (pText != 0) ? pText : L"";
    }
    inline UPInt GetLength() const
    {
        return Length;
    }
    inline wchar_t *GetBuffer() const
    {
        return pText;
    }

    inline wchar_t operator[](UPInt indexArg) const
    {
        GASSERT(pText && (indexArg <= Length));
        return pText[indexArg];
    }
    inline wchar_t &operator[](UPInt indexArg)
    {
        GASSERT(pText && (indexArg <= Length));
        return pText[indexArg];
    }

    GFxWStringBuffer &operator=(const GFxWStringBuffer &buff);
    GFxWStringBuffer &operator=(const GFxString &str);
    GFxWStringBuffer &operator=(const wchar_t *pstr);
    GFxWStringBuffer &operator=(const char *putf8str);

    void ResizeInternal(UPInt _size, bool flag = false);

    void SetString(const wchar_t *pstr, UPInt length = GFC_MAX_UPINT);
    void StripTrailingNewLines();
};

template <int sz> class GFxWString_Reserve
{
  protected:
    GFxWStringBuffer::Reserve<sz> Res;
};

template <int sz> class GFxWStringBufferReserve : GFxWString_Reserve<sz>, public GFxWStringBuffer
{
  public:
    GFxWStringBufferReserve(const char *putf8str)
        : GFxWString_Reserve<sz>(), GFxWStringBuffer(GFxWString_Reserve<sz>::Res)
    {
        GFxWStringBuffer::operator=(putf8str);
    }
    GFxWStringBufferReserve(const GFxString &str)
        : GFxWString_Reserve<sz>(), GFxWStringBuffer(GFxWString_Reserve<sz>::Res)
    {
        GFxWStringBuffer::operator=(str);
    }
};

#endif
