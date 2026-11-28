#ifndef WIN32
#define WIN32
#endif
#include <NxArray.h>
namespace NXU
{
void *Asc2Bin(const char *, int &, const char *);
class C_Triangles
{
  public:
    int pad0[6];
    int mInputType;
    int pad1C[5];
    NxArray<unsigned> mIndices;
    NxArray<unsigned> mVcount;
    void addPoints(const char *);
};
// FUNCTION: 0x008D0E10
void C_Triangles::addPoints(const char *c)
{
    int count;
    unsigned *points = (unsigned *)Asc2Bin(c, count, "d");
    if (points)
    {
        if (mInputType == 1)
            mVcount.push_back(count);
        for (int i = 0; i < count; i++)
            mIndices.push_back(points[i]);
        delete points;
    }
}
} // namespace NXU
