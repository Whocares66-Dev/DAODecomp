extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
}
} // namespace OC3Ent

struct FxArchive
{
    int unk0;
    int mode;
    char pad8[8];
    unsigned version;

    FxArchive *FUN_00A0E2E0(void *);
    FxArchive *FUN_00A0E350(unsigned *);

    __forceinline void SerializeVersion(unsigned &value)
    {
        if (version < 0x6a4 && (mode == 0 || mode == 1))
        {
            value = 0;
            FUN_00A0E2E0(&value);
        }
    }

    __forceinline void SerializeVersion()
    {
        unsigned value;
        SerializeVersion(value);
    }

    __forceinline bool IsSaving() const
    {
        return mode == 4 || mode == 2 || mode == 3;
    }
};

struct Element16
{
    unsigned unk0[4];
    FxArchive *FUN_00A08E60(FxArchive *);
};

void __cdecl FUN_00A0E6C0(Element16 *);
void __fastcall FUN_00A0EAB0(int *);

namespace OC3Ent
{
namespace Face
{
template <class T> struct FxArray
{
    T *data;
    unsigned capacity;
    unsigned size;

    FxArchive *FUN_00A0ECA0(FxArchive *);
    __forceinline FxArray(unsigned n, unsigned &allocationCount, unsigned emptyCapacity)
    {
        const unsigned reserved = n ? n : emptyCapacity;
        allocationCount = reserved;
        if (n == 0)
            (T *volatile &)data = 0;
        else
            (T *volatile &)data = static_cast<T *>(FxAlloc(n * sizeof(T)));
        capacity = reserved;
        size = 0;
    }

    ~FxArray()
    {
        FUN_00A0EAB0(reinterpret_cast<int *>(this));
    }
};
} // namespace Face
} // namespace OC3Ent

// Serializes the array in place when saving, or builds and swaps in a
// replacement when loading.
// FUNCTION: 0x00A0ECA0
template <> FxArchive *OC3Ent::Face::FxArray<Element16>::FUN_00A0ECA0(FxArchive *archive)
{
    unsigned i;
    unsigned version = (volatile unsigned &)archive->version;
    if (version < 0x6a4 && (archive->mode == 0 || archive->mode == 1))
    {
        i = 0;
        archive->FUN_00A0E2E0(&i);
    }

    unsigned count;
    unsigned offset = 0;
    count = size;
    archive->FUN_00A0E350(&count);
    unsigned newCapacity;
    if (archive->IsSaving())
    {
        for (i = 0; i < count; ++i)
        {
            Element16 *element = reinterpret_cast<Element16 *>(reinterpret_cast<char *>(data) + offset);
            archive->SerializeVersion(newCapacity);
            element->FUN_00A08E60(archive);
            offset += sizeof(Element16);
        }
        return archive;
    }

    FxArray temp(count, newCapacity, offset);
    unsigned savedCapacity = temp.capacity;
    if (count > 0)
    {
        unsigned itemIndex = offset;
        Element16 *p = temp.data;
        do
        {
            FUN_00A0E6C0(p);
            archive->SerializeVersion();
            p->FUN_00A08E60(archive);
            ++itemIndex;
            ++p;
        } while (itemIndex < count);
        savedCapacity = newCapacity;
    }

    unsigned newSize = count;
    _ReadWriteBarrier();
    Element16 *old = data;
    Element16 *fresh = temp.data;
    _ReadWriteBarrier();
    data = fresh;
    temp.data = old;
    _ReadWriteBarrier();
    unsigned oldCapacity = capacity;
    capacity = savedCapacity;
    temp.capacity = oldCapacity;
    _ReadWriteBarrier();
    unsigned oldSize = size;
    size = newSize;
    temp.size = oldSize;
    return archive;
}
