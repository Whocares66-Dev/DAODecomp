namespace std {
    struct wstring { int pad[7]; wstring(const wchar_t*); ~wstring(); };
    template<class T> struct vector {
        int pad0;
        char* first;
        char* last;
        unsigned int size();
        void* VectorAtOrEmpty(unsigned int index);
        __forceinline unsigned int count() { return first == 0 ? 0 : (unsigned)((last - first) / 0x1c); }
        __forceinline char* at(unsigned int i) { if (i < count()) return first + i * 0x1c; return 0; }
    };
}

namespace ECBase {
    struct ECString { int pad[7]; };
    template<class T> struct ECDynArray { static char s_default[]; };
}

class AnimModelInst {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual bool ClipGroupTree(void* tree, void* clips);
    virtual void v18();
    virtual void* GetSelf();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelInst* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;

    void* FindTreeNameForClip(void* clipName);
    void ReleaseClipAttachments(void* clip);
    bool StopClipGroup(void* clips);
};

// FUNCTION: 0x00A60740
bool AnimBase::StopClipGroup(void* clips)
{
    AnimBase* volatile self = this;
    std::vector<std::wstring>* v = (std::vector<std::wstring>*)clips;
    bool result = false;
    AnimModelInst* model = modelLods->currentModel;
    if (model != 0) {
        AnimModelInst* m = (AnimModelInst*)model->GetSelf();
        if (m != 0) {
            void* tree = FindTreeNameForClip(v->VectorAtOrEmpty(0));
            if (tree != 0) {
                result = m->ClipGroupTree(tree, clips);
                unsigned int i = 0;
                if (v->size() > 0) {
                    unsigned int off = 0;
                    do {
                        char* clip;
                        if (v->first == 0 || i >= v->count()) {
                            clip = ECBase::ECDynArray<ECBase::ECString>::s_default;
                        } else {
                            clip = *(char* volatile*)&v->first + off;
                        }
                        self->ReleaseClipAttachments(clip);
                        ++i;
                        off += 0x1c;
                    } while (i < v->size());
                }
            }
        }
    }
    return result;
}
