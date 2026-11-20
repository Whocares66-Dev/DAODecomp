class AnimModel {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual int unkVirtual4C();
};

class AnimModelLods {
public:
    int unk0;
    AnimModel* currentModel;
};

class GdaTables {
public:
    static void* GetAnimName(unsigned int id, unsigned char* found);
};

class AnimBase {
public:
    bool HasAnimationByName(void* name, void* treeName);
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool HasAnimationById(unsigned int id, void* arg);
};

// FUNCTION: 0x00A5D920
bool AnimBase::HasAnimationById(unsigned int id, void* arg)
{
    bool result = false;
    if (id == 0) {
        return false;
    }
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        if (model->unkVirtual4C()) {
            unsigned char found = 0;
            void* name = GdaTables::GetAnimName(id, &found);
            if (found != 0) {
                result = HasAnimationByName(name, arg);
            }
        }
    }
    return result;
}
