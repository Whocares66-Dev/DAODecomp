#include <math.h>
namespace OC3Ent
{
namespace Face
{
struct FxName
{
    int *value;
    FxName &operator=(const FxName &);
    static const FxName NullName;
    __forceinline bool Equals(const FxName &other)
    {
        if (value)
            return *value == *other.value;
        value = NullName.value;
        return *value == *other.value;
    }
};
struct Node
{
    char pad[4];
    FxName name;
    char pad8[0x3c];
    float a, b;
    char pad4c[0xc];
};
struct Nodes
{
    char pad[4];
    Node *data;
    int unk8;
    unsigned count;
};
struct FxFaceGraph
{
    void *data;
    void Update(float, void *, void *);
};
struct Actor
{
    char pad[0xc];
    Nodes nodes;
    char pad1c[0x20];
    FxFaceGraph graph;
};
struct FxAnimCurve
{
    char pad[0x20];
    float FUN_00A16890(float);
};
struct Pair
{
    FxName name;
    float value;
};
struct Anim
{
    char pad[0xc];
    FxAnimCurve *curves;
    int unk10;
    unsigned count;
    float start, end;
    char pad20[8];
    Pair *pairs;
    int unk2c;
    unsigned pairCount;
};
struct FaceFXObject
{
    int FUN_00A1AB50(FxName *);
};
class FxActorInstance
{
  public:
    char pad0[8];
    Actor *actor;
    bool unk0C, unk0D;
    char padE[2];
    FxName name10, name14;
    Anim *anim;
    char pad1c[4];
    double unk20;
    float unk28, unk2c;
    unsigned char unk30, unk31;
    char pad32[2];
    int unk34;
    int buf38[3];
    bool unk44;
    int Tick(double, float);
};
} // namespace Face
} // namespace OC3Ent
using namespace OC3Ent::Face;
// FUNCTION: 0x00A0BAF0
int FxActorInstance::Tick(double time, float position)
{
    FxFaceGraph *graph = &actor->graph;
    int result = 2;
    if (unk34 != result)
    {
        if (anim)
        {
            Nodes *nodes = &actor->nodes;
            unsigned i;
            unsigned count = nodes->count;
            for (i = 0; i < count; i++)
                nodes->data[i].b = nodes->data[i].a;
            unsigned pairs = anim->pairCount;
            for (i = 0; i < pairs; i++)
            {
                Pair &pair = anim->pairs[i];
                float value = pair.value;
                unsigned n = nodes->count;
                unsigned j;
                for (j = 0; j < n; j++)
                {
                    FxName &name = nodes->data[j].name;
                    bool equal = name.Equals(pair.name);
                    if (equal)
                    {
                        if (j != 0xffffffff)
                            nodes->data[j].b = value;
                        break;
                    }
                }
            }
            if (unk34 == 1)
            {
                double diff = unk20 - -2147483648.0;
                if (diff < 1.1920928955078125e-07 && diff > -1.1920928955078125e-07)
                {
                    float start = anim->start;
                    if (!(start < 0.0f) || unk31)
                        unk2c = 0.0f;
                    else
                        unk2c = (float)fabs(start);
                    unk20 = time;
                }
                if (position < 0.0f)
                {
                    unk28 = (float)(time - unk20) - unk2c;
                }
                else
                {
                    unk28 = position;
                    unk20 = time - position - unk2c;
                }
                unsigned curves = anim->count;
                for (i = 0; i < curves; i++)
                {
                    FxAnimCurve *curve = &anim->curves[i];
                    int index = ((FaceFXObject *)graph)->FUN_00A1AB50((FxName *)((char *)curve + 4));
                    if (index != -1)
                    {
                        float *dest = (float *)((char *)graph->data + index * 0x48);
                        dest[6] = curve->FUN_00A16890(unk28);
                    }
                }
            }
            graph->Update(unk28, buf38, &unk44);
            if (unk34 == 1 && unk28 >= anim->end)
            {
                name10 = FxName::NullName;
                name14 = FxName::NullName;
                unk20 = -2147483648.0;
                anim = 0;
                unk30 = 0;
                unk28 = -2147483648.0f;
                unk31 = 0;
                unk2c = -2147483648.0f;
                unk34 = 2;
            }
            if (unk34 == 1 && !unk30 && unk28 >= 0.0f)
            {
                unk30 = 1;
                return 0;
            }
        }
        result = unk34;
    }
    else
    {
        if (unk0D)
        {
            graph->Update((float)time, buf38, &unk44);
            result = 1;
        }
        else if (unk0C)
            graph->Update((float)time, buf38, &unk44);
    }
    return result;
}
