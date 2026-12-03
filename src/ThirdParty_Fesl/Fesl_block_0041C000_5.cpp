// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/TagFieldReader.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <stdio.h>

// From src/ThirdParty_Fesl/0x0041D080_FUN_0041D080.cpp
// FUNCTION: 0x0041D080
int Fesl::TagFieldReader::vf08(void *input)
{
    TagArchive *in = static_cast<TagArchive *>(input);
    unsigned short count = 0;
    in->ReadUInt16(&count);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = static_cast<char *>(allocator->vf07_Allocate(FUN_0041D1C0(), 2));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = static_cast<char *>(allocator->vf07_Allocate(vf1C(), 2));
    for (unsigned short i = 0; i < count; ++i)
    {
        in->ReadString(key, FUN_0041D1C0());
        in->ReadString(value, vf1C());
        FUN_0041D1D0(key, value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return in->stream->error;
}

// From src/ThirdParty_Fesl/0x0041E2B0_FUN_0041E2B0.cpp
// FUNCTION: 0x0041E2B0
unsigned int ServiceHubImpl::vf54()
{
    if (hostResolver != 0)
        return reinterpret_cast<unsigned int>(hostResolver->GetDomainPartition());
    return 0;
}

// From src/ThirdParty_Fesl/0x0041E430_FUN_0041E430.cpp
// FUNCTION: 0x0041E430
void ServiceHubImpl::DisconnectFesl()
{
    int result = -205;
    if (TransactorImpl *t = feslTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        feslConnection->FUN_00426A80();
    }
    if (TransactorImpl *t = theaterTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        theaterConnection->FUN_00426A80();
    }
}
