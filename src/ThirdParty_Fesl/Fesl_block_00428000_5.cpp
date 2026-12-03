// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ErrorQueue.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/TheaterService.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

namespace Fesl
{

} // namespace Fesl

