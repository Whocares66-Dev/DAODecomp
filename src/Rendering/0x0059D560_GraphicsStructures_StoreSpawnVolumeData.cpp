#define _SECURE_SCL 0
#include <windows.h>
#include "Gff4/FlatRef.h" // verified class header (tools/adopt.py)

namespace Math
{
struct Vector4f
{
    float x, y, z, w;
};
typedef struct
{
    float x, y, z;
} Vector3f;
} // namespace Math

namespace std
{
template <> vector<Math::Vector3f>::iterator vector<Math::Vector3f>::begin();
template <> vector<Math::Vector3f>::iterator vector<Math::Vector3f>::end();
} // namespace std

// The shipped vector accessors return raw pointers; adapt their return ABI
// while retaining the standard container declaration.
typedef std::vector<Math::Vector3f> SpawnPoints;
__forceinline Math::Vector3f *SpawnPointsBegin(SpawnPoints &points)
{
    typedef SpawnPoints::iterator (SpawnPoints::*IteratorMethod)();
    typedef Math::Vector3f *(SpawnPoints::*PointerMethod)();
    return (points.*reinterpret_cast<PointerMethod>(static_cast<IteratorMethod>(&SpawnPoints::begin)))();
}
__forceinline Math::Vector3f *SpawnPointsEnd(SpawnPoints &points)
{
    typedef SpawnPoints::iterator (SpawnPoints::*IteratorMethod)();
    typedef Math::Vector3f *(SpawnPoints::*PointerMethod)();
    return (points.*reinterpret_cast<PointerMethod>(static_cast<IteratorMethod>(&SpawnPoints::end)))();
}

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    unsigned int first;
    int unk8;
    T *At(unsigned int index);
};
} // namespace ECBase

// The verified FlatRef.h does not declare the separately defined array append
// operations. This extension adds no data; the address names identify their
// existing bodies.
namespace Gff4
{
class SpawnVolumeFile
{ // the flat file (Gff4/FlatFile.h); this file still
    // carries its own ECDynArray
  public:
    int FUN_0059D4A0(unsigned int count,
                     const void *src); // FlatFile::AppendUShortArray
    int FUN_0059D500(unsigned int count,
                     const void *src); // FlatFile::AppendVector4Array
};
} // namespace Gff4

__forceinline void *FindSpawnField(Gff4::FlatRef *ref, unsigned int id)
{
    // GetTemplateView writes the four-word view into caller-provided storage.
    struct
    {
        void *file;
        void *base;
        void *record;
        void *fields;
    } view;
    return ((Gff4::TemplateView *)ref->GetTemplateView(&view))->FindFieldById(id);
}

extern char DAT_00c32398;
void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures
{
template <class T> class Array : public ECBase::ECDynArray<T>
{
  public:
    Array(unsigned int capacity);
    ~Array() throw();
    void PushBack(void *value);
};

typedef struct
{
    int type, unk4, unk8, unkC, unk10, unk14;
    unsigned char unk18, unk19;
    int unk1C, unk20, begin24, end28;
    int pad2C[5];
    std::vector<Math::Vector3f> pts40;
} StreamData;

__forceinline unsigned AppendVectors(Gff4::SpawnVolumeFile *file, Array<Math::Vector4f> &arr)
{
    return file->FUN_0059D500(arr.first, arr.At(0));
}

class XMLToGff4Converter
{
  public:
    void StoreSpawnVolumeData(void *streamData, Gff4::FlatRef *dstRef);
};

// FUNCTION: 0x0059D560
void XMLToGff4Converter::StoreSpawnVolumeData(void *streamData, Gff4::FlatRef *dstRef)
{
    StreamData *stream = (StreamData *)streamData;
    unsigned char b;
    unsigned int d;
    if (stream->type == 1)
    {
        if (stream->unkC == 0 && (stream->unk14 == 0 || stream->unk10 - (stream->unk10 / 3) * 3 == 0))
        {
            b = 1;
            dstRef->SetByteField(FindSpawnField(dstRef, 0x1818), &b);
            d = stream->unkC;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x1819), &d);
            d = stream->unk10;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x181d), &d);
            d = stream->unk14;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x181e), &d);

            unsigned short *src;
            if (stream->begin24 != 0 && ((stream->end28 - stream->begin24) >> 1) != 0)
            {
                if ((unsigned)((stream->end28 - stream->begin24) >> 1) <= 0)
                    _invalid_parameter_noinfo();
                src = (unsigned short *)stream->begin24;
            }
            else
            {
                src = (unsigned short *)&DAT_00c32398;
            }
            unsigned int count = stream->unk10;
            Gff4::SpawnVolumeFile *file = *(Gff4::SpawnVolumeFile **)dstRef;
            unsigned int off = file->FUN_0059D4A0(count, src);
            dstRef->SetOffsetField(FindSpawnField(dstRef, 8), off);
            return;
        }
    }
    else if (stream->type == 2 && (stream->unk8 == 2 || stream->unk10 - (stream->unk10 / 3) * 3 == 0))
    {
        b = 0;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x1818), &b);
        d = stream->unk4;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x1817), &d);
        d = stream->unk8;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x1819), &d);
        d = stream->unk10;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x181d), &d);
        b = stream->unk18;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x181c), &b);
        b = stream->unk19;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x181b), &b);
        d = stream->unk1C;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x181f), &d);

        Array<Math::Vector4f> arr(0);
        Math::Vector3f *p = SpawnPointsBegin(stream->pts40);
        if (p != SpawnPointsEnd(stream->pts40))
        {
            do
            {
                __declspec(align(16)) Math::Vector4f v;
                v.x = p->x;
                v.y = p->y;
                v.z = p->z;
                arr.PushBack(&v);
                ++p;
            } while (p != SpawnPointsEnd(stream->pts40));
        }
        unsigned int off = AppendVectors(*(Gff4::SpawnVolumeFile **)dstRef, arr);
        dstRef->SetOffsetField(FindSpawnField(dstRef, 0x10), off);
    }
}
} // namespace GraphicsStructures
