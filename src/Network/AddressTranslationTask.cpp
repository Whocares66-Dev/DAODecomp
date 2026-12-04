#include "AddressTranslationTask.h"
#include "INetLayer.h"

struct hostent;

extern "C" __declspec(dllimport) hostent *__stdcall gethostbyname(const char *name);

// From src/Network/0x00A41560_AddressTranslationTask_Execute.cpp
// FUNCTION: 0x00A41560
int AddressTranslationTask::Execute(float unused)
{
    INetLayer *obj = static_cast<INetLayer *>(holder18->sub);
    hostent *phVar2 = gethostbyname(hostName.c_str());
    int result;
    if (obj != 0)
    {
        obj->SetResolvedHost(phVar2);
        result = 3;
    }
    else
    {
        result = 5;
    }
    delete this;
    return result;
}

// From src/Network/0x00A415C0_AddressTranslationTask_AddressTranslationTask.cpp
// FUNCTION: 0x00A415C0
AddressTranslationTask::AddressTranslationTask(NetHolder *owner, const ECBase::PoolCharString &name)
    : Multithreading::Task(4)
{
    holder18 = owner;
    hostName.assign(name, 0, 0xffffffff);
}
