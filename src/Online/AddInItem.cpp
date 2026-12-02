// The original translation unit of the object 0x004844D0..0x00484A70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <stdio.h>
#include <time.h>
#include "ECBase/ECString.h"
#include "AddInItem.h"
#include "DateTimeLocalization.h"
#include "EclipseGame.h"
#include "OfferManager.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &);

}

#include <stddef.h>

namespace
{
typedef AddInItem StdLayoutClass0;

typedef char StdOffset0_w00[offsetof(StdLayoutClass0, w00) == 0x0 ? 1 : -1];

typedef char StdOffset0_w1c[offsetof(StdLayoutClass0, w1c) == 0x1C ? 1 : -1];

typedef char StdOffset0_w118[offsetof(StdLayoutClass0, w118) == 0x118 ? 1 : -1];

typedef char StdOffset0_presentationFlags[offsetof(StdLayoutClass0, presentationFlags) == 0x134 ? 1 : -1];

typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, unk148) == 0x148 ? 1 : -1];

typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];

typedef char StdOffset0_unk1a0[offsetof(StdLayoutClass0, unk1a0) == 0x1A0 ? 1 : -1];

typedef char StdOffset0_textureQuality[offsetof(StdLayoutClass0, textureQuality) == 0x1AC ? 1 : -1];

typedef char StdOffset0_v1b0[offsetof(StdLayoutClass0, v1b0) == 0x1B0 ? 1 : -1];

typedef char StdOffset0_v1c0[offsetof(StdLayoutClass0, v1c0) == 0x1C0 ? 1 : -1];

typedef char StdSize0[sizeof(StdLayoutClass0) == 0x1D0 ? 1 : -1];

typedef char StdSizePrereq[sizeof(PrereqItem) == 0x40 ? 1 : -1];

typedef char StdSizePRC[sizeof(PRCItem) == 0x20 ? 1 : -1];

} // namespace

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned long long time, ECBase::ECString &outString);

}

#include "AddInRecord.h"
#include "Stub.h"
#include "CClientOptions.h"

// 0x004C3970, the address library's String::ToLowerAscii: __thiscall on an
// ECString (it reads the size at +0x14), the lower-cased copy returned by
// value. ECBase::ECString's member once ECString.h declares it.

extern CClientOptions *g_ClientOptions;

#include "XMLParser2/XMLAttributes.h"

template <> void std::list<Online::StringMap::value_type>::clear();

typedef ECBase::ECHashMap<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > AttributeMap;

template __forceinline AttributeMap::~ECHashMap();

// FUNCTION: 0x004844D0
AddInItem::~AddInItem()
{
}

// FUNCTION: 0x00484600
AddInRecord::~AddInRecord()
{
}

// FUNCTION: 0x004847A0
XMLParser2::XMLAttributes::~XMLAttributes()
{
}
