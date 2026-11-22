#include "Multithreading/ScopedLock.h"
namespace std {
struct wstring {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned int m_size;
    int unk18;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    unsigned int size() const { return m_size; }
    bool FUN_004C0F10(const wstring& other, unsigned int len) const;
    void resize(unsigned int newSize);
};
template<class T> struct vector {
    unsigned int unk0, first, last, end;
    void Vector_RemoveValue(const T& value);
};
template<class K, class V> struct map {
    void* find(void* outResult, const K& key);
    void erase(const K& key);
};
}
namespace ECBase {
// ECString has the same representation as its wstring base.
struct ECString {
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18;
    __forceinline ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    ~ECString();
};
}
__forceinline bool HasSuffix(const std::wstring& name, const wchar_t* suffix) {
    ECBase::ECString ext(suffix);
    return name.FUN_004C0F10(*(const std::wstring*)&ext, 4);
}
struct FindResult { void* head; void* node; bool found; };
template<class V> struct WStringMap : public std::map<std::wstring, V> {
    char pad[0x2C];
    void* FUN_006003E0(const std::wstring& key);
    V* GetFoundValue(FindResult* findResult);
};
struct TreeRecord { int unk0; int unk4; unsigned int flags; char unkC; bool unkD; };
class AnimModelState {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual bool vf1C(const std::wstring& name);
};
class AnimModel {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual AnimModelState* GetState();
};
class AnimModelLods { public: int pad0; AnimModel* currentModel; };
class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x38 - 0x1C];
    WStringMap<TreeRecord*> treeRecords;
    std::vector<std::wstring> treeNames;
    char pad2[0xF4 - 0x74];
    Multithreading::Mutex mutex;
    static WStringMap<int*> s_treesByName;
    bool RemoveTree(void* tree, unsigned int flags);
    void StopTreeAnimations(void* tree);
    void EraseSharedTreeClipCache(FindResult* r);
};
// FUNCTION: 0x00A62030
bool AnimBase::RemoveTree(void* tree, unsigned int flags)
{
    const std::wstring* treeName = (const std::wstring*)tree;
    bool result = true;
    unsigned int len = treeName->size();
    if (len > 0) {
        Multithreading::ScopedLock lock(&mutex, true);
        std::wstring name(*treeName);
        if (HasSuffix(name, L".anb")) {
            name.resize(name.m_size - 4);
        } else if (HasSuffix(name, L".cub")) {
            name.resize(name.m_size - 4);
        } else if (HasSuffix(name, L".dlb")) {
            name.resize(name.m_size - 4);
        }
        TreeRecord* rec = *(TreeRecord**)treeRecords.FUN_006003E0(name);
        if (rec != 0) {
            rec->flags &= ~flags;
            unsigned int remaining = rec->flags;
            bool stopMain = (flags & 1) != 0 && (remaining & 1) == 0;
            bool clear0 = (flags & 0xc) != 0 && (remaining & 0xc) == 0;
            bool clear4 = (flags & 2) != 0 && (remaining & 2) == 0;
            if (stopMain) {
                AnimModel* model = modelLods->currentModel;
                if (model != 0) {
                    AnimModelState* anim = model->GetState();
                    if (anim != 0) {
                        StopTreeAnimations(tree);
                        result = (anim->vf1C(name) & 1) != 0;
                    }
                }
            }
            if (clear0) rec->unk0 = 0;
            if (clear4) rec->unk4 = 0;
            if (rec->flags == 0) {
                FindResult findResult;
                s_treesByName.find(&findResult, name);
                if (findResult.found) {
                    int* refCount = *s_treesByName.GetFoundValue(&findResult);
                    --(*refCount);
                    if (*refCount == 0)
                        ((AnimBase*)&s_treesByName)->EraseSharedTreeClipCache(&findResult);
                }
                ((std::map<std::wstring, unsigned int>*)&treeRecords)->erase(name);
                delete rec;
                treeNames.Vector_RemoveValue(name);
            } else if ((flags & 0xa) != 0) {
                rec->unkD = true;
            }
        }
    }
    return result;
}
