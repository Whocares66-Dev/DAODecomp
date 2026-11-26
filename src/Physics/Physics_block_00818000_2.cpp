#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    void Unlock();
private:
    int unk0;
    Multithreading::Mutex IMemoryFootprint_data;
};
}

extern unsigned char g_physicsReportErrors;

namespace Physics {
class ErrorStream {
public:
    static int __stdcall reportAssertViolation(char* param_1, char* param_2, int line);
};
}

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[2];
    void* unk8;
    void* GetNxActor(unsigned int index);
};
}

// From src/Physics/0x008186B0_Physics_PhysicsManager_Unlock.cpp
// FUNCTION: 0x008186B0
void Physics::PhysicsManager::Unlock() {
    IMemoryFootprint_data.Unlock();
}

// From src/Physics/0x00818AE0_Physics_ErrorStream_reportAssertViolation.cpp
// FUNCTION: 0x00818AE0
int __stdcall Physics::ErrorStream::reportAssertViolation(char* param_1, char* param_2, int line)
{
    if (g_physicsReportErrors != 0) {
        ECBase::ECString msg(L"access violation : ");
        msg.append(param_1);
        msg.append(L"(");
        msg.append(param_2);
        msg.append(L" line ");
        msg.append((long)line);
        msg.append(L")");
    }
    return 0;
}

// From src/Physics/0x008197B0_Physics_PhysicsParticleActor_GetNxActor.cpp
// FUNCTION: 0x008197B0
void* Physics::PhysicsParticleActor::GetNxActor(unsigned int index)
{
    if (index > 0) {
        return 0;
    }
    return unk8;
}
