#include "ClientAIMaster.h"
#include "CVirtualMachine.h"
#include <list>
#include <string>
#include <vector>
#include <windows.h>
#include "Stub.h"
#include "SmartData/Attribute.h"
#pragma inline_depth(1)
#include "ECBase/ECString.h"

extern CVirtualMachine* g_VirtualMachine;


// From src/AI/0x00649990_ClientAIMaster_DiscardDelayedPayload.cpp
// FUNCTION: 0x00649990
void ClientAIMaster::DiscardDelayedPayload(int kind, void* payload)
{
    if (payload) {
        switch (kind) {
        case 1:
            g_VirtualMachine->DeleteScript((CVirtualMachineScript *)(payload));
            break;
        }
    }
}

// From src/AI/0x00649A40_ClientAIMaster_ClientAIMaster.cpp
// FUNCTION: 0x00649A40
ClientAIMaster::~ClientAIMaster()
{
    Stub* t = (Stub *)(timer);
    if (t) {
        t->NoOp();
        ::operator delete(t);
        timer = 0;
    }
}

// From src/AI/0x00649BE0_ClientAIMaster_AddObject.cpp
// FUNCTION: 0x00649BE0
int ClientAIMaster::AddObject(void* object)
{
    int n = 0;
    if (object != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)object + 4);
        if (attr->Get() == -1) {
        } else {
            int id = attr->Get();
            objectIds.push_back(id);
            n = n + 1;
        }
    }
    return n;
}

// From src/AI/0x00649C80_ClientAIMaster_FlushDeferredRemovals.cpp
// FUNCTION: 0x00649C80
void ClientAIMaster::FlushDeferredRemovals()
{
    for (unsigned i = 0; i < deferredRemovals.InlineSize(); ++i) {
        objectIds.ListRemoveValue(&deferredRemovals[i]);
    }
    deferredRemovals.Clear(false);
}

// From src/AI/0x006D3970_ClientAIMaster_AppendCommaText.cpp
// FUNCTION: 0x006D3970
void ClientAIMaster::AppendCommaText(void* text)
{
    scriptNames = (scriptNames + *(ECBase::ECString*)text) + L",";
}
