// Candidate for 0x00486350 OnlineFeatures::Shutdown.
#include <windows.h>

void operator delete(void* p);

namespace ECBase {
template<class T> class ECDynArray {
public:
    void RemoveAt(unsigned int index);
    __forceinline int Size() const { return begin == 0 ? 0 : end - begin; }
    int pad0;
    T* begin;
    T* end;
};
}

class DADM {
public:
    void Shutdown();
    char pad[0x20];
};

struct OnlineRec40A { char pad[0x40A]; };
namespace std {
template<class T> class vector {
public:
    void _Tidy(unsigned char built);
};
}

class HttpManager {
public:
    ~HttpManager();
    void Abort();
    void Shutdown();
    char pad0[0x54];
    std::vector<OnlineRec40A> recs;
};

class LockerManager {
public:
    ~LockerManager();
    void Disconnect();
    char pad0[0x20];
    int field20;
};

class OfferManager {
public:
    ~OfferManager();
    void ReleaseAllOfferSources();
};

class ContentManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ~ContentManager();
};

namespace Gff4 {
class RootedFile {
public:
    ~RootedFile();
};
}

class Blob {
public:
    void FUN_004244C0();
};

namespace Fesl {
class Allocator {
public:
    static int GetInstance();
    static void Shutdown();
};
}

class Listener;
class Store {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Unregister(void* listener);
};
class StoreHolder {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual Store* GetStore();
};
class Engine {
public:
    virtual void v00();
    virtual void Release(void* who);
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void Log(int level, const char* text);
};

StoreHolder* FUN_0041E250();
Engine* FUN_0041E260();
void FUN_00427E20();
void FUN_0042EBD0();
namespace DirtySDK {
void LockerApiAbort(int p);
}

class OnlineFeatures {
public:
    void Shutdown();
private:
    char pad0[0x62];
    unsigned char unk62;
    char pad1[0xDC - 0x63];
    unsigned char unkDC;
    char pad2[0xE0 - 0xDD];
    unsigned char unkE0;
    unsigned char unkE1;
    char pad3[0x11C - 0xE2];
    ECBase::ECDynArray<unsigned int> list11c;
    char pad4[0x6B80 - 0x128];
    ECBase::ECDynArray<unsigned int> list6B80;
    char pad5[0x6CE0 - 0x6B8C];
    Blob* p6CE0;
    Blob* p6CE4;
    char pad6[0x6D08 - 0x6CE8];
    unsigned char unk6D08;
    char pad7[3];
    Blob* p6D0C;
    Blob* p6D10;
    Blob* p6D14;
    LockerManager* lockerManager;
    OfferManager* offerMgr;
    ContentManager* contentManager;
    ContentManager* contentManager2;
    HttpManager* httpManager;
    DADM dadm;
    char pad8[0x6EE8 - 0x6D4C];
    void* p6EE8;
    char pad9[0x6F10 - 0x6EEC];
    Gff4::RootedFile* file6F10;
};

// FUNCTION: 0x00486350
void OnlineFeatures::Shutdown()
{
    if (unk62 == 0) {
        dadm.Shutdown();
        ECBase::ECDynArray<unsigned int>* la = &list11c;
        while (la->Size() != 0) {
            la->RemoveAt(0);
        }
        la = &list6B80;
        while (la->Size() != 0) {
            la->RemoveAt(0);
        }
        if (Fesl::Allocator::GetInstance() != 0) {
            if (httpManager != 0) {
                httpManager->recs._Tidy(0);
                httpManager->Abort();
                httpManager->Shutdown();
            }
            if (unkE1 != 0) {
                Blob* b = p6CE0;
                if (b != 0) {
                    b->FUN_004244C0();
                    operator delete(b);
                    p6CE0 = 0;
                }
                b = p6CE4;
                if (b != 0) {
                    b->FUN_004244C0();
                    operator delete(b);
                    p6CE4 = 0;
                }
                unkE1 = 0;
            }
            if (unkE0 != 0 && FUN_0041E250() != 0) {
                if (FUN_0041E250()->GetStore() != 0) {
                    FUN_0041E250()->GetStore()->Unregister((char*)this + 4);
                    unkE0 = 0;
                }
            }
            if (unk6D08 != 0) {
                Blob* b = p6D0C;
                if (b != 0) {
                    b->FUN_004244C0();
                    operator delete(b);
                    p6D0C = 0;
                }
                b = p6D10;
                if (b != 0) {
                    b->FUN_004244C0();
                    operator delete(b);
                    p6D10 = 0;
                }
                unk6D08 = 0;
            }
            Blob* b14 = p6D14;
            if (b14 != 0) {
                b14->FUN_004244C0();
                operator delete(b14);
                p6D14 = 0;
            }
            if (lockerManager != 0) {
                if (lockerManager->field20 != 0) {
                    DirtySDK::LockerApiAbort(lockerManager->field20);
                }
                lockerManager->Disconnect();
            }
            if (offerMgr != 0) {
                offerMgr->ReleaseAllOfferSources();
            }
            Engine* eng = FUN_0041E260();
            if (eng != 0) {
                eng->Log(5, "Shutdown");
                while (unkDC != 0) {
                    FUN_0042EBD0();
                    Sleep(100);
                }
                eng->Release(this);
            }
            LockerManager* lm = lockerManager;
            if (lm != 0) {
                lm->~LockerManager();
                operator delete(lm);
                lockerManager = 0;
            }
            OfferManager* om = offerMgr;
            if (om != 0) {
                om->~OfferManager();
                operator delete(om);
                offerMgr = 0;
            }
            if (contentManager != 0) {
                delete contentManager;
                contentManager = 0;
            }
            if (contentManager2 != 0) {
                delete contentManager2;
                contentManager2 = 0;
            }
            HttpManager* hm = httpManager;
            if (hm != 0) {
                hm->~HttpManager();
                operator delete(hm);
                httpManager = 0;
            }
            FUN_00427E20();
            Fesl::Allocator::Shutdown();
            if (p6EE8 != 0) {
                operator delete(p6EE8);
                p6EE8 = 0;
            }
        }
        Gff4::RootedFile* rf = file6F10;
        if (rf != 0) {
            rf->~RootedFile();
            operator delete(rf);
            file6F10 = 0;
        }
        unk62 = 1;
    }
}
