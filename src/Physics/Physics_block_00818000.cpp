#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    bool Lock(bool wait);
private:
    int unk0;
    Multithreading::Mutex IMemoryFootprint_data;
};
}

extern unsigned char g_physicsReportErrors;

namespace Physics {
class ErrorStream {
public:
    static void __stdcall reportError(int code, char* param_2, char* param_3, long param_4);
};
}

namespace Physics {

class KinematicTarget {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58();
    virtual void SetKinematicOn(int flags);   // slot 0x164
    virtual void SetKinematicOff(int flags);  // slot 0x168
};

class PhysicsParticleActor {
public:
    virtual void Slot0();
    int pad0[1];
    KinematicTarget* unk8;
    int unkC;
    void SetKinematic(bool on);
};

}

// From src/Physics/0x00818680_Physics_PhysicsManager_Lock.cpp
// FUNCTION: 0x00818680
bool Physics::PhysicsManager::Lock(bool wait) {
    if (wait == true) {
        return IMemoryFootprint_data.Lock(-1);
    }
    return IMemoryFootprint_data.Lock(0);
}

// From src/Physics/0x00818870_Physics_ErrorStream_reportError.cpp
// FUNCTION: 0x00818870
void __stdcall Physics::ErrorStream::reportError(int code, char* param_2, char* param_3, long param_4)
{
    if (g_physicsReportErrors != 0) {
        ECBase::ECString msg(L"");
        msg.append(param_3);
        msg.append(L" (");
        msg.append(param_4);
        msg.append(L") :");
        switch (code) {
        case 1: msg.append(L"Invalid Parameter"); break;
        case 2: msg.append(L"Invalid Operation"); break;
        case 3: msg.append(L"Out of Memory"); break;
        case 4: msg.append(L"Internal Error"); break;
        default: msg.append(L"Unknown Error"); break;
        case 0x6b: msg.append(L"Assertion"); break;
        case 0xcd: msg.append(L"DB Info"); break;
        case 0xce: msg.append(L"DB Warning"); break;
        case 0xd0: msg.append(L"DB Print"); break;
        }
        msg.append(L": ");
        msg.append(param_2);
    }
}

// From src/Physics/0x00819770_Physics_PhysicsParticleActor_SetKinematic.cpp
// FUNCTION: 0x00819770
void Physics::PhysicsParticleActor::SetKinematic(bool on)
{
    if (unkC != 2) {
        if (on) {
            unk8->SetKinematicOn(0x80);
            unkC = 1;
            return;
        }
        unk8->SetKinematicOff(0x80);
        unkC = 0;
    }
}
