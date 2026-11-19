struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct PHYShapeTarget {
    char pad0[0x30];
    Vec4 v30;
    char pad1[0xa0];
    float radius;   // 0xe0
    float unkE4;    // 0xe4
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeRadius(float radius);
private:
    char pad0[0x20];
    PHYShapeTarget* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AF750
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeRadius(float radius)
{
    if (unk20) {
        switch (unk24) {
        case 1:
            unk20->radius = radius;
            break;
        case 3: {
            unk20->radius = radius;
            PHYShapeTarget* t = unk20;
            Vec4 v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = t->unkE4 * 0.5f + radius;
            v.w = 1.0f;
            if (&t->v30 != &v) {
                t->v30 = v;
            }
            break;
        }
        }
    }
}
