// Candidate for 0x00474770 OnlineFeatures::SendOnlineRecords.

struct OnlineRecordTarget {
    virtual void vf00();
    virtual void vf04();
    virtual __int64 vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void* vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void* vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void* vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* flags, void* data, int count);
};

void* FUN_0041E250();
void __stdcall _vector_constructor_iterator_(void* ptr, unsigned int size, int count, void (*ctor)());

namespace Stub {
void ZeroDwords_0_4_8();
}

class OnlineFeatures {
public:
    unsigned char SendOnlineRecords(void* data, int count);
private:
    char pad0[0xDE];
    unsigned char unkDE;
};

struct OnlineRecordLocal {
    OnlineRecordLocal();
    __int64 value;
    int flag;
};

// FUNCTION: 0x00474770
unsigned char OnlineFeatures::SendOnlineRecords(void* data, int count)
{
    if (count > 0) {
        if (FUN_0041E250() != 0) {
            if (unkDE == 0) {
                OnlineRecordTarget* t = (OnlineRecordTarget*)FUN_0041E250();
                OnlineRecordTarget* r = (OnlineRecordTarget*)t->vf3C();
                if (r != 0) {
                    r->vf54(0, data, count);
                    return 1;
                }
            } else {
                OnlineRecordTarget* t = (OnlineRecordTarget*)FUN_0041E250();
                OnlineRecordTarget* r = (OnlineRecordTarget*)t->vf48();
                if (r != 0) {
                    OnlineRecordTarget* s = (OnlineRecordTarget*)r->vf28();
                    if (s != 0) {
                        OnlineRecordLocal local[1];
                        OnlineRecordTarget* t2 = (OnlineRecordTarget*)FUN_0041E250();
                        OnlineRecordTarget* r2 = (OnlineRecordTarget*)t2->vf48();
                        OnlineRecordTarget* s2 = (OnlineRecordTarget*)r2->vf28();
                        local[0].value = s2->vf08();
                        local[0].flag = 1;
                        OnlineRecordTarget* t3 = (OnlineRecordTarget*)FUN_0041E250();
                        OnlineRecordTarget* r3 = (OnlineRecordTarget*)t3->vf3C();
                        r3->vf54(&local, data, count);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
