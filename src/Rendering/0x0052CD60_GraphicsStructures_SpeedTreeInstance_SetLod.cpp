// Candidate for 0x0052CD60 GraphicsStructures::SpeedTreeInstance::SetLod.

class CSpeedTreeRT {
public:
    class SLodValues {
    public:
        int branchLod;
        float kindAlpha0;
        int frondLod;
        float kindAlpha1;
        int leaf0;
        int leaf1;
        float kindAlpha2;
        float kindAlpha3;
        float fade;
        SLodValues();
    };
    void GetLodValues(SLodValues* out, float lod);
};

namespace GraphicsStructures {
class SpeedTreeModel;

class SpeedTreeInstance {
public:
    int pad0[4];
    CSpeedTreeRT* model;
    int pad1[(0x6C - 0x14) / 4];
    bool drawBillboard;
    char pad2[3];
    float billboardFade;
    float lod;
    int branchLod;
    int frondLod;
    int leafLod[2];
    int pad3[(0xEC - 0x88) / 4];
    float kindAlpha[4];
    void SetLod(float lod);
};
}

// FUNCTION: 0x0052CD60
void GraphicsStructures::SpeedTreeInstance::SetLod(float lod)
{
    this->lod = lod;
    if (lod <= 0.0f) {
        drawBillboard = true;
        billboardFade = 1.0f;
        return;
    }
    CSpeedTreeRT::SLodValues s;
    model->GetLodValues(&s, lod);
    kindAlpha[0] = s.kindAlpha0;
    kindAlpha[1] = s.kindAlpha1;
    branchLod = s.branchLod;
    int f = s.frondLod - 1; int zero = 0; frondLod = f < zero ? zero : f;
    if (s.leaf0 > -1) {
        leafLod[0] = s.leaf0;
        kindAlpha[2] = s.kindAlpha2;
    } else {
        leafLod[0] = -1;
    }
    if (s.leaf1 > -1) {
        leafLod[1] = s.leaf1;
        kindAlpha[3] = s.kindAlpha3;
    } else {
        leafLod[1] = -1;
    }
    float fade = s.fade;
    billboardFade = fade;
    bool on;
    if (fade > 0.0f) {
        on = true;
    } else {
        on = false;
    }
    drawBillboard = on;
}
