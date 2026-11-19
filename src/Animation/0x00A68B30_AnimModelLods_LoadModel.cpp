// Candidate for 0x00A68B30 AnimModelLods::LoadModel. Check: python tools/daocheck.py <this file>

namespace std {
    class wstring {
    public:
        int pad0[5];
        unsigned int len;
        int pad1;
    };

    template<class T> class vector {
    public:
        int pad[4];
        vector(unsigned int count);
        void push_back(void* value);
        ~vector();
    };
}

class Core {
public:
    template<class T> void* VectorAtOrEmpty(unsigned int index);
};

class LodRange : public Core {
public:
    int unk0;
    int begin;
    int end;
    int unk12;
};

class LodOwner {
public:
    char pad0[0x150];
    int unk150;
};

class GraphicsDevice {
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
    virtual void* CreateModel(void* elem, int async, int a, int b, int c);  // slot 32 (+0x80)
};

extern GraphicsDevice* g_graphics;

class AnimModelLods {
public:
    LodOwner* owner;
    void* currentModel;
    void* pendingModel;
    char pad0[0x28];
    LodRange lodRanges[4];
    void ReleaseCurrentLod();
    void CollectModelFiles(void* modelNames);
    int GetOwnerLodLevel();
    void RequestLodModel(int level, int role, int a, int b, int c, int d);
    bool ActivatePendingModel(int mode, int level);
    bool LoadModel(void* modelNames, int async, int a, int b, int c, int d);
};

// FUNCTION: 0x00A68B30
bool AnimModelLods::LoadModel(void* modelNames, int async, int a, int b, int c, int d)
{
    bool result = false;
    ReleaseCurrentLod();
    std::vector<std::wstring> names(0);
    names.push_back(modelNames);
    CollectModelFiles(&names);
    int level = GetOwnerLodLevel();
    LodRange* range = &lodRanges[level];
    if (range->begin != 0 && (range->end - range->begin) / 28 != 0) {
        std::wstring* elem = (std::wstring*)range->VectorAtOrEmpty<std::wstring>(0);
        if (elem->len > 0) {
            if ((char)d != 0) {
                RequestLodModel(level, 0, async, a, b, c);
                result = true;
            } else {
                void* model = g_graphics->CreateModel(elem, async, a, b, c);
                pendingModel = model;
                int ownerVal = owner->unk150;
                result = ActivatePendingModel(0, ownerVal);
            }
        }
    }
    return result;
}
