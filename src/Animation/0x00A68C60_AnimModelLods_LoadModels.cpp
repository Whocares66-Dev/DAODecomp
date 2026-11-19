// Candidate for 0x00A68C60 AnimModelLods::LoadModels.

struct LodRange {
    int unk0;
    int first;
    int last;
    int unk3;
};

class AnimModelLods {
public:
    void* owner;
    void* currentModel;
    void* pendingModel;
    char pad0[0x28];
    LodRange lodRanges[4];
    void ReleaseCurrentLod();
    void CollectModelFiles(void* modelNames);
    int GetOwnerLodLevel();
    void RequestLodModel(int level, int role, int a, int b, int c, int d);
    bool ActivatePendingModel(int mode, int level);
    bool LoadModels(void* modelNames, int a, int b, int c, int d, int async, void* readyModel);
};

class GfxDevice {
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
    virtual void* vf84(LodRange* r, int a, int b, int c, int d);
};

extern GfxDevice* g_graphics;

// FUNCTION: 0x00A68C60
bool AnimModelLods::LoadModels(void* modelNames, int a, int b, int c, int d, int async, void* readyModel)
{
    bool result = false;
    ReleaseCurrentLod();
    CollectModelFiles(modelNames);
    int level = GetOwnerLodLevel();
    LodRange* r = &lodRanges[level];
    if (r->first != 0 && (r->last - r->first) / 28 != 0) {
        if (readyModel == 0) {
            if ((char)async != 0) {
                RequestLodModel(level, 0, a, b, c, d);
                result = true;
            } else {
                pendingModel = g_graphics->vf84(r, a, b, c, d);
                int* vt = *(int**)this;
                result = ActivatePendingModel(0, vt[0x150 / 4]);
            }
        } else {
            int* vt = *(int**)this;
            pendingModel = readyModel;
            int lvl = vt[0x150 / 4];
            result = ActivatePendingModel(0, lvl);
        }
    }
    return result;
}
