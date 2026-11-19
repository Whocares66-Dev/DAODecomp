// Candidate for 0x00A66E70 AnimBaseWield::DetachWeapon.

namespace GraphicsStructures {
class Object {
public:
    void ReleaseDependencies();
};
}

class ModelObj {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int IsReady();
};

class AnimModelLods;

class AnimModelLodsData {
public:
    char pad0[4];
    ModelObj* currentModel;
};

class AnimBaseWield {
public:
    int GetWeapon(int slot);
    bool DetachWeapon(int slot);
    char pad0[0x18];
    AnimModelLodsData* modelLods;
    char pad1[0x230 - 0x1c];
    AnimModelLods* weaponLods[2];
};

// FUNCTION: 0x00A66E70
bool AnimBaseWield::DetachWeapon(int slot)
{
    if ((unsigned)(slot - 3) <= 1) {
        int w = GetWeapon(slot);
        if (w != 0) {
            GraphicsStructures::Object* o = (GraphicsStructures::Object*)(w - 8);
            if (o != 0) {
                ModelObj* m = modelLods->currentModel;
                if (m != 0) {
                    if (m->IsReady()) {
                        o->ReleaseDependencies();
                        weaponLods[slot - 1] = (AnimModelLods*)0xffffffff;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
