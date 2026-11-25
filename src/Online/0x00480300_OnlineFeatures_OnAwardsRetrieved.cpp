#include "ECBase/ECString.h"
void operator delete(void*);


class ObjA {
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
    virtual void* vf3C();
};

class ObjB {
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
    virtual void* vf24();
};

class ObjC {
public:
    virtual void vf00();
    virtual int vf04();
    virtual void vf08();
    virtual void* vf0C(int index);
};

class ObjD {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void* vf0C();
};

ObjA* FUN_0041E250();

class OnlineFeatures {
public:
    void OnAwardsRetrieved(int errorCode);
    void LogAwardList(void* awardList);
    ECBase::ECString GetFeslErrorText(int code, int count, int entries);
    char pad0[0x138];
    unsigned char unk138;
};

// FUNCTION: 0x00480300
void OnlineFeatures::OnAwardsRetrieved(int errorCode)
{
    int zero = 0;
    if (errorCode != 0) {
        ECBase::ECString msg = ((OnlineFeatures*)((char*)this - 4))->GetFeslErrorText(errorCode, zero, zero);
        msg.ToNarrow();
        unk138 = 0;

    } else {
        if (FUN_0041E250() != 0) {
            ObjB* b = (ObjB*)FUN_0041E250()->vf3C();
            if (b != (ObjB*)zero) {
                ObjC* c = (ObjC*)b->vf24();
                if (c != (ObjC*)zero) {
                    int i = 0;
                    if (c->vf04() > 0) {
                        do {
                            ObjD* d = (ObjD*)c->vf0C(i);
                            if (d != 0) {
                                void* award = d->vf0C();
                                if (award != 0) {
                                    unk138 = 1;
                                    ((OnlineFeatures*)((char*)this - 4))->LogAwardList(award);
                                }
                            }
                            i = i + 1;
                        } while (i < c->vf04());
                    }
                }
            }
        }
    }
}


