class AnimModelLods {
public:
    char pad0[4];
    void* field4;
};

class AppearanceData {
public:
    char pad0[0x58];
    short a58;
    short a5a;
};

namespace KeyedEntryList {
    void* __cdecl TakeByKey(unsigned int key, unsigned int* extra);
    void __cdecl Replace(unsigned int key, void* object, unsigned int extra);
}

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x150 - 0x1C];
    int ownerLodLevel;

    bool LoadModels(void* a, unsigned int b, int name, int c, void* d, void* e, int f, void* g);
    void SetOwnerLodLevel(int level);
    static bool LoadAppearanceModels(void* animBase, void* nameList, int mask, int unused, void* appearance);
};

struct __declspec(align(16)) AppearanceBlock {
    int pad0[2];
    short pad1;
    char pad2;
    bool result;
    unsigned int key;
    float v1, v2, v3, v4;
    float w1, w2, w3;
};

// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(void* animBase, void* nameList, int mask, int unused, void* appearance)
{
    AnimBase* self = (AnimBase*)animBase;
    void* g = 0;
    AppearanceBlock blk;

    blk.key = 0xffffffff;
    if (appearance != 0) {
        AppearanceData* ap = (AppearanceData*)appearance;
        if (ap->a5a == ap->a58) {
            g = KeyedEntryList::TakeByKey(mask, &blk.key);
        } else {
            KeyedEntryList::Replace(mask, self->modelLods->field4, self->ownerLodLevel);
        }
    }
    blk.v1 = 0.0f;
    blk.v2 = 0.0f;
    blk.v3 = 0.0f;
    blk.v4 = 1.0f;
    blk.w1 = 0.0f;
    blk.w2 = 0.0f;
    blk.w3 = 0.0f;
    blk.result = self->LoadModels(nameList, mask, mask, 2, &blk.w1, &blk.v1, unused, g);
    if (g != 0 && blk.key != 0xffffffff) {
        self->SetOwnerLodLevel(blk.key);
    }
    return blk.result;
}
