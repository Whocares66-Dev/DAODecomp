#include <windows.h>

namespace std
{
template <class T> struct vector
{
    int first, last, end, unk;
    void _Tidy(bool release);
};
} // namespace std

class CCArea
{
  public:
    struct CreatureTreeEntry
    {
        int unk[4];
    };
    struct QuerySphere
    {
        int pad0[4];
        float center[4];
        float radius;
    };

    int pad0[0x584 / 4];
    void *creatureTree;
    int pad1[(0x5A8 - 0x588) / 4];
    std::vector<CreatureTreeEntry> queryResult;
    int pad2[(0x5E0 - 0x5B8) / 4];
    int unk5E0;
    int unk5E4;
    int unk5E8;
    int unk5EC;
    int unk5F0;

    void SpatialQueryNode(void *node, std::vector<CreatureTreeEntry> *result, int a3, float *center, float radius2);
    std::vector<CreatureTreeEntry> *SpatialQuerySphere(int unused, QuerySphere *sphere);
};

// FUNCTION: 0x00686F70
std::vector<CCArea::CreatureTreeEntry> *CCArea::SpatialQuerySphere(int unused, QuerySphere *sphere)
{
    queryResult._Tidy(false);
    if (creatureTree != 0)
    {
        unk5E4 = 0;
        unk5E0 = 0;
        unk5EC = 0;
        unk5F0 = 0;
        float r = sphere->radius;
        float r2 = r * r;
        SpatialQueryNode(creatureTree, &queryResult, unused, sphere->center, r2);
    }
    return &queryResult;
}
