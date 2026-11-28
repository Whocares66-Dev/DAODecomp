#include <intrin.h>
#include "Gff4/TemplateView.h"
#define GetListPtrById(...)                                                                                            \
    UnusedListDeclaration(__VA_ARGS__);                                                                                \
    __declspec(noalias) void *GetListPtrById(__VA_ARGS__)
#include "Gff4/StructReader.h"
#undef GetListPtrById
#pragma intrinsic(_ReadBarrier)
#include "ECBase/ECString.h"
namespace std
{

template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    T *end;
    __declspec(noalias) void push_back(const T &);
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
};
} // namespace std
struct ListPtr
{
    unsigned *data;
    int a;
    int b;
};
namespace Gff4
{
struct GenericRef
{
    int a, b, c, d;
    __forceinline GenericRef(int x, int y, int z, int w) : a(x), b(y), c(z), d(w)
    {
    }
    void GetStructReader(StructReader *);
};
} // namespace Gff4
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned, const ECBase::ECString &);
struct Params
{
    char pad0[0x210];
    float f210, f214;
    unsigned d218, d21c;
    float f220, f224;
    unsigned char b228, b229, b22a, b22b;
    float f22c;
    bool b230;
    char pad231[3];
    ECBase::ECString s234;
    char pad250[0x10];
    float v260[4];
};
class GraphicsStructures
{
  public:
    int pad0[4];

    std::vector<unsigned> ages;
    bool ReadNodeAgeMaps(void *structReader, void *unused, void *ageMapVector);
    bool ReadExport(void *structReader, void *nodeBlueprint);
    bool ReadEmitterSplatParams(Gff4::StructReader *r, Params *p);
};

static __forceinline void *Fld(Gff4::StructReader *r, unsigned id)
{
    return r->GetTemplateView().FindFieldById(id);
}

// FUNCTION: 0x005902D0
bool GraphicsStructures::ReadEmitterSplatParams(Gff4::StructReader *r, Params *out)
{
    unsigned v30 = 0x1e;
    std::vector<unsigned> *vec = &ages;
    vec->push_back(v30);
    Params *__restrict p = out;

    {
        void *f;
        *(float *)&out = 0.0f;
        f = Fld(r, 0x18a6);
        p->f210 = r->ReadFloat(f, (float *)&out);
        *(float *)&out = 0.0f;
        f = Fld(r, 0x18a7);
        p->f214 = r->ReadFloat(f, (float *)&out);
        *(unsigned *)&out = 0;
        f = Fld(r, 0x18a8);
        p->d218 = r->ReadDword((unsigned *)f, (unsigned *)&out);
        *(unsigned *)&out = 0;
        f = Fld(r, 0x18a9);
        p->d21c = r->ReadDword((unsigned *)f, (unsigned *)&out);
        *(float *)&out = 0.0f;
        f = Fld(r, 0x18aa);
        p->f220 = r->ReadFloat(f, (float *)&out);
        *(float *)&out = 0.0f;
        f = Fld(r, 0x18ab);
        p->f224 = r->ReadFloat(f, (float *)&out);
    }
    p->s234 = (r->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(0x18b4, ECBase::ECString());
    {
        struct Vec4
        {
            float x, y, z, w;
        };
        Vec4 one = {1.0f, 1.0f, 1.0f, 1.0f};

        Gff4::TemplateView ref;
        unsigned *v = (unsigned *)r->ReadVector4ById(&ref, 0x18c8, &one);
        ((unsigned *)p->v260)[0] = v[0];
        _ReadWriteBarrier();
        ((unsigned *)p->v260)[1] = v[1];
        _ReadWriteBarrier();
        ((unsigned *)p->v260)[2] = v[2];
        _ReadWriteBarrier();
        ((unsigned *)p->v260)[3] = v[3];
    }
    {
        void *f;
        *(unsigned char *)&out = 0;
        f = Fld(r, 0x18ac);
        p->b228 = r->ReadByte(f, (unsigned char *)&out);
        *(float *)&out = 0.0f;
        f = Fld(r, 0x18ad);
        p->f22c = r->ReadFloat(f, (float *)&out);
        *(unsigned char *)&out = 0;
        f = Fld(r, 0x18ae);
        p->b229 = r->ReadByte(f, (unsigned char *)&out);
        *(unsigned char *)&out = 0;
        f = Fld(r, 0x18af);
        p->b22a = r->ReadByte(f, (unsigned char *)&out);
        *(unsigned char *)&out = 0;
        f = Fld(r, 0x18b0);
        p->b22b = r->ReadByte(f, (unsigned char *)&out) != 0;
        *(unsigned char *)&out = 0;
        f = Fld(r, 0x18c5);
        p->b230 = r->ReadByte(f, (unsigned char *)&out) != 0;
        {
            ListPtr list;
            r->GetListPtrById(&list, 0x1b57);
            unsigned count = list.data ? *list.data : 0;
            _ReadBarrier();
            if (count > 0)
            {
                unsigned short *e = (unsigned short *)(list.data + 1);
                unsigned &remaining = *(unsigned *)&out;
                remaining = count;
                do
                {
                    int offset = *(int *)(e + 2);
                    _ReadBarrier();
                    Gff4::StructReader sub;
                    Gff4::GenericRef(list.a, list.b, offset, *e).GetStructReader(&sub);
                    int label = sub.GetTemplateView().GetLabel();
                    switch (label)
                    {
                    case 0x70616d61:
                        ReadNodeAgeMaps(&sub, p, &p->pad250);
                        break;
                    case 0x74727078:
                        ReadExport(&sub, p);
                        break;
                    }
                    e += 4;
                    --remaining;
                } while (remaining);
            }
        }
    }
    if (vec->size() > 0)
        vec->last--;
    return true;
}
