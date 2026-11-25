#include "SmartData/Attribute.h"
// Candidate for 0x00698850 CCObject::RaiseEnterOrExitEvent.



class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x234];
    int loadedFromSave;
};

class CDataArrays {
public:
    int pad0[8];
    void SetInteger(int index, void* value);
    void SetObject(int index, void* value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int key;
    int a;
    int b;
    char pad1[0x50 - 0x2c];
};

class CCObject {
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
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual int GetArea();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void EventHandler(int a, int b, void* c, int d, int e);
    virtual unsigned char OnAnimEventAnimationDone(void* eventRecord);
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual unsigned char OnAnimEventVFXInstant(void* eventRecord);
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow);
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual unsigned char vf19C();
    virtual void vf1A0();
    virtual unsigned char vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x42E - 0x14];
    int IsEventEnabled(unsigned int key);
};

// FUNCTION: 0x00698850
void CCObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow)
{
    CCArea* area = (CCArea*)GetArea();
    if (area == 0 || area->loadedFromSave == 0)
    {
        void* obj = attr4.Get();
        int key = enter ? 8 : 9;
        if (IsEventEnabled(key) == 1)
        {
            CScriptEvent* ev = new CScriptEvent();
            ev->key = key;
            ev->a = a;
            ev->b = b;
            ev->SetInteger(0, otherObject);
            ev->SetObject(0, obj);
            if (!runNow)
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, b, (int)obj, 10, (int)ev);
            else
                EventHandler(10, b, ev, 0, 0);
        }
    }
}
