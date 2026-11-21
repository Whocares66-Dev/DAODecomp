namespace Graphics {
class ISceneInstance {
public:
    void PlaceModelObject(void* object, void* parent, void* placement);
};
}

namespace EC {

class CExteriorChunk {
public:
    void ReleaseDetailRef(int level);
};

class DetailModel {
public:
    virtual void vslot0(int flags);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual bool vslot17(void* scene);
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37(void* ref);
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual unsigned int vslot41();
};

class TileFade {
public:
    int pad0;
    float Begin();
    void End();
};

class ChunkTile {
public:
    int pad0[160];                 // 0x000 .. 0x27F
    DetailModel* detail[2];        // 0x280
    CExteriorChunk* unk288;        // 0x288
    int pad1[1];                   // 0x28C
    int pad2[6];                   // 0x290 .. 0x2A7
    float unk2A8;                  // 0x2A8
    float unk2AC;                  // 0x2AC
    int pad3[2];                   // 0x2B0 .. 0x2B7
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC
    TileFade fade;                 // 0x2C0
    float unk2C4;                  // 0x2C4
    float unk2C8;                  // 0x2C8
    float unk2CC;                  // 0x2CC
    float unk2D0;                  // 0x2D0
    int pad4;                      // 0x2D4
    float unk2D8;                  // 0x2D8
    int pad5;                      // 0x2DC
    unsigned char unk2E0;          // 0x2E0

    void SetModelOpacity(void* model, float opacity, bool depthBias);
    void RemoveOtherDetailModels(void* layout);
    void PlaceModel(DetailModel* model, void* layout, bool flag);
};

__forceinline void ReleaseModel(DetailModel* p) {
    if (p != 0) {
        p->vslot0(1);
    }
}

// FUNCTION: 0x005CC9E0
void ChunkTile::PlaceModel(DetailModel* model, void* layout, bool flag) {
    if (detail[unk2BC] != 0 && detail[unk2BC] != model) {
        ReleaseModel(detail[unk2BC]);
        detail[unk2BC] = 0;
    }
    detail[unk2BC] = model;
    if (model != 0) {
        detail[unk2BC] = model;
        model->vslot37(unk288);
        Graphics::ISceneInstance* scene = *(Graphics::ISceneInstance**)((char*)layout + 0x4e0);
        if (!model->vslot17(scene)) {
            scene->PlaceModelObject(model, unk288, (char*)this + unk2BC * 0x140);
        }
        SetModelOpacity(model, 0.0f, false);
        if (model->vslot41() & 0x400) {
            float d = *(float*)((char*)layout + 0xb0);
            float b = (float)(d + 70.0);
            double a = d * 1.100000023841858;
            unk2A8 = (float)(a < b ? b : a);
            volatile float rounded = d; float r = *(float*)&rounded; unk2AC = r * r;
        }
    } else {
        unk288->ReleaseDetailRef(unk2BC);
    }
    if (flag == 1 && unk2B8 != -1) {
        float v = fade.Begin();
        unk2C4 = 0.0f;
        unk2C8 = 1.0f;
        unk2CC = v;
        unk2D8 = 0.0f;
        if (v > 0.0f) {
            unk2D0 = 0.0f;
            unk2E0 = 1;
            return;
        }
        unk2D0 = 1.0f;
        unk2E0 = 0;
        return;
    }
    fade.End();
    SetModelOpacity(detail[unk2BC], 1.0f, false);
    RemoveOtherDetailModels(layout);
}

}




