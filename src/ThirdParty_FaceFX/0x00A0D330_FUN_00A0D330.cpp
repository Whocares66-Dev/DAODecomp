#include <intrin.h>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
void __cdecl FxFree(void *, unsigned);
class FxArchive
{
  public:
    int unk0, mode;
    unsigned short FUN_00A0F520(const char *, unsigned, unsigned short);
    FxArchive *FUN_00A0E350(void *);
    FxArchive *FUN_00A0E3C0(void *);
    FxArchive *FUN_00A0E2E0(void *);
    void FUN_00A0C900(void *, int);
};
struct FxAnimCurve
{
    char pad[12];
    float *values;
    int unk10;
    unsigned count;
    char pad18[8];
    void FUN_00A16FB0(float *, unsigned);
};
struct FxArrayStorage
{
    unsigned *data;
    unsigned size, capacity;
    void FUN_00A10B20(unsigned);
    FxArchive *FUN_00A10B90(FxArchive *);
    void FUN_00A0E430(const unsigned &);
    ~FxArrayStorage()
    {
        FxFree(data, size * 4);
    }
};

struct Array
{
    FxAnimCurve *data;
    unsigned size, count;
    FxArchive *FUN_00A0CA90(FxArchive *);
};
struct FxAnimBoneWeight
{
};
template <class T> struct FxArray
{
    int a, b, c;
    FxArchive *FUN_00A0CE00(FxArchive *);
    FxArchive *FUN_00A08E60(FxArchive *);
};
struct FxNamedObject
{
    int a, b, c;
    void vfunction4(void *);
};
struct FxAnim : FxNamedObject
{
    Array curves;
    int pad18[2];
    int start, end;
    FxArray<FxAnimBoneWeight> weights;
    FxArray<int> x, y;
    int z;
    void FUN_00A0C7E0();
    void vfunction4(FxArchive *);
};
void FxArrayStorage::FUN_00A0E430(const unsigned &value)
{
    if (capacity >= size)
    {
        unsigned newCapacity = size ? size * 2 : 1;
        unsigned *next = newCapacity ? (unsigned *)FxAlloc(newCapacity * 4) : 0;
        unsigned i = 0;
        for (; i < capacity; ++i)
        {
            unsigned *dest = next + i;
            if (dest)
                *dest = data[i];
        }
        unsigned *dest = next + i;
        if (dest)
            *dest = value;
        unsigned *old = data;
        unsigned oldCapacity = size;
        data = next;
        size = newCapacity;
        capacity = i + 1;
        FxFree(old, oldCapacity * 4);
    }
    else
    {
        unsigned *dest = data + capacity;
        if (dest)
            *dest = value;
        ++capacity;
    }
}
// Serializes animation curves and associated data.
// FUNCTION: 0x00A0D330
void FxAnim::vfunction4(FxArchive *ar)
{
    FxNamedObject::vfunction4(ar);
    unsigned short version = ar->FUN_00A0F520("FxAnim", 0, 0);
    bool saving;
    if (ar->mode == 4)
        saving = true;
    else if (ar->mode == 2 || ar->mode == 3)
        saving = true;
    else
        saving = false;
    if (saving)
    {
        curves.FUN_00A0CA90(ar);
        unsigned n = curves.count, total = 0;
        FxArrayStorage counts = {0, 0, 0};
        counts.FUN_00A10B20(n);
        for (unsigned i = 0; i < n; i++)
        {
            const unsigned c = curves.data[i].count;
            counts.FUN_00A0E430(c);
            total += c;
        }
        ar->FUN_00A0E350(&total);
        if (total > 0)
        {
            float *values = (float *)FxAlloc(total * 16);
            unsigned k = 0;
            unsigned i = 0;
            if (i < n)
            {
                unsigned *count = counts.data;
                do
                {
                    for (unsigned j = 0; j < *count; j++)
                    {
                        float *p = (float *)((char *)curves.data[i].values + j * 20);
                        values[k++] = p[0];
                        values[k++] = p[1];
                        values[k++] = p[2];
                        values[k++] = p[3];
                    }
                    ++count;
                } while (++i < n);
            }
            ar->FUN_00A0C900(values, total * 4);
            counts.FUN_00A10B90(ar);
            FxFree(values, total * 16);
        }
        FxArchive *a = ar->FUN_00A0E3C0(&start)->FUN_00A0E3C0(&end);
        a = weights.FUN_00A0CE00(a);
        a = x.FUN_00A08E60(a);
        y.FUN_00A08E60(a)->FUN_00A0E350(&z);
    }
    else
    {
        if (version < 4)
        {
            int v;
            ar->FUN_00A0E350(&v);
        }
        curves.FUN_00A0CA90(ar);
        if (version >= 6)
        {
            unsigned total;
            ar->FUN_00A0E350(&total);
            if (total > 0)
            {
                float *values = (float *)FxAlloc(total * 16);
                ar->FUN_00A0C900(values, total * 4);
                FxArrayStorage counts = {0, 0, 0};
                counts.FUN_00A10B90(ar);
                unsigned n = curves.count, k = 0;
                for (unsigned i = 0; i < n; i++)
                {
                    _ReadWriteBarrier();
                    curves.data[i].FUN_00A16FB0(values + k, counts.data[i]);
                    k += counts.data[i] * 4;
                }
                FxFree(values, total * 16);
            }
        }
        if (version < 5)
        {
            int a = 0, b = 0;
            ar->FUN_00A0E2E0(&a)->FUN_00A0E350(&b);
        }
        ar->FUN_00A0E3C0(&start)->FUN_00A0E3C0(&end);
        if (version >= 2)
            weights.FUN_00A0CE00(ar);
        if (version >= 1)
        {
            y.FUN_00A08E60(x.FUN_00A08E60(ar));
        }
        if (version >= 3)
            ar->FUN_00A0E350(&z);
        FUN_00A0C7E0();
    }
}
} // namespace Face
} // namespace OC3Ent
