#ifndef WIN32
#define WIN32
#endif
#include <NxArray.h>
#include <string.h>
struct Input;
namespace NXU
{
class C_TriangleMesh;
}

struct TriangleInput
{
    char pad0[0x18];
    unsigned unk18;
    const char *unk1C;
    const char *unk20;
};
struct Source
{
    int unk0;
    const char *unk4;
};
__forceinline int CompareSource(const char *a, const char *b)
{
    if (!a || !b)
        return 1;
    if (*b == '#')
        ++b;
    return strcmp(a, b);
}
namespace NXU
{
class C_Triangles
{
  public:
    int pad0[5];
    int unk14;
    int mInputType;
    NxArray<TriangleInput *> unk1C;
    int unk2C;
    NxArray<unsigned> mIndices;
    NxArray<unsigned> mVcount;
    void FUN_008D0FB0(unsigned, unsigned, unsigned, C_TriangleMesh *, Input *);
    void getTriangleMesh(C_TriangleMesh *, Input *, Source *);
};
// FUNCTION: 0x008D1080
void C_Triangles::getTriangleMesh(C_TriangleMesh *mesh, Input *input, Source *source)
{
    for (unsigned i = 0; i < unk1C.size(); i++)
    {
        TriangleInput *p = unk1C[i];
        if (p->unk1C && !strcmp(p->unk1C, "VERTEX") && !CompareSource(source->unk4, p->unk20))
        {
            unsigned offset = p->unk18, stride = 0;
            for (unsigned j = 0; j < unk1C.size(); ++j)
            {
                p = unk1C[j];
                if (p->unk18 > stride)
                    stride = p->unk18;
            }
            stride++;
            unsigned *start = mIndices.begin();
            unsigned *indices = start;
            if ((mInputType == 1 || mInputType == 2) && (unsigned)unk14 > (unsigned)(mVcount.size()))
                unk14 = mVcount.size();
            int j = 0;
            while (j < unk14)
            {
                if (mInputType == 1 || mInputType == 2)
                {
                    unsigned count = mVcount[j];
                    if (mInputType == 1)
                        count /= stride;
                    if (count < 3)
                        return;
                    unsigned a = indices[offset], c = indices[offset + stride * 2];
                    FUN_008D0FB0(a, indices[offset + stride], c, mesh, input);
                    if (count > 3)
                    {
                        unsigned *next = indices + offset + stride * 3;
                        unsigned k = count - 3;
                        do
                        {
                            unsigned previous = c;
                            c = *next;
                            FUN_008D0FB0(a, previous, c, mesh, input);
                            next += stride;
                        } while (--k);
                    }
                    indices += count * stride;
                }
                else
                {
                    FUN_008D0FB0(indices[offset], indices[offset + stride], indices[offset + stride * 2], mesh, input);
                    indices += stride * 3;
                }
                if ((unsigned)(indices - start) > (unsigned)(mIndices.size()))
                    return;
                ++j;
            }
            return;
        }
    }
}
} // namespace NXU
