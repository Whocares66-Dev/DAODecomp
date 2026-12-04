// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include <intrin.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "ErrorQueue.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ConnectionSession.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma intrinsic(_ReadWriteBarrier)

// From src/ThirdParty_Fesl/0x004321C0_FUN_004321C0.cpp
// FUNCTION: 0x004321C0
Fesl::CountryActivation::CountryActivation(int mode, const LoginCredentials &data, bool optInFlag, int countryFlags)
    : type(4)
{
    this->data = data;
    int last = *(volatile int *)&countryFlags;
    int first = mode;
    bool flag = optInFlag;
    *(volatile int *)&this->countryFlags = last;
    *(volatile char *)&countryCode[0] = 0;
    *(volatile int *)&this->mode = first;
    *(volatile bool *)&this->optInFlag = flag;
}

// From src/ThirdParty_Fesl/0x00432220_FUN_00432220.cpp
// FUNCTION: 0x00432220
Fesl::SessionSettings &Fesl::SessionSettings::operator=(const SessionSettings &other)
{
    mode = other.mode;
    flags = other.flags;
    const char *src = other.names.text;
    char *dst = names.text;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x40);
    enabled = other.enabled;
    flag449 = other.flag449;
    for (int i = 0; i < 16; ++i)
        locale[i] = other.locale[i];
    return *this;
}

// From src/ThirdParty_Fesl/0x004322F0_FUN_004322F0.cpp
// FUNCTION: 0x004322F0
Fesl::SessionSettings::SessionSettings(const char *locale, int mode, int flags, const SessionNames *names)
{
    this->mode = mode;
    this->flags = flags;
    char *p = this->names.text;
    p[0] = 0;
    p[0x400] = 0;
    enabled = 0;
    flag449 = 0;
    if (names)
        this->names = *names;
    char *dst = this->locale;
    *dst = 0;
    if (!locale)
    {
        *dst = (char)(int)locale;
        return;
    }
    strncpy(dst, locale, 0x10);
}

// From src/ThirdParty_Fesl/0x00432360_FUN_00432360.cpp
// FUNCTION: 0x00432360
Fesl::NameRequest::NameRequest(const char *name, bool flag, const char **strings, int count)
{
    this->flag = flag;
    this->strings = 0;
    stringCount = 0;
    if (name != 0)
    {
        strncpy(this->name, name, 0x3f);
        this->name[0x3f] = 0;
    }
    SetStrings(strings, count);
}

// From src/ThirdParty_Fesl/0x004323B0_FUN_004323B0.cpp
// FUNCTION: 0x004323B0
inline __declspec(noinline) Fesl::NameRequest::~NameRequest()
{
    SetStrings(0, 0);
}

void EmitNameRequestDtor(Fesl::NameRequest *p)
{
    p->~NameRequest();
}

// Frees each entry, the vector's storage and the vector.
// From src/ThirdParty_Fesl/0x00433800_FUN_00433800.cpp
// FUNCTION: 0x00433800
void Fesl::CountryStore::Clear()
{
    if (entries)
    {
        for (Entries::iterator it = entries->begin(), end = entries->end(); it != end; ++it)
            Allocator::GetInstance()->vf08_Free(*it, 0);
        entries->~Entries();
        Allocator::GetInstance()->vf08_Free(entries, 0);
        entries = 0;
    }
}
