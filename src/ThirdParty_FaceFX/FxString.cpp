#include "PCH/FaceFXPCH.h"
#include <iosfwd>
#include <new>
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"

template <class T> __forceinline OC3Ent::Face::FxArrayBase<T>::FxArrayBase(const FxArrayBase &src, CopyContents)
{
    CopyFxStringBuffer(*this, src);
}

// FUNCTION: 0x00A08C90 OC3Ent::Face::FxArrayBase<char>::FxArrayBase
template OC3Ent::Face::FxArrayBase<char>::FxArrayBase(const FxArrayBase &);

// The string contains only its buffer, so this copy constructor folds with the buffer copy.
OC3Ent::Face::FxString::FxString(const FxArrayBase<char> &source) : buf(source, FxArrayBase<char>::CopyContents())
{
}

// FUNCTION: 0x00A08CF0
OC3Ent::Face::FxString &OC3Ent::Face::FxString::operator=(const FxString &source)
{
    FxArrayBase<char> pending(source.buf);
    char *oldData = static_cast<char *volatile &>(buf.data);
    buf.data = pending.data;
    unsigned oldSize = buf.size;
    buf.size = pending.size;
    buf.length = pending.length;
    pending.data = oldData;
    pending.size = oldSize;
    return *this;
}

// FUNCTION: 0x00A08D30
bool FUN_00A08D30(OC3Ent::Face::FxString &a, OC3Ent::Face::FxString &b)
{
    unsigned int count = a.buf.length;
    if (count == b.buf.length)
    {
        if (!b.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = b.buf.data;
            b.buf.data = p;
            unsigned int capacity = b.buf.size;
            b.buf.size = 16;
            (volatile unsigned &)b.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        b.buf.data[b.buf.length] = 0;
        char *data = b.buf.data;
        if (!a.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = a.buf.data;
            a.buf.data = p;
            unsigned int capacity = a.buf.size;
            a.buf.size = 16;
            (volatile unsigned &)a.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        a.buf.data[a.buf.length] = 0;
        return !std::char_traits<char>::compare(a.buf.data, data, (volatile unsigned &)count);
    }
    return false;
}

// FUNCTION: 0x00A08DE0
bool OC3Ent::Face::operator==(const OC3Ent::Face::FxString &lhs, const char *text)
{
    OC3Ent::Face::FxString &value = const_cast<OC3Ent::Face::FxString &>(lhs);
    if (text && value.buf.length == strlen(text))
    {
        unsigned int count = value.buf.length;
        if (!value.buf.data)
        {
            void *p = OC3Ent::Face::FxAlloc(16);
            void *old = value.buf.data;
            value.buf.data = static_cast<char *>(p);
            unsigned int size = value.buf.size;
            (volatile unsigned &)value.buf.size = 16;
            (volatile unsigned &)value.buf.length = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        value.buf.data[value.buf.length] = 0;
        return std::char_traits<char>::compare(value.buf.data, text, count) == 0;
    }
    return false;
}

namespace OC3Ent
{
namespace Face
{

static __forceinline void SerializeBytes(FxArchive &archive, char *data, unsigned int length)
{
    if (archive.active)
    {
        if (archive.IsSaving())
            archive.store->vf14(data, length);
        else
            archive.store->vfunction5(data, length);
    }
}

template <class Char> static __forceinline void SaveCharacters(FxArchive &archive, Char *data, unsigned int length)
{
    if (sizeof(Char) > 1)
    {
        FxArrayBase<char> bytes(length);
        for (unsigned int i = 0; i < length; ++i)
            bytes.data[i] = static_cast<char>(data[i]);
        SerializeBytes(archive, bytes.data, length);
    }
    else
    {
        SerializeBytes(archive, reinterpret_cast<char *>(data), length);
    }
}

// Serializes the string length and bytes, then terminates the buffer on load.
// FUNCTION: 0x00A08E60
FxArchive *FxString::Serialize(FxArchive *ar)
{
    FxArchive &archive = *ar;
    unsigned short version = 1;
    if (archive.GetArchiveVersion() < 0x6a4 && archive.IsLoading())
        archive.operator<<(version);

    unsigned int length = buf.length;
    archive.operator<<(length);
    if (archive.IsSaving())
    {
        SaveCharacters(archive, buf.data, length);
    }
    else
    {
        {
            FxArrayBase<char> temp(length + 1);
            SerializeBytes(archive, temp.data, length);
            temp.length = length;
            temp.Swap(buf);
        }
        buf.data[buf.length] = 0;
    }
    return ar;
}

} // namespace Face
} // namespace OC3Ent
