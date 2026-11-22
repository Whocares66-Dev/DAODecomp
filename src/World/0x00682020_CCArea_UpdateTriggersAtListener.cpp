extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    T* cap;
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T* At(unsigned int i) { if (first == 0 || i >= size()) return &s_default; return &(*this)[i]; }
    void FUN_005198D0(int a);
    void push_back(T* v);
};
}

namespace std {
template<class T> struct vector {
    int pad0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline unsigned int& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline unsigned int* At(unsigned int i) { if (first == 0 || i >= size()) return &ECBase::ECDynArray<unsigned int>::s_default; return &(*this)[i]; }
    void FUN_005198D0(int a);
    void* insert(void* result, void* container, void* where, void* value);
    void push_back(unsigned int* v);
    __forceinline void PushInline(unsigned int* v) {
        unsigned int s = size();
        if (s < (first ? (unsigned int)(end-first) : 0)) {
            unsigned int* l = last;
            *l = *v;
            last = l + 1;
        } else {
            struct { int a, b; } tmp;
            unsigned int* w = last;
            if (first > w) _invalid_parameter_noinfo();
            insert(&tmp, this, w, v);
        }
    }
};

}

class Core {
public:
    template<class T> bool VectorContains(T* v);
};

class CTrigger {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
    virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
    virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
    virtual void v3C(); virtual void v3D(); virtual void v3E(); virtual void v3F();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v4A(); virtual void v4B();
    virtual void v4C(); virtual void v4D(); virtual void v4E(); virtual void v4F();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v5A(); virtual void v5B();
    virtual void v5C(); virtual void v5D(); virtual void v5E(); virtual void v5F();
    virtual int ContainsPoint(void* position);
};

class CAreaListener {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
    virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
    virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
    virtual void v3C(); virtual void v3D(); virtual void v3E(); virtual void v3F();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v4A(); virtual void v4B();
    virtual void v4C(); virtual void v4D(); virtual void v4E(); virtual void v4F();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v5A(); virtual void v5B();
    virtual void v5C(); virtual void v5D(); virtual void v5E(); virtual void v5F();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v6A(); virtual void v6B();
    virtual void v6C(); virtual void v6D(); virtual void v6E(); virtual void v6F();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78();
    virtual void OnEnter(int a);
    virtual void OnLeave(int a);
};

class CGameObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual CAreaListener* GetListener();
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(unsigned int id);
    CTrigger* GetTriggerById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x348];
    ECBase::ECDynArray<unsigned int> reverbTriggerIds;
    ECBase::ECDynArray<unsigned int> volumeTriggerIds;
    ECBase::ECDynArray<unsigned int> soundsRegionsAtListener;
    std::vector<unsigned int>* reverbTriggersNow;
    std::vector<unsigned int>* reverbTriggersBefore;

    void UpdateTriggersAtListener(void* position);
};

// FUNCTION: 0x00682020
void CCArea::UpdateTriggersAtListener(void* position)
{
    soundsRegionsAtListener.FUN_005198D0(0);
    unsigned int n = volumeTriggerIds.size();
    for (unsigned int i = 0; i < n; i++) {
        CTrigger* t = g_clientExoApp->GetTriggerById(*volumeTriggerIds.At(i));
        if (t && t->ContainsPoint(position))
            soundsRegionsAtListener.push_back(volumeTriggerIds.At(i));
    }
    reverbTriggersBefore->FUN_005198D0(0);
    std::vector<unsigned int>* tmp = reverbTriggersBefore;
    reverbTriggersBefore = reverbTriggersNow;
    reverbTriggersNow = tmp;
    n = reverbTriggerIds.size();
    for (unsigned int i = 0; i < n; i++) {
        if (((Core*)&soundsRegionsAtListener)->VectorContains(reverbTriggerIds.At(i))) {
            unsigned int* p = reverbTriggerIds.At(i);
            reverbTriggersNow->PushInline(p);
        } else {
            CTrigger* t = g_clientExoApp->GetTriggerById(*reverbTriggerIds.At(i));
            if (t && t->ContainsPoint(position)) {
                unsigned int* p = reverbTriggerIds.At(i);
                reverbTriggersNow->push_back(p);
            }
        }
    }
    n = reverbTriggersNow->size();
    for (unsigned int i = 0; i < n; i++) {
        if (!((Core*)reverbTriggersBefore)->VectorContains(reverbTriggersNow->At(i))) {
            CGameObject* o = g_clientExoApp->GetGameObjectById(*reverbTriggersNow->At(i));
            if (o) o->GetListener()->OnEnter(1);
        }
    }
    n = reverbTriggersBefore->size();
    for (unsigned int i = 0; i < n; i++) {
        if (!((Core*)reverbTriggersNow)->VectorContains(reverbTriggersBefore->At(i))) {
            CGameObject* o = g_clientExoApp->GetGameObjectById(*reverbTriggersBefore->At(i));
            if (o) o->GetListener()->OnLeave(1);
        }
    }
}
