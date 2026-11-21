namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk00;
    T* first;
    T* last;
    T* end;
};
}

class CGameEffect {
public:
    int pad0[0x28 / 4];
    int unk28;
    int pad1[(0x48 - 0x2c) / 4];
    int unk48;
    void SetInvalidWord(int param_1);
};

class EffectList;

class EffectHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual EffectList* GetEffectList();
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
};

class EffectList {
public:
    void CollectMatchingEffects(void* outEffects, int type, unsigned char includeInvalid, int creator, int field44, int effectId, int durationType);
    void AddEffect(CGameEffect* effect);
};

class EffectsManager {
public:
    int ApplyEffect(void* holder, void* effect);
    int AddEffect(EffectHolder* holder, CGameEffect** effectRef);
};

// FUNCTION: 0x007A1920
int EffectsManager::AddEffect(EffectHolder* holder, CGameEffect** effectRef)
{
    EffectList* list;
    int flag;
    if (*effectRef != 0) {
        flag = (*effectRef)->unk48;
        list = holder->GetEffectList();
        if (list != 0) {
            int type = (*effectRef)->unk28;
            if (type == 6) {
                std::vector<void*> matches(0);
                list->CollectMatchingEffects(&matches, 0, 0, -1, 0, -1, 6);
                if (matches.first != 0 && (unsigned)(matches.last - matches.first) > 0) {
                    flag = 1;
                }
            }
            if (flag == 0) {
                if (ApplyEffect(holder, *effectRef) != 1) goto add;
            } else if (flag != 1) goto add;
            (*effectRef)->SetInvalidWord(1);
        add:
            list->AddEffect(*effectRef);
            holder->vf34();
        }
    }
    return 0;
}
