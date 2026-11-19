namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}

__declspec(align(16)) struct Quat4 {
    union {
        float v[4];
        char raw[16];
    };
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
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    bool SetOrientation(void* orientation);
    void* GetOrientation(void* outQuat);
};

class CCArea {
public:
    float GroundHeight(void* pos, void* found, void* outPoint);
};

class SEffectsHolder {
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
    virtual AnimBase* GetAnimation();
};

class CGameObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual int GetArea();
    char pad0[0x70 - 4];
    SEffectsHolder effects;
};

class CCObject {
public:
    void SetPosition(void* position, bool force);
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual int GetArea();
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC(); virtual void vfB0();
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0();
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0();
    virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100();
    virtual void AddToScene(void* scene);
    char pad0[0x70 - 4];
    SEffectsHolder effects;
    char pad1[0x120 - 0x74];
    float position[4];
    char pad2[0x2BD - 0x130];
    unsigned char destroyRequested;
    char pad3[0x600 - 0x2BE];
    int isBodyBag;

    void HandleEmptiedContainer();
    void GetBodyBagModelName(void* out, void* creature);
    void SetIsBodyBag(int flag);
    int LoadModel(void* param_1, void* param_2);
    void SetPosition(void* position, bool force);
    void InitBodyBagFromCreature(void* creature);
};

// FUNCTION: 0x007526F0
void CCPlaceable::InitBodyBagFromCreature(void* creature)
{
    int body = isBodyBag;
    if (body != 0)
    {
        HandleEmptiedContainer();
        if (destroyRequested == 0)
        {
            std::wstring name;
            Quat4 q;
            GetBodyBagModelName(&name, creature);
            SetIsBodyBag(0);
            LoadModel(&name, 0);
            int area = ((CGameObject*)creature)->GetArea();
            void* scene = (void*)*(int*)(area + 0x62c);
            AddToScene(scene);
            effects.GetAnimation()->SetOrientation(((CGameObject*)creature)->effects.GetAnimation()->GetOrientation(&q));
            CCArea* a = (CCArea*)GetArea();
            if (a != 0)
            {
                q.v[0] = position[0];
                q.v[1] = position[1];
                q.v[2] = position[2];
                q.v[2] = a->GroundHeight(&q, 0, 0);
                ((CCObject*)this)->SetPosition(&q, false);
            }
        }
    }
}
