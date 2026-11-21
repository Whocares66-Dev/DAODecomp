class AnimClip {
public:
    int GetLengthMs();
};

class AnimModel {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual int v4C();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class GdaTables {
public:
    static void* GetAnimName(unsigned int id, void* found);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    AnimClip* GetNodeById(unsigned int id);
    int GetNodeLengthByName(void* name);
    int GetNodeLengthById(unsigned int param_1);
};

// FUNCTION: 0x00A5F7A0
int AnimBase::GetNodeLengthById(unsigned int id)
{
    int result = 0;
    if (id == 0) return 0;
    AnimClip* clip = GetNodeById(id);
    if (clip) {
        result = clip->GetLengthMs();
    } else {
        AnimModel* model = modelLods->currentModel;
        if (model && model->v4C()) {
            unsigned char found = 0;
            void* name = GdaTables::GetAnimName(id, &found);
            if (found) result = GetNodeLengthByName(name);
        }
    }
    return result;
}
