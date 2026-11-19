namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

class ModelObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual ECBase::ECString* GetName();
};

class AnimModelLods {
public:
    int pad0;
    ModelObj* currentModel;
};

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void Unload();
    char pad0[0x18 - 4];
    AnimModelLods* modelLods;
    bool LoadModel(void* a, void* name, void* b, void* c, void* d, void* e, void* f);
};

class AnimHolder {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0C();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1C();
    virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2C();
    virtual void s30(); virtual void s34(); virtual void s38(); virtual void s3C();
    virtual void s40(); virtual void s44(); virtual void s48(); virtual void s4C();
    virtual void s50(); virtual void s54(); virtual void s58(); virtual void s5C();
    virtual AnimBase* GetAnimation();
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    void* Get();
};
}

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};
extern CRules* g_rules;

class CCObject {
public:
    virtual void vf00();
    bool CreateAnimBase(int arg);
};

class CCItem : public CCObject {
public:
    SmartData::Attribute attr4;
    char pad0[0x464 - 0x14];
    unsigned short baseItem;
    int LoadModel(void* modelName, int unused);
};

// FUNCTION: 0x007539B0
int CCItem::LoadModel(void* modelName, int unused)
{
    CreateAnimBase(1);
    AnimBase* anim = ((AnimHolder*)((char*)this + 0x70))->GetAnimation();
    ModelObj* cur = anim->modelLods->currentModel;
    if (cur != 0) {
        if (cur->GetName()->operator==(modelName)) {
            return 1;
        }
        anim->Unload();
    }
    void* g1 = attr4.Get();
    void* g2 = attr4.Get();
    void* p140 = (char*)this + 0x140;
    void* p120 = (char*)this + 0x120;
    bool ok = anim->LoadModel(modelName, g2, g1, (void*)1, p120, p140, 0);
    if (ok == true) {
        return 1;
    }
    std::wstring tmp;
    unsigned short bi = baseItem;
    bool r = g_rules->GetString(6, bi, 0xe7779c8c, &tmp);
    if (r == true && *(unsigned int*)((char*)&tmp + 0x14) > 0u) {
        void* b = attr4.Get();
        anim->LoadModel(&tmp, attr4.Get(), b, (void*)1, p120, p140, 0);
    }
    return 0;
}
