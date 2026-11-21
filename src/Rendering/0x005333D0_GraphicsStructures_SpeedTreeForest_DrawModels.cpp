#include <vector>
extern float g_cutoffFade;
void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class SpeedTreeModelGroup {
public:
    char pad0[0x34];
    unsigned char visible34;
};

class SpeedTreeForest {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void Release(int flags);
    void UpdateLightProbe();
    void DrawBillboards(void* context, bool perFrame);
    void DrawModelGroup(void* context, SpeedTreeModelGroup* group, int kind);
    void DrawModels(void* context);

    char pad0[0x28];
    unsigned char unk2C;
    char pad1[0x38 - 0x2d];
    std::vector<SpeedTreeModelGroup*> groups;};
}

using namespace GraphicsStructures;

__forceinline SpeedTreeModelGroup** getModels(std::vector<SpeedTreeModelGroup*>& a) { if (a.size()) return &*a.begin(); return 0; }

// FUNCTION: 0x005333D0
void GraphicsStructures::SpeedTreeForest::DrawModels(void* context)
{
    UpdateLightProbe();
    if (!(g_cutoffFade < 1.0f && unk2C == 0)) {
        unsigned int i;
        unsigned int count = groups.size();
        SpeedTreeModelGroup** p = getModels(groups);
        for (i = 0; i < count; ++i) { if (p[i]->visible34) DrawModelGroup(context, p[i], 4); }
        for (i = 0; i < count; ++i) { if (p[i]->visible34) DrawModelGroup(context, p[i], 8); }
        for (i = 0; i < count; ++i) { if (p[i]->visible34) DrawModelGroup(context, p[i], 2); }
        for (i = 0; i < count; ++i) { if (p[i]->visible34) DrawModelGroup(context, p[i], 1); }
    }
    DrawBillboards(context, true);
}
