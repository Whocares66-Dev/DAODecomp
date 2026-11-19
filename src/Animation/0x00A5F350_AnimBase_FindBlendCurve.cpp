namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class K, class V> struct map {
    V* FindValueAddress(const K* key);
};
}

class AnimTbi {
public:
    char pad0[0x20];
    std::map<std::pair<const wchar_t*, const wchar_t*>, void*> blendCurves;
    void* FindBlendCurve(void* fromClip, void* toClip);
};

class AnimModelSub {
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
    virtual void* vf5C(void* tree, void* clip);
};

class AnimModel {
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
    virtual AnimModelSub* vf4C();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* field4;
};

class GdaTables {
public:
    static void* GetAnimName(int id, void* out);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0xF0 - 0x1C];
    AnimTbi* transitionMap;

    void* FindTreeNameForClip(void* clipName);
    void* FindBlendCurve(int idA, int idB, void* treeA, void* treeB);
};

// FUNCTION: 0x00A5F350
void* AnimBase::FindBlendCurve(int idA, int idB, void* treeA, void* treeB)
{
    AnimBase* self = this;
    void* result = 0;
    AnimModel* model = self->modelLods->field4;
    if (model != 0 && self->transitionMap != 0) {
        AnimModelSub* lod = model->vf4C();
        if (lod != 0) {
            void* clipA = GdaTables::GetAnimName(idA, &idA);
            char okB;
            void* clipB = GdaTables::GetAnimName(idB, &okB);
            if ((char)idA != 0 && okB != 0) {
                void* tA = treeA;
                if (treeA == 0) {
                    tA = self->FindTreeNameForClip(clipA);
                }
                void* tB = treeB;
                if (treeB == 0) {
                    tB = self->FindTreeNameForClip(clipB);
                }
                if (tA != 0 && tB != 0) {
                    void* curveA = lod->vf5C(tA, clipA);
                    void* curveB = lod->vf5C(tB, clipB);
                    if (curveA != 0 && curveB != 0) {
                        result = self->transitionMap->FindBlendCurve(curveA, curveB);
                    }
                }
            }
        }
    }
    return result;
}
