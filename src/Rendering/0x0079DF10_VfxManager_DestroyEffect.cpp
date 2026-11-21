// Candidate for 0x0079DF10 VfxManager::DestroyEffect. Check: python tools/daocheck.py <this file>

extern "C" unsigned long __stdcall GetTickCount();
struct unk_8byte { unsigned int a; void* b; unk_8byte(unsigned int x, void* y) { b = y; a = x; } };
typedef unk_8byte Pair;

class CCVisualEffect;
namespace std { template<class A, class B> struct pair { A first; B second; }; template<class T> class vector { public: int pad; unsigned int* first; unsigned int* last; unsigned int* end; void push_back(const T&); }; }
class Core : public std::vector<unk_8byte> {
public:
    template<class T> void VectorRemoveValue(T value);
    template<class T> bool VectorContains(T* value);
    template<class T> void GetVectorRange(unsigned int** a, unsigned int** b);

};

namespace ECBase { template<class T> class ECDynArray : public Core { public: T* At(unsigned int); }; }
namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCVisualEffectPool {
public:
    int pad[0x11];
    void Release(void* slot);
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    void DestroyEffect(void* effect);
    CCVisualEffectPool pool;
    Core list44;
    Core pendingLoads;
    ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> > kept;
    unsigned int keptCap;
};

class Anim {
public:
    virtual void* v00(); virtual void* v04(); virtual void* v08(); virtual void* v0C();
    virtual void* v10(); virtual void* v14(); virtual void* v18(); virtual void* v1C();
    virtual void* v20(); virtual void* v24(); virtual void* v28(); virtual void* v2C();
    virtual void* v30(); virtual void* v34(); virtual void* v38(); virtual void* v3C();
    virtual void* v40(); virtual void* v44(); virtual void* v48(); virtual void* v4C();
    virtual void* v50(); virtual void* v54(); virtual void* v58(); virtual void* v5C();
    virtual void** v60();
};

class Model {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4(); virtual void vD8(void* a);
    virtual void vDC(); virtual void vE0(void* a);
};

class Obj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4(); virtual void vD8(); virtual void vDC();
    virtual void vE0(); virtual void vE4(); virtual void vE8(); virtual void vEC();
    virtual void vF0(); virtual void vF4(); virtual void vF8(); virtual void vFC();
    virtual void v100(); virtual void v104(); virtual void v108();
};

class ObjById {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4(); virtual void vD8(); virtual void vDC();
    virtual void vE0(); virtual void vE4(); virtual void vE8(); virtual void vEC();
    virtual void vF0(); virtual void vF4(); virtual void vF8(); virtual void vFC();
    virtual void v100(); virtual void v104(); virtual void v108();
    virtual Model* v10C();
};

// FUNCTION: 0x0079DF10
void VfxManager::DestroyEffect(void* effectArg)
{
    char* effect = (char*)effectArg;
    VfxManager* self = this;
    ObjById* obj = (ObjById*)g_clientExoApp->GetObjectById(*(unsigned int*)(effect + 0x450));
    if (obj != 0) {
        Model* model = obj->v10C();
        if (model != 0) {
            void** a = ((Anim*)(effect + 0x70))->v60();
            if (a != 0) {
                void* h = ((void**)a[6])[1];
                if (h != 0) {
                    if (*(char*)(effect + 0x440) == 1)
                        model->vE0(h);
                    else
                        model->vD8(h);
                }
            }
        }
    }
    list44.VectorRemoveValue((void*)&effectArg);
    bool pending;
    {
        unsigned int key = ((SmartData::Attribute*)(effect + 4))->Get();
        pending = pendingLoads.VectorContains(&key);
    }
    if (!pending) {
        ((Obj*)effect)->v108();
        unsigned int stamp = *(unsigned int*)(effect + 0x44c);
        unsigned int tick = GetTickCount();
        ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >* k = &kept;
        unsigned int minVal = 0xffffffff;
        unsigned int minIdx = 0;
        unsigned int count = 0;
        unsigned int* cur;
        unsigned int* stop;
        k->GetVectorRange<int>(&cur, &stop);
        for (unsigned int* p = cur; p < stop; p += 2) {
            if (*(unsigned int*)(p[1] + 0x44c) == stamp) {
                p[0] = tick;
                self->pool.Release(&effectArg);
                return;
            }
            if (p[0] < minVal) {
                minVal = p[0];
                minIdx = count;
            }
            count = count + 1;
        }
        unsigned int n;
        if (k->first == 0)
            n = 0;
        else
            n = (unsigned int)(((int)k->last - (int)k->first) >> 3);
        if (n >= self->keptCap) {
            unsigned int* slot = (unsigned int*)k->At(minIdx);
            self->pool.Release(slot + 1);
            slot[0] = tick;
            slot[1] = (unsigned int)effect;
            return;
        }
        k->push_back(Pair(tick, effect));
    }
}


