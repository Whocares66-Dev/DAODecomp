#include "AddressTranslationTask.h"

struct hostent;

extern "C" __declspec(dllimport) hostent *__stdcall gethostbyname(const char *name);

// From src/Network/0x00A41560_AddressTranslationTask_Execute.cpp
// FUNCTION: 0x00A41560
int AddressTranslationTask::Execute(float unused)
{
    void *obj = holder18->sub;
    hostent *phVar2 = gethostbyname(hostName.c_str());
    int result;
    if (obj != 0)
    {
        void **vt = *(void ***)obj;
        ((void(__thiscall *)(void *, hostent *))vt[0x13c / 4])(obj, phVar2);
        result = 3;
    }
    else
    {
        result = 5;
    }
    ((void(__thiscall *)(void *, int))(*(void ***)this)[0])(this, 1);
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
