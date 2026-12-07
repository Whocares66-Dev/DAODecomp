// The original translation unit of the object 0x0041CAD0..0x00431160 (Fesl core: parameters, services, transactor,
// service hub), functions in exe order (dev/translation-units.md section 6: the library's first object).

// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "Fesl/DebugImpl.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include <new>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Fesl/IntrusiveList.h"
#include "Fesl/FeslDate.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/ServiceHub.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TitleInfo.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/AchievementManagerParameters.h"
#include "Fesl/AssociationManagerParameters.h"
#include "Fesl/ClubManagerParameters.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/TitleParameters.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041D1B0.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/RegisteredService.h"
#include "Fesl/Transactor.h"
#include "Fesl/HostResolver.h"
#include "Fesl/ConnectionStateSource.h"
#include "Fesl/ServerInfo.h"
#include "Fesl/GameManagerParameters.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/SystemService.h"
#include "Fesl/StateMachine.h"
#include "Fesl/ConnectionStateHandler.h"
#include <EASTL/algorithm.h>
#include <math.h>
#include <intrin.h>

extern unsigned char DAT_00BF1DE8;

extern Fesl::Debug *DAT_00C1D9E8;

void __cdecl FUN_0041DF70(int context, const char *text);

static void __cdecl NoOp()
{
}

#include "Fesl/FeslDateTime.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/ChangeRecord.h"
#include "Fesl/FeslUnknown_0041DD20.h"

extern const char *DAT_00BF1084;

#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/TreeNode.h"
#include "Fesl/FeslUnknown_00442DD0.h"
#include "Fesl/DefaultConnectionManager.h"

void *__cdecl FUN_0041CDD0(unsigned, const char *, int);

void __cdecl FUN_0041CDE0(void *, int);

extern bool DAT_00C1D9FC;

extern bool DAT_00C1D9FD;

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

#include "Fesl/AchievementManagerParametersImpl.h"
#include "Fesl/AssociationManagerParametersImpl.h"
#include "Fesl/ClubManagerParametersImpl.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/TitleInfoImpl.h"

extern const char DAT_00AE4158[] = "\n%s\n";

extern Fesl::TitleParametersImpl *DAT_00C1DA08;

#include "DirtySDK/TelemApi.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/TelemetryToken.h"

const char *FUN_0041E700();

#include "Fesl/UserInfoRecord.h"
#include "Fesl/AchievementRecordReader.h"
#include "DirtySDK/TagField.h"

#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslAlloc.h"
#include "Fesl/ContainerAllocator.h"
#include <EASTL/allocator.h>
#include <EASTL/string.h>
#include "Fesl/TagFieldReader.h"

static __forceinline void Dispatch(Fesl::MemberCallback *callback, int value, int context)
{
    if (callback->dispatch)
        callback->dispatch(callback, value, context);
    else if (callback->storage.plain)
        callback->storage.plain(value, context);
}

static __forceinline void Dispatch(FeslCallback cb, Fesl::TxnPacket *data, const void *bytes, unsigned size)
{
    Fesl::MemberCallback mcb;
    memcpy(&mcb, &cb, sizeof(mcb));
    if (mcb.statusDispatch)
        mcb.statusDispatch(&mcb, data, bytes, size);
    else if (mcb.storage.statusPlain)
        mcb.storage.statusPlain(data, bytes, size);
}

static __forceinline void Dispatch(FeslCallback cb, Fesl::TxnPacket *data, int arg)
{
    Fesl::MemberCallback mcb;
    memcpy(&mcb, &cb, sizeof(mcb));
    if (mcb.packetDispatch)
        mcb.packetDispatch(&mcb, data, arg);
    else if (mcb.storage.packetPlain)
        mcb.storage.packetPlain(data, arg);
}

static __forceinline void DispatchStatus(Fesl::MemberCallback *cb, Fesl::TxnPacket *value, void *data, int extra)
{
    if (cb->statusDispatch)
        cb->statusDispatch(cb, value, data, extra);
    else if (cb->storage.statusPlain)
        cb->storage.statusPlain(value, data, extra);
}

#include "Fesl/DomainPartition.h"
#include "FeslText.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/TheaterService.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"

extern const char *DAT_00BF1490;

namespace Fesl
{
extern unsigned char g_theaterCommandsInitialized;

extern const char *g_theaterDomain;

extern const char *g_errorCodeKey;

extern LegacyCommand g_thtrCmdUSER;
extern LegacyCommand g_thtrCmdRLST;
extern LegacyCommand g_thtrCmdRDAT;
extern LegacyCommand g_thtrCmdLLST;
extern LegacyCommand g_thtrCmdLDAT;
extern LegacyCommand g_thtrCmdGLST;
extern LegacyCommand g_thtrCmdGDAT;
extern LegacyCommand g_thtrCmdGDET;
extern LegacyCommand g_thtrCmdPDAT;
extern LegacyCommand g_thtrCmdCGAM;
extern LegacyCommand g_thtrCmdUGAM;
extern LegacyCommand g_thtrCmdUGDE;
extern LegacyCommand g_thtrCmdUPLA;
extern LegacyCommand g_thtrCmdUBRA;
extern LegacyCommand g_thtrCmdEGAM;
extern LegacyCommand g_thtrCmdEGEG;
extern LegacyCommand g_thtrCmdECNL;
extern LegacyCommand g_thtrCmdEGRQ;
extern LegacyCommand g_thtrCmdEGRS;
extern LegacyCommand g_thtrCmdQLEN;
extern LegacyCommand g_thtrCmdPENT;
extern LegacyCommand g_thtrCmdPLVT;
extern LegacyCommand g_thtrCmdRGAM;
extern LegacyCommand g_thtrCmdPING;
extern LegacyCommand g_thtrCmdHOMG;
extern LegacyCommand g_thtrCmdHMRQ;
extern LegacyCommand g_thtrCmdKICK;
extern LegacyCommand g_thtrCmdGREM;
extern LegacyCommand g_thtrCmdKGAM;
extern LegacyCommand g_thtrCmdABUS;
extern LegacyCommand g_thtrCmdDISC;
extern LegacyCommand g_thtrCmdRESV;
extern LegacyCommand g_thtrCmdKEEP;
extern LegacyCommand g_thtrCmdHGAM;
extern LegacyCommand g_thtrCmdGRST;
extern LegacyCommand g_thtrCmdRCLM;
extern LegacyCommand g_thtrCmdPCNT;
extern LegacyCommand g_thtrCmdHLST;
extern LegacyCommand g_thtrCmdHACK;
extern LegacyCommand g_thtrCmdHXFR;
extern LegacyCommand g_thtrCmdHTSN;
extern LegacyCommand g_thtrCmdHTRS;
extern LegacyCommand g_thtrCmdHTFN;
extern LegacyCommand g_thtrCmdRSRQ;
extern LegacyCommand g_thtrCmdRSCL;
extern LegacyCommand g_thtrCmdQENT;
extern LegacyCommand g_thtrCmdQLVT;
extern LegacyCommand g_thtrCmdDQEG;
extern LegacyCommand g_thtrCmdQKCK;
extern LegacyCommand g_thtrCmdUQUE;

} // namespace Fesl

extern Fesl::LegacyCommand DAT_00bf1b70;

extern const char *DAT_00BF1494;

extern const char *PTR_s_localizedMessage_00bf1488;

#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/ConnectionStateNotifier.h"

extern ServiceHubImpl *DAT_00C1D9E4;

#include "Fesl/FeslUnknown_00420B10.h"

extern int DAT_00C1DA0C;

#include "Fesl/TransactionTransport.h"

extern const char *DAT_00BF148C;

#include "Fesl/CriticalSection.h"

extern DirtySDK::NetCrit g_plasmaGlobalCrit;

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

extern unsigned short DAT_00BF1480;

#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/GameSummaryServiceRegistration.h"
#include "Fesl/RankingServiceRegistration.h"
#include "Fesl/AchievementManagerRegistration.h"
#include "Fesl/TelemetryManagerRegistration.h"
#include "Fesl/TxnService.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/ChunkService.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/ConnectionState1.h"
#include "Fesl/ConnectionState2.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState18.h"

using namespace Fesl;

Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub); // 0x0042B8B0

Fesl::UserManagerImpl *FUN_00443550(ServiceHubImpl *hub); // 0x00443550

void FUN_0042EBD0(); // 0x0042EBD0: idles the FESL services

void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction); // 0x0042F070: logs a packet

#include "Fesl/GameSummaryService.h"

namespace Fesl
{
class RankingService;

}

Fesl::RankingService *FUN_00428870(ServiceHubImpl *hub);

#include "Fesl/AchievementService.h"

namespace Fesl
{
class AchievementManagerImpl;

}

Fesl::AchievementManagerImpl *FUN_004405D0(ServiceHubImpl *hub);

#include "Fesl/RankingService.h"
#include "DirtySDK/Util.h"

extern const char s_feslTagFieldTypeChars[8] = {'g', 's', 'm', 'x', 'r', 't', 'l', 'f'};

static const unsigned char s_hexHi[] = "0000000000000000111111111111111122222222222222223333333333333333"
                                       "4444444444444444555555555555555566666666666666667777777777777777"
                                       "88888888888888889999999999999999aaaaaaaaaaaaaaaabbbbbbbbbbbbbbbb"
                                       "ccccccccccccccccddddddddddddddddeeeeeeeeeeeeeeeeffffffffffffffff";

static const unsigned char s_hexLo[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

extern const unsigned char DAT_00ae1108[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, 0x00, 0x00, 0x00,
    0x5F, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

extern char DAT_00bf1482;

int FUN_0041E160(unsigned value);

void FUN_00420510(int count, const char *input, char *output); // 0x00420510, src/ThirdParty_Fesl/Base64.cpp

extern const char DAT_00AE3BB0[];

extern const char DAT_00AE3BB8[];

namespace Fesl
{
static __forceinline unsigned GetFragmentationSize()
{
    TitleParametersImpl *parameters = DAT_00C1DA08;
    return static_cast<const FrameworkParameters *>(parameters->GetFrameworkParameters())->GetPacketFragmentationSize();
}

__forceinline bool TxnPacket::HasChunks() const
{
    return first != 0 && first != last;
}

__forceinline unsigned TxnPacket::GetSize() const
{
    if (length == 0)
        return capacity;
    return length;
}

__forceinline bool TxnPacket::Chunk::RemoveFromChain(TxnPacket *owner, const char *key)
{
    Chunk *node = this;
    do
    {
        char *field = owner->first->Data();
        if (DirtySDK::TagFieldFind(field, key))
        {
            DirtySDK::TagFieldDelete(field, key);
            return true;
        }
        node = node->next;
    } while (node);
    return false;
}

} // namespace Fesl

static const char s_base64EncodeTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static const signed char s_base64DecodeTable[80] = {
    62, -1, -1, -1, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1, -1, 0,  1,  2,  3,  4,
    5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1, -1,
    26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51};

namespace Fesl
{
// Decodes trailing padded base64 block (1 or 2 bytes) into out.

}

#include "Fesl/FeslUnknown_00420960.h"

extern Fesl::HandlerKey DAT_00BF17C8;

extern Fesl::HandlerKey DAT_00BF172C;

extern Fesl::HandlerKey DAT_00BF1738;

extern Fesl::HandlerKey DAT_00BF1744;

#include <stddef.h>
#include "ErrorQueue.h"
#include <EASTL/internal/fixed_pool.h>

static __forceinline void RotateRight(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->mpNodeLeft;
    node->mpNodeLeft = child->mpNodeRight;
    if (child->mpNodeRight)
        child->mpNodeRight->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeRight)
        node->mpNodeParent->mpNodeRight = child;
    else
        node->mpNodeParent->mpNodeLeft = child;
    child->mpNodeRight = node;
    node->mpNodeParent = child;
}

static __forceinline void RotateLeft(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->mpNodeRight;
    node->mpNodeRight = child->mpNodeLeft;
    if (child->mpNodeLeft)
        child->mpNodeLeft->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeLeft)
        node->mpNodeParent->mpNodeLeft = child;
    else
        node->mpNodeParent->mpNodeRight = child;
    child->mpNodeLeft = node;
    node->mpNodeParent = child;
}

#include "Fesl/HandlerMap.h"
#include "Fesl/FeslUnknown_00425940.h"

namespace Fesl
{
extern HandlerKey g_chunkCmdGetNextChunk;

extern LegacyCommand g_chunkCmdExpireAllChunks;

extern const char *g_chunkDomain;

extern unsigned char g_chunkCommandsInitialized;

extern LegacyCommand *g_chunkCommandTable[];

extern const char *g_fplaDomain;

extern HandlerKey g_fplaCmdEnterLocation;

extern LegacyCommand g_fplaCmdLeaveLocation;

extern LegacyCommand g_fplaCmdKickFromLocation;

extern char g_acctCommandsInitialized;

extern const char *g_acctDomain;

extern LegacyCommand g_acctCmdNuLogin;

extern LegacyCommand g_acctCmdNuAddAccount;

extern LegacyCommand g_acctCmdNuAddPersona;

extern LegacyCommand g_acctCmdNuDisablePersona;

extern LegacyCommand g_acctCmdGetCountryList;

extern LegacyCommand g_acctCmdNuGetTos;

extern LegacyCommand g_acctCmdNuCreateEncryptedToken;

extern LegacyCommand g_acctCmdNuSuggestPersonas;

extern LegacyCommand g_acctCmdNuLoginPersona;

extern LegacyCommand g_acctCmdNuUpdatePassword;

extern LegacyCommand g_acctCmdNuGetAccount;

extern LegacyCommand g_acctCmdNuGetAccountByNuid;

extern LegacyCommand g_acctCmdNuGetAccountByPS3Ticket;

extern LegacyCommand g_acctCmdNuGetPersonas;

extern LegacyCommand g_acctCmdNuUpdateAccount;

extern LegacyCommand g_acctCmdGameSpyPreAuth;

extern LegacyCommand g_acctCmdNuXBL360Login;

extern LegacyCommand g_acctCmdNuXBL360AddAccount;

extern LegacyCommand g_acctCmdNuPS3Login;

extern LegacyCommand g_acctCmdNuPS3AddAccount;

extern LegacyCommand g_acctCmdTransactionException;

extern LegacyCommand g_acctCmdNuLookupUserInfo;

extern LegacyCommand g_acctCmdNuSearchOwners;

extern LegacyCommand g_acctCmdGetTelemetryToken;

extern LegacyCommand g_acctCmdNuGetEntitlements;

extern LegacyCommand g_acctCmdNuGetEntitlementCount;

extern LegacyCommand g_acctCmdNuEntitleGame;

extern LegacyCommand g_acctCmdNuEntitleUser;

extern LegacyCommand g_acctCmdGetLockerURL;

extern LegacyCommand *g_acctCommandTable[];

} // namespace Fesl

#include "Fesl/CountryListReader.h"
#include "Fesl/CountryRecord.h"
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/NameListReader.h"
#include "Fesl/PersonaListReader.h"
#include "Fesl/UserInfoListReader.h"
#include "Fesl/FeslUnknown_00421E00.h"

namespace Fesl
{
extern char g_achiCommandsInitialized;

extern const char *g_achiDomain;

extern LegacyCommand g_achiCmdGetOwnerAchievements;

extern LegacyCommand g_achiCmdGetOwnerAchievementsByGroup;

extern LegacyCommand g_achiCmdGetAchievementDefinitions;

extern LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup;

extern LegacyCommand g_achiCmdGetAchievementGroupDefinitions;

extern LegacyCommand g_achiCmdGetAchievementHistories;

extern LegacyCommand g_achiCmdGetAchievementHistoriesByGroup;

extern LegacyCommand g_achiCmdSetAchievements;

extern LegacyCommand g_achiCmdUnsetAchievements;

extern LegacyCommand g_achiCmdSynchAchievements;

extern LegacyCommand g_achiCmdEvalAchievements;

extern LegacyCommand g_achiCmdEvalAchievementsByGroup;

extern LegacyCommand g_achiCmdAchievementStatusChange;

} // namespace Fesl

#include "Fesl/NextChunkReader.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/FeslUnknown_00426370.h"

Fesl::TagFieldReader::~TagFieldReader()
{
}

#include <EASTL/fixed_vector.h>
#include "Fesl/ExceptionListReader.h"
#include "Fesl/HelloResponse.h"

#pragma pack(push, 1)

struct CurrentTimeText
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};

#pragma pack(pop)

namespace Fesl
{
extern const char *g_fsysDomain;

extern LegacyCommand g_fsysCmdHello;

extern LegacyCommand g_fsysCmdPing;

extern LegacyCommand g_fsysCmdGoodbye;

extern LegacyCommand g_fsysCmdSuicide;

extern LegacyCommand g_fsysCmdMemCheck;

extern LegacyCommand g_fsysCmdGetPingSites;

extern bool g_fsysCommandsInitialized;

} // namespace Fesl

#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"

struct MemcheckText16
{
    int v[4];
};

struct MemcheckText32
{
    int v[8];
};

struct MemcheckEntry
{
    unsigned addr;
    int len;
};

static __forceinline int FieldNumber(const char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(field, fallback);
}

static __forceinline void FieldString(const char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, out, size, "");
}

__forceinline bool ReadMemcheckString(const char *p, MemcheckText32 &value)
{
    if (p)
    {
        FieldString(p, (char *)&value, 32);
        return true;
    }
    ((char *)&value)[0] = 0;
    return false;
}

namespace Fesl
{
extern unsigned char g_gsumCommandsInitialized;

extern const char *g_gsumDomain;

extern LegacyCommand g_gsumCmdGetSessionId;

extern LegacyCommand g_gsumCmdStartReport;

extern LegacyCommand g_gsumCmdAddGameSummary;

extern LegacyCommand g_gsumCmdAddTeamInfo;

extern LegacyCommand g_gsumCmdAddPlayerInfo;

extern LegacyCommand g_gsumCmdAddGameEvents;

extern LegacyCommand g_gsumCmdAddGameData;

extern LegacyCommand g_gsumCmdAddStats;

extern LegacyCommand g_gsumCmdAddAchievements;

extern LegacyCommand g_gsumCmdEndReport;

extern LegacyCommand g_gsumCmdGetGameHistory;

extern LegacyCommand g_gsumCmdGetGameSummary;

extern LegacyCommand g_gsumCmdGetPlayerInfo;

extern LegacyCommand g_gsumCmdGetTeamInfo;

extern LegacyCommand g_gsumCmdGetGameData;

extern LegacyCommand g_gsumCmdGetGameEvents;

} // namespace Fesl

extern Fesl::LegacyCommand DAT_00BF19E4;

#include <ctype.h>
#include <EASTL/memory.h>
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/NameRequest.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/ConnectionState17.h"
#include "Fesl/ConnectionState0.h"
#include "Fesl/ConnectionState4.h"
#include "Fesl/LoginActivation.h"
#include "Fesl/ConnectionState10.h"

using Fesl::TxnPacket;

typedef TransactorImpl::Transactions::base_type TransactionVector;

typedef eastl::VectorBase<Fesl::PendingTransaction, TransactorImpl::Transactions::fixed_allocator_type>
    TransactionVectorBase;

__forceinline Fesl::ContainerAllocator::ContainerAllocator(const ContainerAllocator &other)
{
}

static __forceinline void ClearPendingTransaction(Fesl::PendingTransaction *p)
{
    p->state = 0;
    p->id = 0;
    p->response = 0;
    p->context = 0;
    p->timeout = 0;
    p->block = 0;
    p->payloadSize = 0;
    p->callback.Clear();
    p->statusCallback.Clear();
    p->debugError = 0;
}

int FUN_0042F420(TxnPacket *packet, const char *direction, Fesl::AriesConnection *transport);

#include "DirtySDK/Socket.h"
#include "DirtySDK/SocketLookup.h"

namespace DirtySDK
{
SocketLookupRec *__cdecl ProtoNameAsync(const char *name, int timeout);
}

namespace Fesl
{
extern char g_rankCommandsInitialized;

extern const char *g_rankDomain;

extern LegacyCommand g_rankCmdUpdateStats;

extern LegacyCommand g_rankCmdGetStats;

extern LegacyCommand g_rankCmdGetRankedStats;

extern LegacyCommand g_rankCmdGetStatsForOwners;

extern LegacyCommand g_rankCmdGetRankedStatsForOwners;

extern LegacyCommand g_rankCmdGetTopN;

extern LegacyCommand g_rankCmdGetTopNAndMe;

extern LegacyCommand g_rankCmdGetTopNAndStats;

extern LegacyCommand g_rankCmdGetDateRange;

extern LegacyCommand g_rankCmdTransactionException;

extern LegacyCommand *g_rankCommandTable[];

} // namespace Fesl

#include "Fesl/StatsReader.h"

namespace Fesl
{
struct FeslStatEntryOut
{
    StatsReader::Stat *p;
};

} // namespace Fesl

extern Fesl::HandlerKey DAT_00BF17C8;

extern Fesl::HandlerKey DAT_00BF172C;

extern Fesl::HandlerKey DAT_00BF1738;

extern Fesl::HandlerKey DAT_00BF1744;

void *__stdcall FUN_004214A0(unsigned);

namespace Fesl
{
extern LegacyCommand *g_achiCommandTable[];

} // namespace Fesl

static __forceinline int ConnectAries(unsigned short port, unsigned ip, DirtySDK::ProtoAriesRef *aries)
{
    return DirtySDK::ProtoAriesConnect(aries, "fesl.ea.com", ip, port);
}

namespace Fesl
{
extern const char *g_fsysDomain;

extern LegacyCommand g_fsysCmdHello;

extern LegacyCommand g_fsysCmdPing;

extern LegacyCommand g_fsysCmdGoodbye;

extern LegacyCommand g_fsysCmdSuicide;

extern LegacyCommand g_fsysCmdMemCheck;

extern LegacyCommand g_fsysCmdGetPingSites;

extern bool g_fsysCommandsInitialized;

extern LegacyCommand *g_fsysCommandTable[];

} // namespace Fesl

static __forceinline void NotifyConnected(TransactorImpl *transactor)
{
    transactor->stateNotifier->NotifyStateChange(4, 0);
}

#include "Fesl/FeslStatService.h"

// FUNCTION: 0x0041CAD0 Fesl::Debug::`scalar deleting destructor'

// FUNCTION: 0x0041CAF0
Fesl::IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}

// FUNCTION: 0x0041CB00 Fesl::FeslDate::~FeslDate

namespace Fesl
{
// FUNCTION: 0x0041CB10 Fesl::NullLogger::vf10
// FUNCTION: 0x0041CB20 Fesl::NullLogger::vf18

extern unsigned char g_gsumCommandsInitialized;

extern const char *g_gsumDomain;

extern const char *g_gsumFinishTimeKey;

extern LegacyCommand g_gsumCmdGetSessionId;

extern LegacyCommand g_gsumCmdStartReport;

extern LegacyCommand g_gsumCmdAddGameSummary;

extern LegacyCommand g_gsumCmdAddTeamInfo;

extern LegacyCommand g_gsumCmdAddPlayerInfo;

extern LegacyCommand g_gsumCmdAddGameEvents;

extern LegacyCommand g_gsumCmdAddGameData;

extern LegacyCommand g_gsumCmdAddStats;

extern LegacyCommand g_gsumCmdAddAchievements;

extern LegacyCommand g_gsumCmdEndReport;

extern LegacyCommand g_gsumCmdGetGameHistory;

extern LegacyCommand g_gsumCmdGetGameSummary;

extern LegacyCommand g_gsumCmdGetPlayerInfo;

extern LegacyCommand g_gsumCmdGetTeamInfo;

extern LegacyCommand g_gsumCmdGetGameData;

extern LegacyCommand g_gsumCmdGetGameEvents;

} // namespace Fesl

extern Fesl::LegacyCommand DAT_00BF19E4;

namespace Fesl
{
extern LegacyCommand *g_gsumCommandTable[];

}

typedef eastl::VectorBase<
    int, eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, Fesl::ContainerAllocator> >
    FeslIntVectorBase;

typedef eastl::fixed_vector<Fesl::PendingTransaction, 128, true, Fesl::ContainerAllocator>::base_type
    FeslTransactionVector;

template <> void FeslTransactionVector::DoDestroyValues(Fesl::PendingTransaction *, Fesl::PendingTransaction *);

template <> inline FeslTransactionVector::size_type FeslTransactionVector::size() const
{
    return (size_type)(mpEnd - mpBegin);
}

template <> inline FeslTransactionVector::iterator FeslTransactionVector::begin()
{
    return mpBegin;
}

template <> inline FeslTransactionVector::reference FeslTransactionVector::operator[](size_type n)
{
    return *(mpBegin + n);
}

typedef eastl::fixed_vector<ServiceHubImpl::DeferredCall, 8, true, Fesl::ContainerAllocator>::base_type
    DeferredCallVector;

template <> inline DeferredCallVector::iterator DeferredCallVector::begin()
{
    return mpBegin;
}

template <> inline DeferredCallVector::iterator DeferredCallVector::end()
{
    return mpEnd;
}

template <> inline void DeferredCallVector::clear()
{
    mpEnd = mpBegin;
}

typedef eastl::VectorBase<
    Fesl::PendingTransaction,
    eastl::fixed_vector_allocator<sizeof(Fesl::PendingTransaction), 128, 4, 0, true, Fesl::ContainerAllocator> >
    FeslTransactionVectorBase;

void FUN_00422CF0(Fesl::DomainPartition *, Fesl::TxnPacket *);

struct FeslWrapper
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *f3();
};

struct FeslConnection
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(char *, int);
    virtual void f6(char *, int);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(char *);
};

struct FeslTimer
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(int);
};

struct FeslState
{
    char pad0[4];
    FeslConnection *connection;
    char pad8[0xd4];
    FeslTimer *timer;
};

struct FeslManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int);
};

__forceinline void Notify(FeslManager *m)
{
    m->f2(4, 0);
}

struct FeslRoot
{
    char pad[0x33c0];
    FeslManager *manager;
};

struct FeslHandler
{
    virtual FeslRoot *f0();
    FeslWrapper wrapper;
    char pad[8];
    bool initialized, enabled;
    void HandleHelloResponse(Fesl::TxnPacket *);
};

namespace Fesl
{
extern LegacyCommand *g_rankCommandTable[];

extern LegacyCommand g_rankCmdUpdateStats;

extern LegacyCommand g_rankCmdGetStats;

extern LegacyCommand g_rankCmdGetRankedStats;

extern LegacyCommand g_rankCmdGetStatsForOwners;

extern LegacyCommand g_rankCmdGetRankedStatsForOwners;

extern LegacyCommand g_rankCmdGetTopN;

extern LegacyCommand g_rankCmdGetTopNAndMe;

extern LegacyCommand g_rankCmdGetTopNAndStats;

extern LegacyCommand g_rankCmdGetDateRange;

} // namespace Fesl

void FUN_004277E0(Fesl::TxnPacket *object, const char *name, unsigned mask);

struct LookupCallback : Fesl::HostResolver::Callbacks
{
    __forceinline LookupCallback(void *target, const void *method, unsigned size)
    {
        Fesl::MemberCallback::Dispatch fn = Fesl::FUN_00431FA0;
        memcpy(&callback, &fn, sizeof(callback));
        payload.context = target;
        memcpy(payload.bytes, method, size);
    }
};

__forceinline const char *Environment(int mode)
{
    switch (mode)
    {
    case 0:
        return "stest";
    case 1:
        return "";
    case 2:
        return "scert";
    default:
        return "";
    }
}

void FUN_00420C20(const __int64 *, unsigned, char *, unsigned, char);

extern Fesl::LegacyCommand *PTR_PTR_00bf13b0[];

extern const char *PTR_DAT_00bf13ac;

namespace Fesl
{
extern char g_achiCommandsInitialized;

extern const char *g_achiDomain;

extern LegacyCommand g_achiCmdGetOwnerAchievements;

extern LegacyCommand g_achiCmdGetOwnerAchievementsByGroup;

extern LegacyCommand g_achiCmdGetAchievementDefinitions;

extern LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup;

extern LegacyCommand g_achiCmdGetAchievementGroupDefinitions;

extern LegacyCommand g_achiCmdGetAchievementHistories;

extern LegacyCommand g_achiCmdGetAchievementHistoriesByGroup;

extern LegacyCommand g_achiCmdSetAchievements;

extern LegacyCommand g_achiCmdUnsetAchievements;

extern LegacyCommand g_achiCmdSynchAchievements;

extern LegacyCommand g_achiCmdEvalAchievements;

extern LegacyCommand g_achiCmdEvalAchievementsByGroup;

extern LegacyCommand g_achiCmdAchievementStatusChange;

extern LegacyCommand *g_achiCommandTable[];

} // namespace Fesl

extern const float DAT_00AE1998;

extern Fesl::FeslHandlerNode *DAT_00BF149C[2];

namespace Fesl
{
extern const char *g_gsumFinishTimeKey;

}

struct FrameworkParamsFields
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void SetPS3SysutilCallback(bool, int);
    unsigned options;
    int ps3SysutilCallbackSlot;
    int packetFragmentationSize;
    int maxTelemetryEvents;
    int maxDefaultSimultaneousTxnCount;
    int extra;
    char pad1C[0x10];
    int maxActiveNpIdLookups;
    int npIdLookupThreadPriority;
};

struct ClubParamsFields
{
    void *vtable;
    char **clubAttributes;
    unsigned clubAttributeCount;
    char **clubMemberAttributes;
    unsigned clubMemberAttributeCount;
    int maxMyClubCount;
};

unsigned int *LowerBoundU32(unsigned int *first, unsigned int *last, const unsigned int &val);

extern const unsigned int DAT_00AE12A0[257] = {
    2u,          3u,          5u,          7u,          11u,         13u,         17u,         19u,         23u,
    29u,         31u,         37u,         41u,         43u,         47u,         53u,         59u,         61u,
    67u,         71u,         73u,         79u,         83u,         89u,         97u,         103u,        109u,
    113u,        127u,        137u,        139u,        149u,        157u,        167u,        179u,        193u,
    199u,        211u,        227u,        241u,        257u,        277u,        293u,        313u,        337u,
    359u,        383u,        409u,        439u,        467u,        503u,        541u,        577u,        619u,
    661u,        709u,        761u,        823u,        887u,        953u,        1031u,       1109u,       1193u,
    1289u,       1381u,       1493u,       1613u,       1741u,       1879u,       2029u,       2179u,       2357u,
    2549u,       2753u,       2971u,       3209u,       3469u,       3739u,       4027u,       4349u,       4703u,
    5087u,       5503u,       5953u,       6427u,       6949u,       7517u,       8123u,       8783u,       9497u,
    10273u,      11113u,      12011u,      12983u,      14033u,      15173u,      16411u,      17749u,      19183u,
    20753u,      22447u,      24281u,      26267u,      28411u,      30727u,      33223u,      35933u,      38873u,
    42043u,      45481u,      49201u,      53201u,      57557u,      62233u,      67307u,      72817u,      78779u,
    85229u,      92203u,      99733u,      107897u,     116731u,     126271u,     136607u,     147793u,     159871u,
    172933u,     187091u,     202409u,     218971u,     236897u,     256279u,     277261u,     299951u,     324503u,
    351061u,     379787u,     410857u,     444487u,     480881u,     520241u,     562841u,     608903u,     658753u,
    712697u,     771049u,     834181u,     902483u,     976369u,     1056323u,    1142821u,    1236397u,    1337629u,
    1447153u,    1565659u,    1693859u,    1832561u,    1982627u,    2144977u,    2320627u,    2510653u,    2716249u,
    2938679u,    3179303u,    3439651u,    3721303u,    4026031u,    4355707u,    4712381u,    5098259u,    5515729u,
    5967347u,    6456007u,    6984629u,    7556579u,    8175383u,    8844859u,    9569143u,    10352717u,   11200489u,
    12117689u,   13109983u,   14183539u,   15345007u,   16601593u,   17961079u,   19431899u,   21023161u,   22744717u,
    24607243u,   26622317u,   28802401u,   31160981u,   33712729u,   36473443u,   39460231u,   42691603u,   46187573u,
    49969847u,   54061849u,   58488943u,   63278561u,   68460391u,   74066549u,   80131819u,   86693767u,   93793069u,
    101473717u,  109783337u,  118773397u,  128499677u,  139022417u,  150406843u,  162723577u,  176048909u,  190465427u,
    206062531u,  222936881u,  241193053u,  260944219u,  282312799u,  305431229u,  330442829u,  357502601u,  386778277u,
    418451333u,  452718089u,  489790921u,  529899637u,  573292817u,  620239453u,  671030513u,  725980837u,  785430967u,
    849749479u,  919334987u,  994618837u,  1076067617u, 1164186217u, 1259520799u, 1362662261u, 1474249943u, 1594975441u,
    1725587117u, 1866894511u, 2019773507u, 2185171673u, 2364114217u, 2557710269u, 2767159799u, 2993761039u, 3238918481u,
    3504151727u, 3791104843u, 4101556399u, 4294967291u, 4294967291u,
};

struct FeslPoolNode
{
    FeslPoolNode *left;
    FeslPoolNode *right;
};

class FeslNodePool
{
  public:
    char pad0[0x18];
    FeslPoolNode *unk18;
    char pad1c[4];
    FeslPoolNode *unk20;
    FeslPoolNode *unk24;
    void FUN_0042E5A0(FeslPoolNode *node);
};

extern ServiceHubImpl *DAT_00C1D9E4;

extern bool DAT_00C1D9FE;

void FUN_0042E130();

extern Fesl::FeslTransactionTransport DAT_00BF1DDC;

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub);

Fesl::AriesConnection *FUN_00426D60(int size);

typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, void *context);

namespace Fesl
{
// FUNCTION: 0x0041CB30 Fesl::NullLogger::`scalar deleting destructor'

} // namespace Fesl

// FUNCTION: 0x0041CB50 Fesl::ServiceHub::`scalar deleting destructor'

// FUNCTION: 0x0041CB70 Fesl::AllocatorImpl::`scalar deleting destructor'

// FUNCTION: 0x0041CB90 Fesl::TitleInfo::`scalar deleting destructor'

// FUNCTION: 0x0041CBB0 Fesl::FrameworkParameters::`scalar deleting destructor'

// FUNCTION: 0x0041CBD0 Fesl::AchievementManagerParameters::`scalar deleting destructor'

// FUNCTION: 0x0041CBF0 Fesl::AssociationManagerParameters::`scalar deleting destructor'

namespace Fesl
{
// FUNCTION: 0x0041CC10 Fesl::ClubManagerParameters::`scalar deleting destructor'

}

// FUNCTION: 0x0041CC30 Fesl::ManagerBase::`scalar deleting destructor'

#pragma inline_depth()

// FUNCTION: 0x0041CC50 Fesl::TitleParameters::`scalar deleting destructor'

namespace Fesl
{
// FUNCTION: 0x0041CC70 Fesl::ConnectionLifecycleListener::`scalar deleting destructor'

// FUNCTION: 0x0041CC90
UserInfoRecord::UserInfoRecord()
{
    userId = 0;
    name[0] = 0;
    nameSpace[0] = 0;
    xuid = 0;
    masterUserId = 0;
}

} // namespace Fesl

// FUNCTION: 0x0041CCB0
Fesl::AchievementSource::AchievementSource()
{
    if (!DAT_00BF1084)
        type[0] = 0;
    else
        strncpy(type, DAT_00BF1084, sizeof(type));
    id = 0;
}

namespace Fesl
{
// FUNCTION: 0x0041CCF0
AchievementRecordReader::AchievementRecordReader(TxnPacket *owner) : owner(owner), index(0)
{
}

} // namespace Fesl

// The lookup options' two tag-selector slots: write and read the address (32 bits) and the port (16 bits) through
// the archive, then report its stream's error.
// FUNCTION: 0x0041CD10
int Fesl::EndpointAddress::vf04(void *output)
{
    TagArchive *archive = static_cast<TagArchive *>(output);
    archive->WriteUInt32(address);
    archive->WriteUInt16(port);
    return archive->stream->error;
}

// FUNCTION: 0x0041CD40
int Fesl::EndpointAddress::vf08(void *input)
{
    TagArchive *archive = static_cast<TagArchive *>(input);
    archive->ReadUInt32(reinterpret_cast<unsigned *>(&address));
    archive->ReadUInt16(reinterpret_cast<unsigned short *>(&port));
    return archive->stream->error;
}

// FUNCTION: 0x0041CD70
void Fesl::DebugImpl::SetFlushCallback(void (*callback)())
{
    flushCallback = callback;
}

// FUNCTION: 0x0041CD80
void *Fesl::AllocatorImpl::vf07_Allocate(unsigned size, int flags)
{
    if (!pAllocFn)
        return 0;
    return pAllocFn(size, "", flags);
}

// FUNCTION: 0x0041CDB0
void Fesl::AllocatorImpl::vf08_Free(void *p, int flags)
{
    if (pFreeFn && p)
        pFreeFn(p, flags);
}

// FUNCTION: 0x0041CDD0
void *__cdecl FUN_0041CDD0(unsigned size, const char *, int)
{
    void *result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CDE0
void FUN_0041CDE0(void *p, int)
{
    free(p);
}

// FUNCTION: 0x0041CDF0
void *FESL::Alloc(unsigned size, ...)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    void *result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CE30
void FESL::Free(void *p, unsigned int, ...)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

// The container allocator's named constructor stores nothing (the exe folds it with 0x0041CE70).
Fesl::ContainerAllocator::ContainerAllocator(const char *name)
{
}

static __forceinline void *FeslAllocImpl(unsigned size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// EASTL's allocator under EASTL_USER_DEFINED_ALLOCATOR: the named constructor,
// the copy and the assignment are 0x0041CE70 (folded, nothing stored),
// allocate is 0x0041CE80 and deallocate 0x0041CEC0, all called out of line.
// FUNCTION: 0x0041CE70
eastl::allocator::allocator(const char *)
{
}

// FUNCTION: 0x0041CE80
void *__stdcall FUN_0041CE80(unsigned size, int unused)
{
    return FeslAllocImpl(size);
}

void *Fesl::ContainerAllocator::Allocate(unsigned bytes, int flags)
{
    return FeslAllocImpl(bytes);
}

// FUNCTION: 0x0041CEC0
void __stdcall FUN_0041CEC0(void *p, int size)
{
    Fesl::ContainerAllocator::deallocate(p, size);
}

// FUNCTION: 0x0041CF00 Fesl::FeslDate::`scalar deleting destructor'

namespace Fesl
{
// From src/ThirdParty_Fesl/0x0041CF20_FUN_0041CF20.cpp
// Writes the entry count, then each key and value.
// FUNCTION: 0x0041CF20
int Fesl::TagFieldReader::vf04(void *output)
{
    TagArchive *archive = static_cast<TagArchive *>(output);
    archive->WriteUInt16(GetCount());
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = static_cast<char *>(allocator->vf07_Allocate(FUN_0041D1C0(), 2));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = static_cast<char *>(allocator->vf07_Allocate(vf1C(), 2));
    unsigned char *it = GetPrefix();
    while (ReadNextField(&it, key, FUN_0041D1C0()))
    {
        archive->WriteString(key);
        GetStringField(key, value, vf1C());
        archive->WriteString(value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return archive->stream->error;
}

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

// Emit the shared inline destructor for independent byte verification.
// FUNCTION: 0x0041D1B0 Fesl::Serializable::~Serializable
#pragma inline_depth(0)
void DestroyFeslUnknown_0041D1B0(Fesl::Serializable *object)
{
    object->Fesl::Serializable::~Serializable();
}
#pragma inline_depth()

// FUNCTION: 0x0041D1C0
unsigned TagFieldReader::FUN_0041D1C0() const
{
    return 128;
}

// FUNCTION: 0x0041D1D0
int TagFieldReader::FUN_0041D1D0(const char *, const char *)
{
    return -901;
}

// FUNCTION: 0x0041D1E0
int TagFieldReader::FUN_0041D1E0(int, int, int)
{
    return -901;
}

// FUNCTION: 0x0041D1F0
int TagFieldReader::FUN_0041D1F0(int)
{
    return -901;
}

// FUNCTION: 0x0041D200
void TagFieldReader::Init(TxnPacket *fields, const char *start, const char *finish)
{
    unsigned char *current;
    char buffer[128];
    owner = fields;
    char *dest = prefix;
    if (start == 0)
        *dest = 0;
    else
        strncpy(dest, start, 32);
    dest = suffix;
    if (finish == 0)
        *dest = 0;
    else
        strncpy(dest, finish, 32);
    count = 0;
    current = GetPrefix();
    while (ReadNextField(&current, buffer, 128))
        ++count;
}

// FUNCTION: 0x0041D2B0
unsigned char *TagFieldReader::GetPrefix() const
{
    return reinterpret_cast<unsigned char *>(owner->GetData());
}

// FUNCTION: 0x0041D2C0
bool TagFieldReader::ReadNextField(unsigned char **input, char *volatile output, unsigned size)
{
    char buffer[256];
    bool result = false;
    unsigned len = strlen(prefix);
    *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);

    while (*input)
    {
        char *end = 0;
        if (!len || strstr(buffer, prefix) == buffer)
        {
            if (*suffix)
            {
                end = strstr(buffer + strlen(prefix), suffix);
                if (!end)
                    goto next;
            }
            char *start = buffer + len;
            unsigned count;
            if (!*suffix)
                count = strlen(start);
            else
                count = end - start;
            if (count > 0)
            {
                result = true;
                memset(output, 0, size);
                if (!start)
                    *output = 0;
                else
                {
                    if (size < count)
                        count = size;
                    strncpy(output, start, count);
                }
                break;
            }
        }
    next:
        *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);
    }
    return result;
}

// Folded virtual methods on Fesl::TagFieldReader.
bool TagFieldReader::vf0C() const
{
    return true;
}

unsigned TagFieldReader::GetCount() const
{
    return count;
}

unsigned TagFieldReader::vf14() const
{
    return count;
}

unsigned TagFieldReader::vf1C() const
{
    return 0x80;
}

int TagFieldReader::vf2C(const char *, char)
{
    return -901;
}

int TagFieldReader::vf34(const char *, int)
{
    return -901;
}

int TagFieldReader::vf44(int, int, int)
{
    return -901;
}

void TagFieldReader::vf54(int, int, int, int)
{
}

void TagFieldReader::vf58(TxnPacket *, const char *, const char *)
{
}

// FUNCTION: 0x0041D440 Fesl::IdleListener::`scalar deleting destructor'

} // namespace Fesl

// FUNCTION: 0x0041D460
inline bool Fesl::PendingTransaction::HasCallback() const
{
    return callback.dispatch != 0 || callback.storage.words[0] != 0 ? 1 : 0;
}

// FUNCTION: 0x0041D480
inline bool Fesl::PendingTransaction::HasStatusCallback() const
{
    return statusCallback.dispatch != 0 || statusCallback.storage.words[0] != 0;
}

// FUNCTION: 0x0041D4A0
bool __fastcall FUN_0041D4A0(int year)
{
    if (((year % 4) == 0 && (year % 100) != 0) || ((year % 400) == 0))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x0041D4F0
inline Fesl::FeslDate::FeslDate() : month(1), day(1), year(0x7b2)
{
}

// FUNCTION: 0x0041D510
int Fesl::FeslDate::FUN_0041D510(signed char value)
{
    int limit;
    switch (month)
    {
    case 2:
        limit = FUN_0041D4A0(year) ? 29 : 28;
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        limit = 30;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        limit = 31;
        break;
    default:
        return -2;
    }
    if (value > 0 && value <= static_cast<signed char>(limit))
    {
        day = value;
        return 0;
    }
    return -3;
}

// FUNCTION: 0x0041D590
int Fesl::FeslDate::FUN_0041D590(const char *text, int *month)
{
    if (!_stricmp(text, "JAN"))
    {
        *month = 1;
        return 0;
    }
    if (!_stricmp(text, "FEB"))
    {
        *month = 2;
        return 0;
    }
    if (!_stricmp(text, "MAR"))
    {
        *month = 3;
        return 0;
    }
    if (!_stricmp(text, "APR"))
    {
        *month = 4;
        return 0;
    }
    if (!_stricmp(text, "MAY"))
    {
        *month = 5;
        return 0;
    }
    if (!_stricmp(text, "JUN"))
    {
        *month = 6;
        return 0;
    }
    if (!_stricmp(text, "JUL"))
    {
        *month = 7;
        return 0;
    }
    if (!_stricmp(text, "AUG"))
    {
        *month = 8;
        return 0;
    }
    if (!_stricmp(text, "SEP"))
    {
        *month = 9;
        return 0;
    }
    if (!_stricmp(text, "OCT"))
    {
        *month = 10;
        return 0;
    }
    if (!_stricmp(text, "NOV"))
    {
        *month = 11;
        return 0;
    }
    if (!_stricmp(text, "DEC"))
    {
        *month = 12;
        return 0;
    }
    return -2;
}

// FUNCTION: 0x0041D730
const char *Fesl::FeslDate::FUN_0041D730(const int *month)
{
    switch (*month)
    {
    case 1:
        return "JAN";
    case 2:
        return "FEB";
    case 3:
        return "MAR";
    case 4:
        return "APR";
    case 5:
        return "MAY";
    case 6:
        return "JUN";
    case 7:
        return "JUL";
    case 8:
        return "AUG";
    case 9:
        return "SEP";
    case 10:
        return "OCT";
    case 11:
        return "NOV";
    case 12:
        return "DEC";
    default:
        return 0;
    }
}

// FUNCTION: 0x0041D7E0
int Fesl::FeslDate::SetDate(int newMonth, signed char newDay, short newYear)
{
    int result = SetMonth(newMonth);
    if (result != 0)
        return result;
    result = SetYear(newYear);
    if (result != 0)
        return result;
    return FUN_0041D510(newDay);
}

// FUNCTION: 0x0041D820
int Fesl::FeslDate::Parse(const char *text)
{
    char abbreviation[4] = "";
    int parsedDay;
    int parsedYear;
    int parsedMonth;
    sscanf(text, "%3s-%02d-%4d", abbreviation, &parsedDay, &parsedYear);
    int result = FUN_0041D590(abbreviation, &parsedMonth);
    if (result)
        return result;
    result = SetParsedMonth(parsedMonth);
    if (result)
        return result;
    result = SetYear(static_cast<short>(parsedYear));
    if (result)
        return result;
    return FUN_0041D510(static_cast<signed char>(parsedDay));
}

__forceinline void Fesl::FeslDate::SetLocalDate(int newMonth, signed char newDay, short newYear)
{
    if (newMonth - 1U <= 11)
    {
        month = static_cast<signed char>(newMonth);
        if (newYear >= 1900)
        {
            year = newYear;
            FUN_0041D510(newDay);
        }
    }
}

// FUNCTION: 0x0041D8C0
void Fesl::FeslDate::SetToNow()
{
    __time64_t time;
    _time64(&time);
    tm *current = _localtime64(&time);
    SetLocalDate(current->tm_mon + 1, static_cast<signed char>(current->tm_mday),
                 static_cast<short>(current->tm_year + 1900));
}

// FUNCTION: 0x0041D920
int Fesl::FeslDate::ToString(char *buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%d-%d", FUN_0041D730(&m), (int)day, (int)year);
}

namespace Fesl
{
// FUNCTION: 0x0041D960
bool FUN_0041D960(const FeslDate *left, const FeslDate *right)
{
    if (left->year > right->year)
        return true;
    if (left->year == right->year)
    {
        if (left->month > right->month)
            return true;
        if (left->month == right->month && left->day > right->day)
            return true;
    }
    return false;
}

} // namespace Fesl

// FUNCTION: 0x0041D9A0
Fesl::FeslDate &Fesl::FeslDate::operator=(const FeslDate &other)
{
    day = other.day;
    month = other.month;
    year = other.year;
    return *this;
}

// FUNCTION: 0x0041D9C0
inline Fesl::FeslDateTime::FeslDateTime() : hour(0), minute(0), second(0)
{
}

// FUNCTION: 0x0041D9F0
int Fesl::FeslDateTime::SetDateTime(int newMonth, signed char newDay, short newYear, unsigned char newHour,
                                    unsigned char newMinute, unsigned char newSecond)
{
    int result = SetMonth(newMonth);
    if (!result)
        result = SetYear(newYear);
    if (!result)
        result = FUN_0041D510(newDay);
    if (!result)
        result = SetHour(newHour);
    if (!result)
        result = SetMinute(newMinute);
    if (!result)
        result = SetSecond(newSecond);
    return result;
}

// FUNCTION: 0x0041DA80
int Fesl::FeslDateTime::Parse(const char *text)
{
    int parsedDay = 0;
    int parsedYear = 0;
    int parsedHour = 0;
    int parsedMinute = 0;
    int parsedSecond = 0;
    char abbreviation[4] = "";
    int parsedMonth;
    sscanf(text, "%3s-%02d-%4d %02d:%02d:%02d", abbreviation, &parsedDay, &parsedYear, &parsedHour, &parsedMinute,
           &parsedSecond);
    int result = FUN_0041D590(abbreviation, &parsedMonth);
    if (result == 0)
        result = SetDateTime(parsedMonth, static_cast<signed char>(parsedDay), static_cast<short>(parsedYear),
                             static_cast<unsigned char>(parsedHour), static_cast<unsigned char>(parsedMinute),
                             static_cast<unsigned char>(parsedSecond));
    return result;
}

// FUNCTION: 0x0041DB20
int Fesl::FeslDateTime::SetFromTime64(__int64 time)
{
    __time64_t value = time;
    tm *parts = _gmtime64(&value);
    if (parts == 0)
        return -1;
    SetDateTime(parts->tm_mon + 1, static_cast<signed char>(parts->tm_mday), static_cast<short>(parts->tm_year + 1900),
                static_cast<unsigned char>(parts->tm_hour), static_cast<unsigned char>(parts->tm_min),
                static_cast<unsigned char>(parts->tm_sec));
    return 0;
}

// FUNCTION: 0x0041DB90
__int64 Fesl::FeslDateTime::ToTime64()
{
    tm value;
    value.tm_year = year - 1900;
    value.tm_mon = month - 1;
    value.tm_mday = day;
    value.tm_hour = hour;
    value.tm_min = minute;
    value.tm_sec = second;
    value.tm_isdst = 0;
    return _mkgmtime64(&value);
}

// FUNCTION: 0x0041DBE0
int Fesl::FeslDateTime::ToString(char *buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%02d-%4d %02d:%02d:%02d UTC", FUN_0041D730(&m), (int)day, (int)year, (int)hour,
                     (int)minute, (int)second);
}

// FUNCTION: 0x0041DC30
Fesl::FeslDateTime &Fesl::FeslDateTime::operator=(const FeslDateTime &rhs)
{
    month = rhs.month;
    day = rhs.day;
    year = rhs.year;
    hour = rhs.hour;
    minute = rhs.minute;
    second = rhs.second;
    return *this;
}

// FUNCTION: 0x0041DC70
bool Fesl::FeslDateTime::operator<(const FeslDateTime &rhs) const
{
    if (year < rhs.year)
        return true;
    if (year == rhs.year)
    {
        if (month < rhs.month)
            return true;
        if (month == rhs.month)
        {
            if (day < rhs.day)
                return true;
            if (day == rhs.day)
            {
                if (hour < rhs.hour)
                    return true;
                if (hour == rhs.hour)
                {
                    if (minute < rhs.minute)
                        return true;
                    if (minute == rhs.minute)
                        return second < rhs.second;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0041DCE0
bool Fesl::FeslDateTime::operator==(const FeslDateTime &rhs) const
{
    if (year == rhs.year && month == rhs.month && day == rhs.day && hour == rhs.hour && minute == rhs.minute &&
        second == rhs.second)
        return true;
    return false;
}

namespace Fesl
{
// FUNCTION: 0x0041DD20
int DateRangeFilter::CompareDate(const FeslDate *date) const
{
    if (!date)
        return 2;
    if ((flags & 1) && (date->year < lower.year ||
                        (date->year == lower.year &&
                         (date->month < lower.month || (date->month == lower.month && date->day < lower.day)))))
        return -1;
    if ((flags & 2) && FUN_0041D960(date, &upper))
        return 1;
    return 0;
}

} // namespace Fesl

// FUNCTION: 0x0041DD90
void Fesl::DebugImpl::SetOutputCallback(int context, void(__cdecl *callback)(int, const char *))
{
    outputCallback = callback;
    unk0C = context;
}

// FUNCTION: 0x0041DDB0
void Fesl::DebugImpl::Write(const char *text)
{
    Printf(strlen(text), "%s", text);
}

// FUNCTION: 0x0041DDF0
void Fesl::DebugImpl::FUN_0041DDF0(unsigned size)
{
    vf28();
    bufferSize = (size & ~7) + 128;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    buffer = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(bufferSize, 0));
    memset(buffer, 0, bufferSize);
}

// FUNCTION: 0x0041DE50
bool Fesl::DebugImpl::vf28()
{
    if (buffer)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buffer, 0);
        buffer = 0;
        bufferSize = 0;
        return true;
    }
    return false;
}

// FUNCTION: 0x0041DEA0
void __cdecl Fesl::DebugImpl::Printf(unsigned size, const char *format, ...)
{
    if (outputCallback)
    {
        DirtySDK::NetCritEnter(reinterpret_cast<DirtySDK::NetCrit *>(crit));
        if (size > bufferSize || !buffer)
            FUN_0041DDF0(size);
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        outputCallback(unk0C, buffer);
        DirtySDK::NetCritLeave(reinterpret_cast<DirtySDK::NetCrit *>(crit));
    }
}

// FUNCTION: 0x0041DF00
int Fesl::DebugImpl::vf20(int error, const char *source, const char *file, long line)
{
    char storage[384];
    if (error && outputCallback)
    {
        sprintf(storage, "error %d from '%.128s' at %.128s:%ld\n", error, source, file, line);
        Write(storage);
    }
    return 0;
}

// FUNCTION: 0x0041DF60
Fesl::Debug *Fesl::Debug::GetInstance()
{
    return DAT_00C1D9E8;
}

// FUNCTION: 0x0041DF70
void __cdecl FUN_0041DF70(int, const char *message)
{
    if (DAT_00BF1DE8 == 1 && *message != '\n')
    {
        __time64_t now;
        _time64(&now);
        char *t = asctime(_localtime64(&now)) + 11;
        t[strlen(t) - 5] = 0;
        printf("%s: %s", t, message);
    }
    else
    {
        printf("%s", message);
    }
    int n = strlen(message) - 1;
    if (n > 0 && message[n] == '\n')
        DAT_00BF1DE8 = 1;
    else
        DAT_00BF1DE8 = 0;
}

// FUNCTION: 0x0041E010
void Fesl::DomainPartition::Format(char *out)
{
    char *p = components[0];
    struct
    {
        int data[9];
    } storage;
    char *buf = (char *)&storage;
    *out = 0;
    if (*p)
    {
        sprintf(buf, "/%s", p);
        strcat(out, buf);
        if (p[0x21])
        {
            sprintf(buf, "/%s", p + 0x21);
            strcat(out, buf);
            if (p[0x42])
            {
                sprintf(buf, "/%s", p + 0x42);
                strcat(out, buf);
            }
        }
    }
}

// FUNCTION: 0x0041E120
FeslText::FeslText()
{
    buf[0] = 0;
}

// FUNCTION: 0x0041E130
FeslText *FeslText::Set(const char *src)
{
    if (buf != src)
    {
        if (src == 0)
        {
            buf[0] = 0;
        }
        else
        {
            strncpy(buf, src, 0x40);
        }
    }
    return this;
}

// FUNCTION: 0x0041E160
int FUN_0041E160(unsigned value)
{
    switch (value)
    {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    default:
        return 0;
    }
}

// The named constructor (folded into 0x0041CE70) is defined in FeslUnknown_00421500.cpp, whose pool constructors
// inline it; the copy constructor is emitted by Fesl_block_0042C000_6.cpp, which inlines it.

Fesl::ContainerAllocator &Fesl::ContainerAllocator::operator=(const ContainerAllocator &)
{
    return *this;
}

void Fesl::ContainerAllocator::Free(void *memory, unsigned bytes)
{
    deallocate(memory, bytes);
}

eastl::allocator::allocator(const allocator &)
{
}

eastl::allocator &eastl::allocator::operator=(const allocator &)
{
    return *this;
}

// Folded with the other one-argument no-ops at 0x00455850.
void eastl::allocator::set_name(const char *)
{
}

void *eastl::allocator::allocate(size_t size, int flags)
{
    return FeslAllocImpl(size);
}

void eastl::allocator::deallocate(void *p, size_t size)
{
    Fesl::ContainerAllocator::deallocate(p, size);
}

// FESL's allocation callback only takes a size. Honor an alignment request
// when the callback's result meets it and release the block otherwise.
void *eastl::allocator::allocate(size_t size, size_t alignment, size_t offset, int flags)
{
    void *memory = FUN_0041CE80(size, flags);
    if (memory && alignment > 1 && (reinterpret_cast<size_t>(memory) + offset) % alignment != 0)
    {
        FUN_0041CEC0(memory, 0);
        return 0;
    }
    return memory;
}

// FUNCTION: 0x0041E210
void *FUN_0041E210(size_t size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x0041E250
ServiceHubImpl *FUN_0041E250()
{
    return DAT_00C1D9E4;
}

// FUNCTION: 0x0041E260
Fesl::ConnectionManagerImpl *FUN_0041E260()
{
    return DAT_00C1DA20;
}

namespace Fesl
{
// FUNCTION: 0x0041E270 Fesl::UserInfo::`scalar deleting destructor'
UserInfo::~UserInfo()
{
}
inline UserInfo::UserInfo()
{
}

} // namespace Fesl

// FUNCTION: 0x0041E290 Fesl::TransactionTransport::`scalar deleting destructor'
Fesl::TransactionTransport::~TransactionTransport()
{
}

// FUNCTION: 0x0041E2B0
unsigned int ServiceHubImpl::vf54()
{
    if (hostResolver != 0)
        return reinterpret_cast<unsigned int>(hostResolver->GetDomainPartition());
    return 0;
}

// FUNCTION: 0x0041E2D0
void ServiceHubImpl::AddIdleListener(Fesl::IdleListener *listener)
{
    AddListener(listener);
}

// From src/ThirdParty_Fesl/0x0041E300_FUN_0041E300.cpp
// Clears the slot holding listener, if any.
// FUNCTION: 0x0041E300
void ServiceHubImpl::RemoveListener(Fesl::IdleListener *listener)
{
    for (int i = 0; i < 16; ++i)
    {
        if (listeners[i] == listener)
        {
            listeners[i] = 0;
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x0041E330_FUN_0041E330.cpp
// Removes the transactor's idle listener and releases the transactor, the transport and the lookup manager.
// FUNCTION: 0x0041E330
void ServiceHubImpl::ShutdownTransport()
{
    if (feslConnection)
    {
        RemoveListener(feslTransactor);
        delete feslTransactor;
        feslTransactor = 0;
        delete feslConnection;
        feslConnection = 0;
        delete hostResolver;
        hostResolver = 0;
    }
}

// Starts an operation or reports an error when its argument is null.
// From src/ThirdParty_Fesl/0x0041E3B0_FUN_0041E3B0.cpp
// FUNCTION: 0x0041E3B0
void ServiceHubImpl::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        theaterTransactor->stateNotifier->NotifyStateChange(2, 0);
        theaterFields.port = static_cast<short>(value);
        theaterFields.address = reinterpret_cast<int>(arg);
        theaterConnection->Connect(&theaterFields, false);
    }
    else
    {
        int error = -0xcb;
        theaterTransactor->stateNotifier->NotifyStateChange(0, &error);
    }
}

// FUNCTION: 0x0041E430
void ServiceHubImpl::DisconnectFesl()
{
    int result = -205;
    if (TransactorImpl *t = feslTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        feslConnection->Close();
    }
    if (TransactorImpl *t = theaterTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        theaterConnection->Close();
    }
}

// FUNCTION: 0x0041E4A0 Fesl::ManagerBase::~ManagerBase

namespace Fesl
{
// Unregisters both interfaces and destroys the telemetry API instance.
// FUNCTION: 0x0041E4B0
TelemetryManagerImpl::~TelemetryManagerImpl()
{
    IdleListener *listener = this;
    ServiceHubImpl *hub = DAT_00C1D9E4;
    int i = 0;
    do
    {
        if (hub->listeners[i] == listener)
        {
            hub->listeners[i] = 0;
            break;
        }
        ++i;
    } while (i < 16);
    DAT_00C1DA20->RemoveStateListener(this);
    DirtySDK::TelemApiDestroy(telemetry);
}

// Updates the telemetry client from the idle-listener subobject.
// FUNCTION: 0x0041E520
void TelemetryManagerImpl::Idle(int)
{
    DirtySDK::TelemApiUpdate(telemetry);
}

// FUNCTION: 0x0041E530
void TelemetryManagerImpl::SetEnabled(char enabled)
{
    if (state == 2)
        DirtySDK::TelemApiControl(telemetry, 0x68616c74, enabled == 0, 0);
}

// FUNCTION: 0x0041E560
int TelemetryManagerImpl::SubmitEvent(int type, int value, const char *text)
{
    if (DirtySDK::TelemApiStatus(telemetry, 0x68616c74, 0, 0) == 0)
    {
        DirtySDK::TelemApiEvent(telemetry, type, value, text);
        return 0;
    }
    return -0x44d;
}

// Formats an integer for the telemetry event.
// FUNCTION: 0x0041E5B0
__declspec(noinline) int TelemetryManagerImpl::SubmitIntEvent(int type, int key, int value)
{
    char text[16] = {0};
    sprintf(text, "%d", value);
    return SubmitEvent(type, key, text);
}

// Formats a floating-point value for the telemetry event.
// FUNCTION: 0x0041E610
__declspec(noinline) void TelemetryManagerImpl::FUN_0041E610(int type, int key, float value)
{
    char text[16] = {0};
    sprintf(text, "%f", value);
    SubmitEvent(type, key, text);
}

// Enables event transmission and updates the telemetry interface state.
// FUNCTION: 0x0041E670
void TelemetryManagerImpl::vf04()
{
    DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
    connectionState = 2;
}

// FUNCTION: 0x0041E6A0
void TelemetryManagerImpl::FUN_0041E6A0()
{
    int mode = DAT_00C1DA20->GetSessionSettings()->mode;
    if (mode == 0 || mode == 1)
        SubmitEvent(0x434f4e4e, 0x45564e53, 0);
    SessionSettings *settings = DAT_00C1DA20->GetSessionSettings();
    SubmitEvent(0x48445752, 0x4c4f434c, settings->locale);
}

} // namespace Fesl

// FUNCTION: 0x0041E700
const char *FUN_0041E700()
{
    OSVERSIONINFOEXA info;
    const char *result = "unknown";
    memset(&info, 0, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);
    if (GetVersionExA((OSVERSIONINFOA *)&info))
    {
        if (info.dwMajorVersion == 5)
        {
            if (info.dwMinorVersion != 0)
            {
                if (info.wSuiteMask & 0x200)
                {
                    result = "xp_home";
                    goto done;
                }
                if (info.wProductType == 1)
                {
                    result = "xp_pro";
                    goto done;
                }
                if (GetSystemMetrics(0x57))
                {
                    result = "xp_media";
                    goto done;
                }
            }
        }
        else if (info.dwMajorVersion == 6)
            result = "vista";
    }
done:
    return result;
}

// FUNCTION: 0x0041E7B0
int FUN_0041E7B0(int type, int key, const char *text)
{
    Fesl::TelemetryManagerImpl *telemetry = static_cast<Fesl::TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
    if (telemetry)
        return telemetry->SubmitEvent(type, key, text);
    return -1;
}

// FUNCTION: 0x0041E7E0
int FUN_0041E7E0(int type, int key, int value)
{
    Fesl::TelemetryManagerImpl *telemetry = static_cast<Fesl::TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
    if (telemetry)
        return telemetry->SubmitIntEvent(type, key, value);
    return -1;
}

namespace Fesl
{
// FUNCTION: 0x0041E810
void CriticalSection::Enter()
{
    DirtySDK::NetCritEnter(crit);
}

// FUNCTION: 0x0041E820
bool CriticalSection::TryEnter()
{
    return DirtySDK::NetCritTry(crit) > 0;
}

// FUNCTION: 0x0041E840
void CriticalSection::Leave()
{
    DirtySDK::NetCritLeave(crit);
}

} // namespace Fesl

// FUNCTION: 0x0041E850
Fesl::CriticalSection *FUN_0041E850()
{
    return &DAT_00BF1DD4;
}

namespace Fesl
{
// FUNCTION: 0x0041E860
void GlobalCriticalSection::Sleep(unsigned long ms)
{
    ::Sleep(ms);
}

// FUNCTION: 0x0041E870
unsigned long GlobalCriticalSection::GetTickCount()
{
    return ::GetTickCount();
}

// FUNCTION: 0x0041E880
void ServerInfoImpl::SetFeslHostOverride(const char *text, int value)
{
    feslPort = value;
    char *dst = feslHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E8B0
void ServerInfoImpl::SetMessengerHostOverride(const char *text, int value)
{
    messengerPortOverride = value;
    char *dst = messengerHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E8E0
void ServerInfoImpl::SetTheaterHostOverride(const char *text, int value)
{
    theaterPortOverride = value;
    char *dst = theaterHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E910
void ServerInfoImpl::SetEnvironment(int value)
{
    environment = value;
    if (value < 0)
    {
        environment = 1;
        goto resetId;
    }
    if (value <= 2)
    {
        serviceId360 = 0x45410004;
        if (value != 1)
            DAT_00C1D9E8->Write(
                "\n\n********  NOTE:  FESL environment override specified to a non-production environment.\n   For "
                "retail builds please remove any references to SetFeslEnvironmentOverride in your code. ********* "
                "\n\n");
        return;
    }
    environment = 1;
resetId:
    serviceId360 = 0;
}

// FUNCTION: 0x0041E960
void ServerInfoImpl::SetSSLDisabled(bool value)
{
    sslDisabled = value;
}

// FUNCTION: 0x0041E970
bool ServerInfoImpl::IsSSLDisabled() const
{
    return sslDisabled;
}

// FUNCTION: 0x0041E980
void ServerInfoImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ServerInfo:\n");
    log->Printf(0, "\tclientString: \"%s\"\n", clientString);
    log->Printf(0, "\tfeslPort: %d\n", feslPort);
    const char *env;
    switch (environment)
    {
    case 0:
        env = "stest";
        break;
    case 1:
        env = "";
        break;
    case 2:
        env = "scert";
        break;
    default:
        env = "";
    }
    log->Printf(0, "\tenvironment: \"%s\"\n", env);
    log->Printf(0, "\t360FeslServiceId: %d (0x%x)\n", serviceId360, serviceId360);
    log->Printf(0, "\tFeslHostOverride: \"%s\"\n", feslHostOverride);
    log->Printf(0, "\tMessengerHostOverride: \"%s\"\n", messengerHostOverride);
    if (messengerPortOverride)
        log->Printf(0, "\tMessengerPortOverride: %d\n", messengerPortOverride);
    else
        log->Write("\tMessengerPortOverride: NONE\n");
    log->Printf(0, "\tTheaterHostOverride: \"%s\"\n", theaterHostOverride);
    if (theaterPortOverride)
        log->Printf(0, "\tTheaterPortOverride: %d\n", theaterPortOverride);
    else
        log->Write("\tTheaterPortOverride: NONE\n");
    log->Printf(0, "\tSSL: %s\n", sslDisabled ? "Disabled" : "Enabled");
}

} // namespace Fesl

// FUNCTION: 0x0041EAE0
void Fesl::FrameworkParametersImpl::SetPS3SysutilCallback(bool enabled, int slot)
{
    ps3AutoRegisterSysutilCallback = enabled;
    ps3SysutilCallbackSlot = slot;
}

// FUNCTION: 0x0041EB00
void Fesl::FrameworkParametersImpl::SetLookupOptions(const EndpointAddress &other)
{
    lookup.address = other.address;
    lookup.port = other.port;
}

// FUNCTION: 0x0041EB20
void Fesl::FrameworkParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  FrameworkParameters:\n");
    log->Printf(0, "\tOptions: %d  (0x%x):\n", options, options);
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_INIT: %s\n", options & 1 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_IDLE: %s\n", options & 2 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_XB360_NETWORK_BYPASS_SECURITY: %s\n", options & 4 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_XB360_NETWORK_USE_SYSTEM_LINK: %s\n", options & 8 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_CAPTURE_DEBUG_OUTPUT: %s\n", options & 16 ? "YES" : "NO");
    log->Printf(0, "\t PS3AutoRegisterSystuilCB: %s\n", ps3AutoRegisterSysutilCallback ? "YES" : "NO");
    if (ps3AutoRegisterSysutilCallback)
        log->Printf(0, "\t   PS3SysutilCallbackSlot: %d\n", ps3SysutilCallbackSlot);
    else
        log->Printf(0, "\t   PS3SysutilCallbackSlot: %d (IGNORED)\n", ps3SysutilCallbackSlot);
    log->Printf(0, "\tPacketFragmentationSize: %d bytes\n", packetFragmentationSize);
    log->Printf(0, "\tMaxTelemetryEvents: %d events\n", maxTelemetryEvents);
    log->Printf(0, "\tMaxDefaultSimultaneousTxnCount: %d\n", maxDefaultSimultaneousTxnCount);
    log->Printf(0, "\tMaxActiveNpIdLookups: ", maxActiveNpIdLookups);
    log->Printf(0, "\tNpIdLookupThreadPrio: ", npIdLookupThreadPriority);
}

namespace Fesl
{
// FUNCTION: 0x0041ECB0
void AchievementManagerParametersImpl::SetOfflineAwardIds(OfflineAwardId *ids, unsigned count)
{
    offlineAwardIds = ids;
    offlineAwardIdCount = count;
}

// FUNCTION: 0x0041ECD0
void AchievementManagerParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  AchievementManagerParameters:\n");
    log->Printf(0, "\tOfflineAwardIds: (%d total)\n", offlineAwardIdCount);
    for (unsigned i = 0; i < offlineAwardIdCount; ++i)
    {
        const OfflineAwardId *e = &offlineAwardIds[i];
        log->Printf(0, "\t  Achievement #%d  - (Group: %s)(Id: %s)(Xbox360Id: %i [0x%x])\n", i, e->group, e->id,
                    e->xboxId, e->xboxId);
    }
}

// FUNCTION: 0x0041ED50
void ClubManagerParametersImpl::SetClubAttributes(const char **strings, unsigned count)
{
    unsigned i = 0;
    if (clubAttributes && count != clubAttributeCount)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubAttributes, 0);
        clubAttributes = 0;
    }
    if (strings && count > 0)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        clubAttributes = (char **)DAT_00C1D9E0->vf07_Allocate(count * 0x44, 0);
        if (count > 0)
        {

            for (i = 0; i < count; ++i)
            {
                clubAttributes[i] = (char *)clubAttributes + count * 4 + i * 0x40;
                const char *src = strings[i];
                char *dst = clubAttributes[i];
                if (!src)
                    *dst = 0;
                else
                    strncpy(dst, src, 0x40);
            }
        }
    }
    else
        clubAttributes = 0;
    clubAttributeCount = count;
}

int ClubManagerParametersImpl::GetMaxMyClubCount() const
{
    return maxMyClubCount;
}

void ClubManagerParametersImpl::SetMaxMyClubCount(int count)
{
    maxMyClubCount = count;
}

// FUNCTION: 0x0041EE30
void ClubManagerParametersImpl::SetClubMemberAttributes(const char **src, unsigned count)
{
    unsigned i = 0;
    if (clubMemberAttributes && count != clubMemberAttributeCount)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubMemberAttributes, 0);
        clubMemberAttributes = 0;
    }
    if (src && count > 0)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        clubMemberAttributes = (char **)DAT_00C1D9E0->vf07_Allocate(count * 68, 0);
        if (i < count)
        {
            unsigned offset = count * 4;
            while (i < count)
            {
                clubMemberAttributes[i] = (char *)clubMemberAttributes + offset;
                const char *s = src[i];
                char *d = clubMemberAttributes[i];
                if (!s)
                    *d = 0;
                else
                    strncpy(d, s, 64);
                ++i;
                offset += 64;
            }
        }
    }
    else
        clubMemberAttributes = 0;
    clubMemberAttributeCount = count;
}

// FUNCTION: 0x0041EF10
void ClubManagerParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ClubManagerParameters:\n");
    log->Printf(0, "\tmaxMyClubCount %d\n", maxMyClubCount);
    log->Printf(0, "\tclubAttributeCount: %d\n", clubAttributeCount);
    for (unsigned int i = 0; i < clubAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubAttribute Name: \"%s\"\n", i, clubAttributes[i]);
    log->Printf(0, "\tclubMemberAttributeCount: %d\n", clubMemberAttributeCount);
    for (unsigned int i = 0; i < clubMemberAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubMemberAttribute Name: \"%s\"\n", i, clubMemberAttributes[i]);
}

// FUNCTION: 0x0041EFD0
ClubManagerParametersImpl::~ClubManagerParametersImpl() throw()
{
    if (clubAttributes)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubAttributes, 0);
        clubAttributes = 0;
    }
    if (clubMemberAttributes)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubMemberAttributes, 0);
        clubMemberAttributes = 0;
    }
}

// FUNCTION: 0x0041F050
unsigned ClubManagerParametersImpl::GetClubMemberAttributeCount() const
{
    return clubMemberAttributeCount;
}

} // namespace Fesl

// FUNCTION: 0x0041F070
void Fesl::GameManagerParametersImpl::Reset()
{
    GameManagerParametersImpl *__restrict self = this;
    self->flags = 0;
    self->lanBroadcastPort = DAT_00BF1480;
    self->dedicatedServerType = 0;
    self->demanglerType = 1;
    self->gameNetworkTimeoutMs = 10000;
    self->maxGamePlayers = 32;
    self->gameReservationTimeoutSecs = 60;
    SetGameBaseAttributes(16, 32, 128);
    SetGameDetailedAttributes(8, 32, 128);
    SetPlayerAttributes(8, 32, 128);
    SetNetworkQueueLengths(32, 32);
    self->gameListenPort = 10000;
}

// FUNCTION: 0x0041F0F0
void Fesl::GameManagerParametersImpl::SetTunnelingDisabled(bool enabled)
{
    if (enabled)
    {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

// FUNCTION: 0x0041F110
void Fesl::GameManagerParametersImpl::SetUnsafeGamePacketDeliveryEnabled(bool enabled)
{
    if (enabled)
    {
        flags |= 1;
        return;
    }
    flags &= ~1u;
}

// FUNCTION: 0x0041F130
void Fesl::GameManagerParametersImpl::SetUnsecureChannelEnabled(bool enabled)
{
    if (enabled)
    {
        flags |= 4;
        return;
    }
    flags &= ~4u;
}

// FUNCTION: 0x0041F150
void Fesl::GameManagerParametersImpl::SetNetworkQueueLengths(int incoming, int outgoing)
{
    networkQueueIncomingLength = incoming;
    networkQueueOutgoingLength = outgoing;
}

// FUNCTION: 0x0041F170
void Fesl::GameManagerParametersImpl::GetNetworkQueueLengths(int *incoming, int *outgoing)
{
    *incoming = networkQueueIncomingLength;
    *outgoing = networkQueueOutgoingLength;
}

// FUNCTION: 0x0041F190
void Fesl::GameManagerParametersImpl::SetGameBaseAttributes(int count, int keyLength, int valueLength)
{
    gameBaseKeyLength = keyLength;
    gameBaseValueLength = valueLength;
    gameBaseAttributeCount = count;
}

// FUNCTION: 0x0041F1B0
void Fesl::GameManagerParametersImpl::GetGameBaseAttributes(int *count, int *keyLength, int *valueLength)
{
    *count = gameBaseAttributeCount;
    *keyLength = gameBaseKeyLength;
    *valueLength = gameBaseValueLength;
}

// FUNCTION: 0x0041F1D0
void Fesl::GameManagerParametersImpl::SetGameDetailedAttributes(int count, int keyLength, int valueLength)
{
    gameDetailedKeyLength = keyLength;
    gameDetailedValueLength = valueLength;
    gameDetailedAttributeCount = count;
}

// FUNCTION: 0x0041F1F0
void Fesl::GameManagerParametersImpl::GetGameDetailedAttributes(int *count, int *keyLength, int *valueLength)
{
    *count = gameDetailedAttributeCount;
    *keyLength = gameDetailedKeyLength;
    *valueLength = gameDetailedValueLength;
}

// FUNCTION: 0x0041F210
void Fesl::GameManagerParametersImpl::SetPlayerAttributes(int count, int keyLength, int valueLength)
{
    playerKeyLength = keyLength;
    playerValueLength = valueLength;
    playerAttributeCount = count;
}

// FUNCTION: 0x0041F230
void Fesl::GameManagerParametersImpl::GetPlayerAttributes(int *count, int *keyLength, int *valueLength)
{
    *count = playerAttributeCount;
    *keyLength = playerKeyLength;
    *valueLength = playerValueLength;
}

// FUNCTION: 0x0041F250
void Fesl::GameManagerParametersImpl::Dump()
{
    Fesl::Debug *log = DAT_00C1D9E8;
    log->Write("  GameManagerParameters:\n");
    log->Printf(0, "\tgameListenPort %d\n", gameListenPort);
    log->Printf(0, "\tLanBroadcastPort %d\n", lanBroadcastPort);
    log->Printf(0, "\tGameNetworkTimeoutMS %d\n", gameNetworkTimeoutMs);
    log->Printf(0, "\tGameReservationTimeoutSecs %d\n", gameReservationTimeoutSecs);
    log->Printf(0, "\tMaxGamePlayers %d\n", maxGamePlayers);
    log->Printf(0, "\tTunneling Disabled: %s\n", IsTunnelingDisabled() ? "YES" : "NO");
    log->Printf(0, "\tUnsafe GamePacket Delivery Enabled: %s\n", IsUnsafeGamePacketDeliveryEnabled() ? "YES" : "NO");
    log->Printf(0, "\tUnsecure Channel Enabled: %s\n", IsUnsecureChannelEnabled() ? "YES" : "NO");
    const char *description;
    switch (demanglerType)
    {
    case 0:
        description = "GAMEMANAGER_DEMANGLER_TYPE_NONE";
        break;
    case 1:
        description = "GAMEMANAGER_DEMANGLER_TYPE_SIMPLE";
        break;
    default:
        description = "SDK ERROR: unknown type";
        break;
    }
    log->Printf(0, "\tDemanglerType: %s\n", description);
    switch (dedicatedServerType)
    {
    case 0:
        description = "XBOX_360_DEDICATED_SERVER_TYPE_NONE";
        break;
    case 2:
        description = "XBOX_360_DEDICATED_SERVER_TYPE_SG";
        break;
    case 1:
        description = "XBOX_360_DEDICATED_SERVER_TYPE_UNSECURE";
        break;
    case 3:
        description = "XBOX_360_DEDICATED_SERVER_TYPE_XLSP";
        break;
    default:
        description = "SDK ERROR: unknown type";
        break;
    }
    log->Printf(0, "\t360DedicatedServerType: %s\n", description);
    log->Printf(0, "\tNetworkQueueIncomingLength %d\n", networkQueueIncomingLength);
    log->Printf(0, "\tNetworkQueueOutgoingLength %d\n", networkQueueOutgoingLength);
    log->Printf(0,
                "\tGameBaseAttribs: maxAttribCount: %d,  maxKeyLen: %d,  "
                "maxValueLen: %d\n",
                gameBaseAttributeCount, gameBaseKeyLength, gameBaseValueLength);
    log->Printf(0,
                "\tGameDetailedAttribs: maxAttribCount: %d,  maxKeyLen: %d,  "
                "maxValueLen: %d\n",
                gameDetailedAttributeCount, gameDetailedKeyLength, gameDetailedValueLength);
    log->Printf(0, "\tPlayerAttribs: maxAttribCount: %d,  maxKeyLen: %d,  maxValueLen: %d\n", playerAttributeCount,
                playerKeyLength, playerValueLength);
}

namespace Fesl
{
// FUNCTION: 0x0041F450
void ServiceRegistrar::Clear()
{
    RegisteredService *node = first;
    while (node)
    {
        RegisteredService *next = node->next;
        delete node;
        node = next;
    }
    node = otherFirst;
    while (node)
    {
        RegisteredService *next = node->next;
        delete node;
        node = next;
    }
    first = 0;
    last = 0;
    otherFirst = 0;
    otherLast = 0;
}

// FUNCTION: 0x0041F4A0
void ServiceRegistrar::FUN_0041F4A0(RegisteredService *node)
{
    if (!first)
    {
        last = node;
        first = node;
        return;
    }
    RegisteredService *existing = first;
    do
    {
        if (strcmp(existing->Name(), node->Name()) == 0)
        {
            delete node;
            return;
        }
        existing = existing->next;
    } while (existing);
    last->next = node;
    node->previous = last;
    last = node;
}

// FUNCTION: 0x0041F530
void ServiceRegistrar::FUN_0041F530(RegisteredService *node)
{
    if (!otherFirst)
    {
        otherLast = node;
        otherFirst = node;
        return;
    }
    RegisteredService *existing = otherFirst;
    do
    {
        if (strcmp(existing->Name(), node->Name()) == 0)
        {
            delete node;
            return;
        }
        existing = existing->next;
    } while (existing);
    otherLast->next = node;
    node->previous = otherLast;
    otherLast = node;
}

// FUNCTION: 0x0041F5C0
void ServiceRegistrar::InitializeInitTimeServices()
{
    for (RegisteredService *node = first; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F5E0
void ServiceRegistrar::ShutdownInitTimeServices()
{
    for (RegisteredService *node = last; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F600
void ServiceRegistrar::InitializeServices()
{
    for (RegisteredService *node = otherFirst; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F620
void ServiceRegistrar::ShutdownConnectTimeServices()
{
    for (RegisteredService *node = otherLast; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F640
void ServiceRegistrar::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ServiceRegistrar's Registered Services/Managers:\n");
    log->Write("\tServices Registered for Init-time:\n");
    RegisteredService *node = first;
    if (!node)
        log->Write("\t\tNONE\n");
    else
    {
        do
        {
            log->Printf(0, "\t\t%s\n", node->Name());
            node = node->next;
        } while (node);
    }
    log->Write("\tServices Registered for Connect-time:\n");
    node = otherFirst;
    if (!node)
        log->Write("\t\tNONE\n");
    else
    {
        do
        {
            log->Printf(0, "\t\t%s\n", node->Name());
            node = node->next;
        } while (node);
    }
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0041F700_FUN_0041F700.cpp
// Tears down the core services (chunk, account, user manager).
// FUNCTION: 0x0041F700
void Fesl::CoreServicesRegistration::Shutdown()
{
    DAT_00C1D9E4->ShutdownTransport();
    void *&manager = DAT_00C1D9E4->managers[5];
    delete static_cast<UserManagerImpl *>(manager);
    manager = 0;
    void *&account = DAT_00C1D9E4->services[0];
    delete static_cast<TxnService *>(account);
    account = 0;
    void *&chunk = DAT_00C1D9E4->services[4];
    delete static_cast<TxnService *>(chunk);
    chunk = 0;
    void *&system = DAT_00C1D9E4->services[6];
    delete static_cast<TxnService *>(system);
    system = 0;
}

namespace Fesl
{
// FUNCTION: 0x0041F7A0
const char *CoreServicesRegistration::Name()
{
    return "Core Services (Chunk, Account, UserManager)";
}

// FUNCTION: 0x0041F7B0
void GameSummaryServiceRegistration::Shutdown()
{
    void *&service = DAT_00C1D9E4->services[10];
    delete static_cast<TxnService *>(service);
    service = 0;
}

// FUNCTION: 0x0041F7E0
const char *GameSummaryServiceRegistration::Name()
{
    return "GameSummaryService";
}

// FUNCTION: 0x0041F7F0
void RankingServiceRegistration::Shutdown()
{
    void *&service = DAT_00C1D9E4->services[16];
    delete static_cast<TxnService *>(service);
    service = 0;
}

// FUNCTION: 0x0041F820
const char *RankingServiceRegistration::Name()
{
    return "RankingService";
}

// FUNCTION: 0x0041F830
void AchievementManagerRegistration::Shutdown()
{
    void *&manager = DAT_00C1D9E4->managers[0];
    delete static_cast<ManagerBase *>(manager);
    manager = 0;
    void *&service = DAT_00C1D9E4->services[1];
    delete static_cast<TxnService *>(service);
    service = 0;
}

// FUNCTION: 0x0041F880
const char *AchievementManagerRegistration::Name()
{
    return "AchievementManager";
}

// FUNCTION: 0x0041F890
void TelemetryManagerRegistration::Shutdown()
{
    void *&manager = DAT_00C1D9E4->managers[7];
    delete static_cast<ManagerBase *>(manager);
    manager = 0;
}

// FUNCTION: 0x0041F8C0
const char *TelemetryManagerRegistration::Name()
{
    return "TelemetryManager";
}

// FUNCTION: 0x0041F8D0
TxnPacket &TxnPacket::operator=(const TxnPacket &other)
{
    if (this != &other)
    {
        value = other.value;
        capacity = other.capacity;
        length = other.length;
        messageType = other.messageType;
        flags = other.GetFlags();
        status = other.status;
        transactionId = other.GetUnk24();
        if (other.first)
        {
            data = other.data;
            first = const_cast<Chunk *volatile &>(other.first);
            last = other.last;
            chunkCount = other.chunkCount;
        }
        else
        {
            data = other.data;
            last = 0;
            first = 0;
            chunkCount = 1;
        }
        chunkCount = other.chunkCount;
        ownsChunks = false;
        packetMode = other.GetUnk28();
        encrypted = other.encrypted;
    }
    return *this;
}

// FUNCTION: 0x0041F960
void TxnPacket::Reset()
{
    Chunk *p = first;
    if (p)
    {
        if (ownsChunks == 1)
        {
            do
            {
                Chunk *next = p->next;
                if (!DAT_00C1D9E0)
                    printf("no FESL allocator defined\n");
                DAT_00C1D9E0->vf08_Free(p, 3);
                p = next;
            } while (p);
        }
        chunkCount = 0;
        data = 0;
        last = 0;
        first = 0;
        ownsChunks = 0;
    }
}

// FUNCTION: 0x0041F9C0
unsigned TxnPacket::FUN_0041F9C0(unsigned offset, unsigned size)
{
    unsigned n;
    if (!offset)
    {
        n = GetFragmentationSize();
        if (size > n)
            return (size / n + 1) * n;
    }
    if (offset)
    {
        offset += GetFragmentationSize();
        _ReadWriteBarrier();
        return offset;
    }
    return n;
}

// FUNCTION: 0x0041FA20
void TxnPacket::FUN_0041FA20(size_t size)
{
    if (first)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        Chunk *node = (Chunk *)DAT_00C1D9E0->vf07_Allocate(size + 12, 3);
        node->next = 0;
        node->size = size;
        node->used = 0;
        last->next = node;
        last = node;
        data = node->Data();
        memset(node + 1, 0, size);
        capacity += size;
        ++chunkCount;
    }
}

// FUNCTION: 0x0041FA90
void TxnPacket::FUN_0041FA90(unsigned size)
{
    if (!size)
        size = GetFragmentationSize();
    capacity = size;
    length = 0;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    first = static_cast<Chunk *>(DAT_00C1D9E0->vf07_Allocate(capacity + sizeof(Chunk), 3));
    last = first;
    first->next = 0;
    first->size = capacity;
    first->used = 0;
    data = first->Data();
    chunkCount = 1;
    ownsChunks = true;
    if (data)
        *data = 0;
}

// FUNCTION: 0x00422470
Fesl::AllocatorImpl *Fesl::Allocator::GetInstance()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    return DAT_00C1D9E0;
}

// FUNCTION: 0x0041FB30
void TxnPacket::FUN_0041FB30()
{
    Chunk *node = first;
    if (node && node != last)
    {
        _ReadWriteBarrier();
        while (node)
        {
            _ReadWriteBarrier();
            Chunk *next = node->next;
            if (next == last)
            {
                if (ownsChunks)
                    Allocator::GetInstance()->vf08_Free(next, 3);
                last = node;
                node->next = 0;
                data = last->Data();
                --chunkCount;
                return;
            }
            node = next;
        }
    }
}

// FUNCTION: 0x0041FB90
char *TxnPacket::FUN_0041FB90(char *destination, int unused)
{
    Chunk *chunk = first;
    unsigned offset = 0;
    while (chunk)
    {
        Chunk *next = chunk->next;
        memcpy(destination + offset, chunk + 1, chunk->used);
        offset += chunk->used;
        chunk = next;
    }
    return destination;
}

// FUNCTION: 0x0041FBE0
char *TxnPacket::GetTxnName(char *destination, unsigned size)
{
    unsigned n = GetSize();
    if (!destination || size < n)
        return 0;
    if (!HasChunks())
        return static_cast<char *>(memcpy(destination, data, n));
    return FUN_0041FB90(destination, size);
}

// FUNCTION: 0x0041FC40
const char *TxnPacket::Find(const char *key)
{
    const char *result = 0;
    Chunk *node = first;
    if (!node)
    {
        result = DirtySDK::TagFieldFind(data, key);
        if (result)
            return result;
    }
    else
    {
        do
        {
            Chunk *next = node->next;
            result = DirtySDK::TagFieldFind(node->Data(), key);
            if (result)
                return result;
            node = next;
        } while (node);
    }
    return 0;
}

static __forceinline bool ReadErrorField(TxnPacket *owner, const char *key, char *out, int size)
{
    const char *value = owner->Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

static __forceinline int ReadErrorCode(TxnPacket *owner, const char *key)
{
    const char *value = owner->Find(key);
    return value ? DirtySDK::TagFieldGetNumber(value, -1) : -1;
}

__forceinline bool ReadString(TxnPacket *owner, const char *key, char *out, int length)
{
    const char *value = owner->Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, length, "");
        return true;
    }
    out[0] = 0;
    return false;
}

__forceinline int ReadNumber(TxnPacket *owner, const char *key, int def)
{
    const char *value = owner->Find(key);
    return value ? DirtySDK::TagFieldGetNumber(value, def) : def;
}

static __forceinline bool ReadExceptionName(TxnPacket *owner, const char *key, char *name, int size)
{
    const char *value = owner->Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, name, size, "");
        return true;
    }
    name[0] = 0;
    return false;
}

static __forceinline bool ReadTxn(TxnPacket *fields, char *buffer)
{
    const char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, buffer, 32, "");
        return true;
    }
    return false;
}

} // namespace Fesl

static __forceinline bool ReadTagString(Fesl::TxnPacket *owner, const char *key, char *out, int size)
{
    const char *f = owner->Find(key);
    if (f)
    {
        DirtySDK::TagFieldGetString(f, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

static __forceinline int ReadTagNumber(Fesl::TxnPacket *owner, const char *key)
{
    const char *f = owner->Find(key);
    if (f)
        return DirtySDK::TagFieldGetNumber(f, 0);
    return 0;
}

static __forceinline bool ReadHistoryText(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, dest, 32, "");
        return true;
    }
    dest[0] = 0;
    return false;
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    const char *field = owner->Find(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

static __forceinline bool ReadGroupString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, out, 32, "");
        return true;
    }
    out[0] = 0;
    return false;
}

static __forceinline void ReadSettingString(Fesl::TxnPacket *owner, const char *key, char *dst, int size)
{
    const char *p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, dst, size, "");
    else
        *dst = 0;
}

static __forceinline int ReadSettingNumber(const char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(field, fallback);
}

namespace Fesl
{
// FUNCTION: 0x0041FC90
unsigned char TxnPacket::Delete(const char *key)
{
    _ReadWriteBarrier();
    Chunk *node = first;
    return node && node->RemoveFromChain(this, key);
}

// FUNCTION: 0x0041FCE0
bool TxnPacket::HasError() const
{
    return status != 0;
}

// FUNCTION: 0x0041FCF0
void TxnPacket::AppendData(const void *source, unsigned size)
{
    if (!first && chunkCount)
    {
        if (capacity - length < size)
        {
            status = -100;
            return;
        }
        memcpy(data + length, source, size);
        length = strlen(data);
        return;
    }

    unsigned n = 0;
    if (!chunkCount)
    {
        n = GetFragmentationSize();
        if (size > n)
            n = GetFragmentationSize() * (size / n + 1);
        FUN_0041FA90(n);
    }
    if (last->size - last->used < size)
        FUN_0041FA20(FUN_0041F9C0(n, size));
    memcpy(data, source, size);
    length += size - last->used;
    last->used = size;
}

// FUNCTION: 0x0041FDE0
bool TxnPacket::GetString(const char *key, char *out, int size)
{
    const char *value = Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x0041FE20
void TxnPacket::Clear()
{
    if (first)
    {
        Chunk *n = first->next;
        while (n)
        {
            Chunk *nx = n->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(n, 3);
            n = nx;
        }
        capacity = first->size;
        first->next = 0;
        first->used = 0;
        last = first;
        chunkCount = 1;
        data = first->Data();
    }
    if (data)
        *data = 0;
    length = 0;
    status = 0;
    packetMode = 4;
}

} // namespace Fesl

// FUNCTION: 0x0041FEB0
int __cdecl FUN_0041FEB0(unsigned char *buffer, int size, unsigned char *text)
{
    if (!buffer)
        return -1;
    unsigned char first;
    if (!text || (first = *text) <= 32)
        return -1;
    unsigned char *p = buffer;
    unsigned char *end;
    unsigned char *output;
    if (first == '~')
    {
        if (!*p)
            goto ready;
        do
        {
            ++p;
        } while (*p);
        if (p == buffer || p[-1] < 32 || p[-1] == DAT_00bf1482 || p >= buffer + size - 1)
            goto ready;
        *p++ = DAT_00bf1482;
        *p = 0;
        _ReadWriteBarrier();
        end = p;
        output = p;
        goto found;
    }
    bool matched = false;
    if (!*p)
        goto ready;
    do
    {
        if (*p <= 32)
        {
            ++p;
            continue;
        }
        if (DAT_00ae1108[*p] == 1)
            goto ready;
        _ReadBarrier();
        unsigned char a = DAT_00ae1108[*p];
        unsigned char b = DAT_00ae1108[first];
        if (a == b)
        {
            unsigned char *q = text;
            int offset = p - q;
            do
            {
                if (a < 2)
                    break;
                a = DAT_00ae1108[q[offset + 1]];
                b = DAT_00ae1108[q[1]];
                ++q;
            } while (a == b);
        }
        if ((unsigned)b + (unsigned)a == 2)
        {
            matched = true;
            break;
        }
        do
        {
            ++p;
        } while (*p >= 32);
    } while (*p);
    if (!matched)
    {
        if (p != buffer && p[-1] >= 32 && (unsigned)p[-1] != (int)DAT_00bf1482 && p < buffer + size - 1)
        {
            *p++ = DAT_00bf1482;
            *p = 0;
        }
    ready:
        end = p;
        output = p;
        goto found;
    }
    end = p;
    output = p;
    while (*end >= 32)
        ++end;
    if (*end > 0)
        ++end;
found:
    int count = 0;
    while (text[count] >= 32)
        ++count;
    ++count;
    int delta = count - (end - p);
    p = end;
    while (*p)
        ++p;
    ++p;
    if (delta > 0 && buffer + size - p < delta)
        return -1;
    if (!delta)
    {
        if (!memcmp(output, text, count))
            return 0;
    }
    else
    {
        if (delta > 0)
            memmove(end + delta, end, p - end);
        if (delta < 0)
            memmove(output, output - delta, p - (output - delta));
    }
    memcpy(output, text, count);
    if (!output[count] && DAT_00bf1482 != 10)
    {
        output[count - 1] = 0;
        return count;
    }
    output[count - 1] = (volatile char &)DAT_00bf1482;
    return count;
}

// FUNCTION: 0x00420170
static int FUN_00420170(char *dst, int dstSize, const char *key, const char *val, int valSize)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *tmp = (char *)DAT_00C1D9E0->vf07_Allocate(valSize + 0x200, 2);
    if (!val)
    {
        DirtySDK::TagFieldDelete(dst, key);
        return 0;
    }
    char *p = tmp;
    if (!key)
    {
        *dst = '\0';
    }
    else
    {
        for (const char *k = key; *k != 0; ++k)
            *p++ = *k;
        *p++ = '=';
    }
    unsigned int rem = (unsigned int)((tmp - p) + 4);
    const char *s = val;
    while (*s && *s != ' ')
        s++;
    if (*s == ' ')
    {
        *p++ = '"';
        rem--;
    }
    while (*val && rem > 0)
    {
        _ReadBarrier();
        unsigned char c = (unsigned char)*val;
        if (c < 0x20 || c == 0x7f || c == '=' || c == '"' || c == ':' || c == '%' || c == '^')
        {
            if (rem >= 3)
            {
                *p++ = '%';
                *p++ = s_hexHi[(unsigned char)*val];
                *p++ = s_hexLo[(unsigned char)*val];
            }
            rem -= 3;
        }
        else
        {
            *p++ = c;
            rem--;
        }
        val++;
    }
    if (rem <= 0)
        return -1;
    if (*s == ' ')
        *p++ = '"';
    *p = '\0';
    int res = FUN_0041FEB0(reinterpret_cast<unsigned char *>(dst), dstSize, reinterpret_cast<unsigned char *>(tmp));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(tmp, 2);
    return res;
}

namespace Fesl
{
// FUNCTION: 0x004202F0
bool TxnPacket::GetBinaryField(const char *key, void *out, int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned n = ((unsigned)(size + 2) / 3) * 4 + 1;
    char *buf = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(n, 2));
    if (!buf)
    {
        DAT_00C1D9E8->Printf(0, "--- out of memory\n");
        return false;
    }
    const char *field = Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, buf, n, "");
        if (n & 1)
        {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, (char *)out);
        }
        else
        {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, (const char *)buf, (char *)out);
        }
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buf, 2);
        return true;
    }
    *buf = 0;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(buf, 2);
    return false;
}

// FUNCTION: 0x00420400
static int Base64Decode(int len, const char *str, unsigned char *out)
{
    if ((len % 4) != 0 || len < 4)
        return 0;
    if (len != 0)
    {
        char c0 = str[len - 4];
        char c1 = str[len - 3];
        char c2 = str[len - 2];
        char c3 = str[len - 1];
        if (c0 >= '+' && c1 >= '+' && c2 >= '+' && c3 >= '+' && c0 <= 'z' && c1 <= 'z' && c2 <= 'z' && c3 <= 'z')
        {
            signed char v0 = s_base64DecodeTable[c0 - '+'];
            signed char v1 = s_base64DecodeTable[c1 - '+'];
            signed char v2 = s_base64DecodeTable[c2 - '+'];
            if (v0 >= 0 && v1 >= 0)
            {
                if (v2 >= 0 && s_base64DecodeTable[c3 - '+'] >= 0)
                {
                    out[0] = 0;
                    out[1] = 0;
                    return 0;
                }
                if (c2 == '=' && c3 == '=')
                {
                    out[0] = (unsigned char)((v0 << 2) | ((v1 >> 4) & 3));
                    out[1] = 0;
                    return 1;
                }
                if (v2 >= 0 && c3 == '=')
                {
                    out[0] = (unsigned char)((v0 << 2) | ((v1 >> 4) & 3));
                    out[1] = (unsigned char)((v1 << 4) | ((v2 >> 2) & 0x3f));
                    return 1;
                }
            }
        }
    }
    return 0;
}

} // namespace Fesl

// Appends the base64 encoding of the input to the output string.
// FUNCTION: 0x00420510
void FUN_00420510(int count, const char *input, char *output)
{
    // HACK(0x00420510): read the input pointer once through a volatile lvalue so it is loaded into ebx at entry
    // (the exe keeps it live across the Base64Decode call; a plain parameter is loaded only after the call).
    const char *volatile *ps = &input;
    // HACK(0x00420510): phantom identical-arm test on `output` puts the output home load before the volatile
    // access (output home dead there, so temp/i get the exe's slots); tail merging removes the branch.
    const char *in = output ? *ps : *ps;
    input = in; // HACK(0x00420510): named intermediate; its symbol number sets the operand order at the branch-1 `|`
    int len = (int)strlen(output);
    char temp[2];
    temp[0] = 0;
    temp[1] = 0;
    int i = 0;
    if (Fesl::Base64Decode(len, output, (unsigned char *)temp))
    {
        if (!temp[1])
        {
            output[len - 4] = s_base64EncodeTable[(temp[0] & 0xff) >> 2];
            output[len - 3] = s_base64EncodeTable[(((temp[0] & 0xff) & 3) << 4) | ((unsigned char)input[0] >> 4)];
            output[len - 2] =
                s_base64EncodeTable[((input[0] & 0xf) << 2) | ((unsigned)(unsigned char)input[1] >>
                                                               6)]; // HACK(0x00420510): (unsigned) shifts temp
                                                                    // numbering so this `|` puts the shift first
            output[len - 1] = s_base64EncodeTable[input[1] & 0x3f];
            i = 2;
            count -= 2;
        }
        else
        {
            output[len - 4] = s_base64EncodeTable[(temp[0] & 0xff) >> 2];
            output[len - 3] = s_base64EncodeTable[(((temp[0] & 0xff) & 3) << 4) | ((temp[1] & 0xff) >> 4)];
            output[len - 2] = s_base64EncodeTable[(((temp[1] & 0xff) & 0xf) << 2) | ((unsigned char)input[0] >> 6)];
            output[len - 1] = s_base64EncodeTable[input[0] & 0x3f];
            count -= 1;
            i = 1;
        }
    }
    while (count >= 3)
    {
        output[len] = s_base64EncodeTable[(input[i] & 0xff) >>
                                          2]; // HACK(0x00420510): spelling shifts temp numbering (tail-2 `|` order)
        output[len + 1] =
            s_base64EncodeTable[(((unsigned char)input[i] & 3) << 4) | ((unsigned char)input[i + 1] >> 4)];
        output[len + 2] =
            s_base64EncodeTable[(((unsigned char)input[i + 1] & 0xf) << 2) | ((unsigned char)input[i + 2] >> 6)];
        output[len + 3] =
            s_base64EncodeTable[(unsigned char)input[i + 2] &
                                0x3f]; // HACK(0x00420510): redundant cast shifts temp numbering (tail-2 `|` order)
        len += 4;
        i += 3;
        count -= 3;
    }
    switch (count)
    {
    case 1:
        output[len] = s_base64EncodeTable[(unsigned char)input[i] >> 2];
        output[len + 1] = s_base64EncodeTable[(input[i] & 3) << 4];
        output[len + 2] = '=';
        output[len + 3] = '=';
        len += 4;
        break;
    case 2:
        output[len] = s_base64EncodeTable[(unsigned char)input[i] >> 2];
        output[len + 1] = s_base64EncodeTable[((unsigned char)input[i + 1] >> 4) | ((input[i] & 3) << 4)];
        output[len + 2] = s_base64EncodeTable[(input[i + 1] & 0xf) << 2];
        output[len + 3] = '=';
        len += 4;
        break;
    }
    output[len] = 0;
}

namespace Fesl
{
// FUNCTION: 0x00420780
bool HandlerKey::Matches(const HandlerKey &other)
{
    if (strcmp(name, other.name) != 0)
        return false;
    if (id)
        return id == other.id;
    return strcmp(qualifier, other.qualifier) == 0;
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void TransactorImpl::OnConnected()
{
    DAT_00C1D9E8->Write("conn made\n");
    stateNotifier->NotifyStateChange(3, 0);
}

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    stateNotifier->NotifyStateChange(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    stateNotifier->NotifyStateChange(0, &local);
}

namespace Fesl
{
// FUNCTION: 0x004208C0
unsigned char FUN_004208C0(FeslAriesPacket *out, TxnPacket *source)
{
    unsigned char allocated = 0;
    out->type = source->messageType;
    out->subtype = source->GetFlags();
    if (source->first && source->first != source->last)
    {
        unsigned length = source->length;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        unsigned size = length + 1;
        out->payload = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 2));
        source->GetTxnName(const_cast<char *>(out->payload), length);
        const_cast<char *>(out->payload)[length] = 0;
        out->size = size;
        allocated = 1;
    }
    else
    {
        out->payload = source->data;
        out->size = source->length + 1;
    }
    out->encrypted = source->encrypted;
    out->fields = source->value;
    return allocated;
}

} // namespace Fesl

// FUNCTION: 0x00420960
TransactorImpl::Slot *TransactorImpl::FUN_00420960()
{
    for (int i = 0; i < 0x20; ++i)
    {
        if (!slots[i].used)
        {
            slots[i].used = true;
            if (i + 1 > slotCount)
                slotCount = i + 1;
            return &slots[i];
        }
    }
    return 0;
}

// FUNCTION: 0x004209A0
TransactorImpl::Slot *TransactorImpl::FUN_004209A0(Fesl::HandlerKey *value)
{
    int i = 0;
    if (value)
    {
        int limit = slotCount;
        Slot *record = slots;
        for (;;)
        {
            _ReadWriteBarrier();
            if (!value || i >= limit)
                break;
            if (record->used && value->Matches(record->key))
                return record;
            ++i;
            ++record;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// Sets the transaction's deadline and keeps the earliest one.
// FUNCTION: 0x004209F0
inline __declspec(noinline) void TransactorImpl::FUN_004209F0(Fesl::PendingTransaction *transaction, unsigned delay)
{
    Fesl::CriticalSection &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    transaction->timeout = now + delay;
    if (!deadline || transaction->timeout < deadline)
        deadline = transaction->timeout;
}

// FUNCTION: 0x00420A30
int Fesl::TheaterTransactionTransport::vf08(Fesl::TxnPacket *fields)
{
    const char *value = fields->Find(DAT_00BF1490);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00420A60
int Fesl::TheaterTransactionTransport::vf0C(const Fesl::TxnPacket *fields)
{
    return fields->GetFlags();
}

bool Fesl::TransactionTransport::vf10(TxnPacket *, char *, int)
{
    return false;
}

bool Fesl::TransactionTransport::vf20(const TxnPacket *)
{
    return false;
}

int Fesl::TransactionTransport::vf24(TxnPacket *)
{
    return 0;
}

bool Fesl::TransactionTransport::vf28(const TxnPacket *)
{
    return false;
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool Fesl::FeslTransactionTransport::vf1C(const TxnPacket *)
{
    return false;
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool Fesl::TheaterTransactionTransport::vf1C(const TxnPacket *)
{
    return false;
}

// Slot 5 of both transaction transports (vftables 0x00AE2770 and 0x00AE279C): the hub's service 18 handles the packet.
// FUNCTION: 0x00420A70
Fesl::TxnService *Fesl::TheaterTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *)
{
    return static_cast<Fesl::TxnService *>(hub->services[18]);
}

// FUNCTION: 0x00420A80
unsigned Fesl::TheaterTransactionTransport::vf18(const Fesl::TxnPacket *, char enabled, char)
{
    unsigned result = 0;
    if (enabled != 0)
        result = 0x40000000;
    return result;
}

namespace Fesl
{
// Sibling of TheaterTransactionTransport: stateless global 0x00BF1DE4 (vftable 0x00AE279C).
class TheaterTransactionTransportV2 : public TheaterTransactionTransport
{
  public:
    virtual void vf04(TxnPacket *request, int id);                                     // 0x004254E0
    virtual int vf08(TxnPacket *packet);                                               // 0x00420A90
    virtual int vf0C(const TxnPacket *packet);                                         // 0x00420AC0
    virtual unsigned vf18(const TxnPacket *packet, char isRequest, char isFragmented); // 0x00420AE0
    virtual bool vf1C(const TxnPacket *packet);                                        // 0x00420B00
};
} // namespace Fesl

// FUNCTION: 0x00420A90
int Fesl::TheaterTransactionTransportV2::vf08(Fesl::TxnPacket *fields)
{
    const char *value = fields->Find(DAT_00BF1494);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00420AC0
int Fesl::TheaterTransactionTransportV2::vf0C(const Fesl::TxnPacket *fields)
{
    unsigned value = fields->GetFlags();
    unsigned mask = (value & 0x40000000u) ? 0xffffffffu : 0u;
    return static_cast<int>(~mask & value);
}

// FUNCTION: 0x00420AE0
unsigned Fesl::TheaterTransactionTransportV2::vf18(const Fesl::TxnPacket *fields, char enabled, char)
{
    unsigned value = fields->GetFlags();
    if (value == 0 && enabled != 0)
        value = 0x40000000;
    return value;
}

// FUNCTION: 0x00420B00
bool Fesl::TheaterTransactionTransportV2::vf1C(const Fesl::TxnPacket *fields)
{
    return ((fields->GetFlags() >> 30) & 1) != 0;
}

namespace Fesl
{
// Clears the cached state.
// FUNCTION: 0x00420B10
void UserInfoImpl::SetSessionId(int first, int second)
{
    if (!(sessionIdLow | sessionIdHigh))
    {
        sessionIdLow = first;
        sessionIdHigh = second;
    }
}

// FUNCTION: 0x00420B40
unsigned char UserInfoImpl::GetSessionId(unsigned int *out)
{
    if (out != 0 && hasExternalId != 0)
    {
        memcpy(out, &externalId, sizeof(externalId));
    }
    return hasExternalId;
}

// FUNCTION: 0x00420B70
unsigned char UserInfoImpl::FUN_00420B70(unsigned *out)
{
    if (out != 0 && active != 0)
        memcpy(out, data.bytes, 36);
    return active;
}

// FUNCTION: 0x00420BA0
int UserInfoImpl::FUN_00420BA0(int index) const
{
    return 0 < flags[index];
}

} // namespace Fesl

// FUNCTION: 0x00420BC0
__int64 FUN_00420BC0(short *words, unsigned int count)
{
    __int64 sum = 0;
    short *p = words;
    count -= count & 1;
    for (; count != 0; count -= 2)
    {
        sum += *p++;
        if (sum & 0xffff0000)
            sum = (sum & 0xffff) + 1;
    }
    return ~(sum & 0xffff);
}

// FUNCTION: 0x00420C20
void FUN_00420C20(const __int64 *values, unsigned count, char *output, unsigned capacity, char separator)
{
    *output = 0;
    if (count >= 1)
    {

        char sep[2];
        unsigned length = 0;
        sep[0] = separator;
        sep[1] = 0;
        for (unsigned i = 0; i < count; ++i)
        {
            int bufferStorage[9];
            char *buffer = (char *)bufferStorage;
            sprintf(buffer, "%I64d", values[i]);
            unsigned n = strlen(buffer);
            if (length + n + 1 >= capacity)
                return;
            if (i > 0)
            {
                strcat(output, sep);
                ++length;
            }
            strcat(output, buffer);
            length += n;
        }
    }
}

// FUNCTION: 0x00420D40
__int64 FUN_00420D40()
{
    __int64 result;
    _time64(&result);
    return result;
}

namespace Fesl
{
// FUNCTION: 0x00420D60
void IntrusiveList::Clear()
{
    Node *node = head;
    while (node)
    {
        Node *next = node->next;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(node, 0);
        node = next;
    }
    count = 0;
    head = 0;
    tail = 0;
}

// FUNCTION: 0x00420DC0
inline void *IntrusiveList::Append(unsigned payloadSize)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    Node *node = static_cast<Node *>(DAT_00C1D9E0->vf07_Allocate(payloadSize + sizeof(Node), 0));
    node->next = 0;
    if (!tail)
        head = node;
    else
        tail->next = node;
    ++count;
    tail = node;
    return node + 1;
}

// FUNCTION: 0x00420E20
void IntrusiveList::PopFront()
{
    if (head)
    {
        Node *next = head->next;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(head, 0);
        head = next;
        if (!next)
            tail = 0;
        --count;
    }
}

} // namespace Fesl

// FUNCTION: 0x00420E70
bool ErrorQueue::Pop(ErrorCase *out)
{
    --count;
    if (count >= 0 && count < 10)
    {
        out->statusCallback = cases[count].statusCallback;
        out->code = cases[count].code;
        out->statusCallbackContext = cases[count].statusCallbackContext;
        out->callback = cases[count].callback;
        out->size = cases[count].size;
        memcpy(out->payload, cases[count].payload, out->size);
        return true;
    }
    count = -1;
    return false;
}

// FUNCTION: 0x00420F30
bool ErrorQueue::AddNewErrorCase(int code, FeslCallback callback, const void *payload, volatile unsigned size)
{
    if (count == -1)
        count = 0;
    if (count < 10)
    {
        cases[count].code = code;
        FeslCallback &dest = cases[count].callback;
        dest.prefix = callback.prefix;
        unsigned requested = size;
        dest.word5 = callback.word5;
        unsigned length = requested;
        if (requested > 16)
        {
            length = 16;
            DAT_00C1D9E8->Printf(0,
                                 "ErrorQueue::AddNewErrorCase exceeded max payload "
                                 "size, payload truncated from %d down to %d bytes\n",
                                 requested, 16);
        }
        cases[count].size = length;
        memcpy(cases[count].payload, payload, length);
        ++count;
        return true;
    }
    return false;
}

// FUNCTION: 0x00420FF0
bool ErrorQueue::FUN_00420FF0(unsigned code, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f,
                              unsigned state)
{
    if (count == -1)
    {
        count = 0;
    }
    else if (count < 10)
    {
        // Use the existing count.
    }
    else
    {
        return false;
    }
    cases[count].code = code;
    int i = count;
    cases[i].statusCallback.prefix.dispatchThunk = a;
    FeslCallback *callback = &cases[i].statusCallback;
    callback->prefix.callbackObject = b;
    callback->prefix.callbackFunction = c;
    callback->prefix.word3 = d;
    callback->prefix.word4 = e;
    callback->word5 = f;
    cases[count].statusCallbackContext = state;
    ++count;
    return true;
}

// Outputs the diagnostic and breaks into the debugger.
// FUNCTION: 0x00421060
void FUN_00421060(const char *message)
{
    OutputDebugStringA(message);
    __debugbreak();
    __assume(0);
}

// Links the nodes of the (aligned) buffer into the free list; the last node ends it.
// FUNCTION: 0x00421070
void eastl::fixed_pool_base::init(void *pMemory, size_t memorySize, size_t nodeSize, size_t alignment, size_t)
{
    if (alignment < 1)
        alignment = 1;
    if (nodeSize < sizeof(Link))
        nodeSize = (alignment + sizeof(Link) - 1) & ~(alignment - 1);

    Link *pLink = reinterpret_cast<Link *>((reinterpret_cast<uintptr_t>(pMemory) + alignment - 1) & ~(alignment - 1));
    mpHead = pLink;
    Link *const pLinkEnd =
        reinterpret_cast<Link *>(static_cast<char *>(pMemory) + (memorySize / nodeSize - 1) * nodeSize);
    while (pLink < pLinkEnd)
    {
        pLink->mpNext = reinterpret_cast<Link *>(reinterpret_cast<char *>(pLink) + nodeSize);
        pLink = pLink->mpNext;
    }
    pLink->mpNext = NULL;
}

// FUNCTION: 0x004210E0
FeslTreeNode *FUN_004210E0(FeslTreeNode *node)
{
    return eastl::RBTreeIncrement(node);
}

// FUNCTION: 0x00421120
eastl::rbtree_node_base *eastl::RBTreeDecrement(const eastl::rbtree_node_base *pNode)
{
    FeslTreeNode *node = const_cast<FeslTreeNode *>(pNode);
    FeslTreeNode *parent = node->mpNodeParent;
    if (parent->mpNodeParent == node && node->mColor == 0)
        return node->mpNodeRight;

    FeslTreeNode *r = node->mpNodeLeft;
    if (r != 0)
    {
        while (r->mpNodeRight != 0)
            r = r->mpNodeRight;
        return r;
    }
    FeslTreeNode *p;
    p = node->mpNodeParent;
    if (node == p->mpNodeLeft)
    {
        do
        {
            node = p;
            p = p->mpNodeParent;
        } while (node == p->mpNodeLeft);
    }
    return p;
}

// FUNCTION: 0x00421160
FeslTreeNode *FUN_00421160(FeslTreeNode *node, FeslTreeNode *root)
{
    FeslTreeNode *child = node->mpNodeRight;
    node->mpNodeRight = child->mpNodeLeft;
    if (child->mpNodeLeft)
        child->mpNodeLeft->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeLeft)
        node->mpNodeParent->mpNodeLeft = child;
    else
        node->mpNodeParent->mpNodeRight = child;
    child->mpNodeLeft = node;
    node->mpNodeParent = child;
    return root;
}

// FUNCTION: 0x004211B0
FeslTreeNode *FUN_004211B0(FeslTreeNode *node, FeslTreeNode *other)
{
    FeslTreeNode *left = node->mpNodeLeft;
    node->mpNodeLeft = left->mpNodeRight;
    if (left->mpNodeRight != 0)
        left->mpNodeRight->mpNodeParent = node;
    left->mpNodeParent = node->mpNodeParent;
    if (node == other)
    {
        left->mpNodeRight = node;
        node->mpNodeParent = left;
        return left;
    }
    FeslTreeNode *parent = node->mpNodeParent;
    if (node == parent->mpNodeRight)
    {
        parent->mpNodeRight = left;
        left->mpNodeRight = node;
        node->mpNodeParent = left;
        return other;
    }
    parent->mpNodeLeft = left;
    left->mpNodeRight = node;
    node->mpNodeParent = left;
    return other;
}

// FUNCTION: 0x00421200
void eastl::RBTreeInsert(eastl::rbtree_node_base *node, eastl::rbtree_node_base *parent, eastl::rbtree_node_base *head,
                         eastl::RBTreeSide side)
{
    node->mpNodeParent = parent;
    node->mpNodeRight = 0;
    node->mpNodeLeft = 0;
    node->mColor = 0;
    if (!side)
    {
        parent->mpNodeLeft = node;
        if (parent == head)
        {
            head->mpNodeParent = node;
            head->mpNodeRight = node;
        }
        else if (parent == head->mpNodeLeft)
            head->mpNodeLeft = node;
    }
    else
    {
        parent->mpNodeRight = node;
        if (parent == head->mpNodeRight)
            head->mpNodeRight = node;
    }
    while (node != head->mpNodeParent && node->mpNodeParent->mColor == 0)
    {
        FeslTreeNode *p = node->mpNodeParent;
        FeslTreeNode *grand = p->mpNodeParent;
        if (p == grand->mpNodeLeft)
        {
            FeslTreeNode *uncle = grand->mpNodeRight;
            if (uncle && uncle->mColor == 0)
            {
                p->mColor = 1;
                uncle->mColor = 1;
                grand->mColor = 0;
                node = grand;
            }
            else
            {
                if (node == p->mpNodeRight)
                {
                    FeslTreeNode *root = head->mpNodeParent;
                    node = node->mpNodeParent;
                    RotateLeft(node, root);
                    head->mpNodeParent = root;
                }
                node->mpNodeParent->mColor = 1;
                grand->mColor = 0;
                FeslTreeNode *root = head->mpNodeParent;
                RotateRight(grand, root);
                head->mpNodeParent = root;
            }
        }
        else
        {
            FeslTreeNode *uncle = grand->mpNodeLeft;
            if (uncle && uncle->mColor == 0)
            {
                p->mColor = 1;
                uncle->mColor = 1;
                grand->mColor = 0;
                node = grand;
            }
            else
            {
                if (node == p->mpNodeLeft)
                {
                    FeslTreeNode *root = head->mpNodeParent;
                    node = node->mpNodeParent;
                    RotateRight(node, root);
                    head->mpNodeParent = root;
                }
                node->mpNodeParent->mColor = 1;
                grand->mColor = 0;
                FeslTreeNode *root = head->mpNodeParent;
                RotateLeft(grand, root);
                head->mpNodeParent = root;
            }
        }
    }
    head->mpNodeParent->mColor = 1;
}

// Calls the contextual dispatch routine or falls back to the plain callback.
// FUNCTION: 0x004213E0
void Fesl::MemberCallback::Invoke(TxnPacket *fields, int status)
{
    if (dispatch)
    {
        dispatch(this, reinterpret_cast<int>(fields), status);
        return;
    }
    if (storage.plain)
        storage.plain(reinterpret_cast<int>(fields), status);
}

// FUNCTION: 0x00421420
void Fesl::HandlerMap::FUN_00421420(FeslHandlerNode **table, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        FeslHandlerNode *node = table[i];
        while (node)
        {
            FeslHandlerNode *current = node;
            node = node->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(current, 0);
            else
                free(current);
        }
        table[i] = 0;
    }
}

// FUNCTION: 0x004214A0
void *__stdcall FUN_004214A0(unsigned n)
{
    unsigned count = n * 4;
    unsigned size = count + 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(size, 0);
    else
        p = malloc(size);
    memset(p, 0, count);
    ((int *)p)[n] = -1;
    return p;
}

typedef eastl::fixed_node_pool<28, 32, 4, 0, true, Fesl::ContainerAllocator> ServiceRegNodePool;

template <>
inline eastl::fixed_pool_with_overflow<Fesl::ContainerAllocator>::fixed_pool_with_overflow(
    void *pMemory, size_t memorySize, size_t nodeSize, size_t alignment, size_t alignmentOffset)
    : mOverflowAllocator(EASTL_FIXED_POOL_DEFAULT_NAME)
{
    fixed_pool_base::init(pMemory, memorySize, nodeSize, alignment, alignmentOffset);
    mpPoolBegin = pMemory;
    mpPoolEnd = (void *)((uintptr_t)pMemory + memorySize);
    mnNodeSize = (eastl_size_t)nodeSize;
}

// FUNCTION: 0x00421500 eastl::fixed_node_pool<28,32,4,0,1,Fesl::ContainerAllocator>::fixed_node_pool
template <>
ServiceRegNodePool::fixed_node_pool(void *pNodeBuffer)
    : mPool(pNodeBuffer, kNodesSize, kNodeSize, kNodeAlignment, kNodeAlignmentOffset)
{
}

// FUNCTION: 0x00421550
void *Fesl::CharBuffer::Allocate(size_t size)
{
    if (DAT_00C1D9E0 == 0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0 != 0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x004215A0 eastl::VectorBase<int,eastl::fixed_vector_allocator<4,32,4,0,1,Fesl::ContainerAllocator> >::DoFree
template <> void FeslIntVectorBase::DoFree(int *p, FeslIntVectorBase::size_type n)
{
    if (p)
    {
        if (p != mAllocator.mpPoolBegin)
            mAllocator.mOverflowAllocator.deallocate(p, n * sizeof(int));
    }
}

namespace Fesl
{
// FUNCTION: 0x00421610 Fesl::RegisteredService::`scalar deleting destructor'
RegisteredService::~RegisteredService()
{
}
__forceinline RegisteredService::RegisteredService() : next(0), previous(0)
{
}
inline CoreServicesRegistration::CoreServicesRegistration()
{
}
inline GameSummaryServiceRegistration::GameSummaryServiceRegistration()
{
}
inline RankingServiceRegistration::RankingServiceRegistration()
{
}
inline AchievementManagerRegistration::AchievementManagerRegistration()
{
}
inline TelemetryManagerRegistration::TelemetryManagerRegistration()
{
}

// FUNCTION: 0x00421660 Fesl::HubService::`scalar deleting destructor'
HubService::~HubService()
{
}
__forceinline HubService::HubService(::ServiceHubImpl *owner) : hub(owner)
{
}

} // namespace Fesl

// FUNCTION: 0x004216B0
inline void Fesl::AccountService::FUN_004216B0()
{
    if (!g_acctCommandsInitialized)
    {
        g_acctCmdNuLogin.context = g_acctDomain;
        g_acctCmdNuLogin.name = "NuLogin";
        g_acctCmdNuLogin.code = 0;
        g_acctCmdNuAddAccount.context = g_acctDomain;
        g_acctCmdNuAddAccount.name = "NuAddAccount";
        g_acctCmdNuAddAccount.code = 0;
        g_acctCmdNuAddPersona.context = g_acctDomain;
        g_acctCmdNuAddPersona.name = "NuAddPersona";
        g_acctCmdNuAddPersona.code = 0;
        g_acctCmdNuDisablePersona.context = g_acctDomain;
        g_acctCmdNuDisablePersona.name = "NuDisablePersona";
        g_acctCmdNuDisablePersona.code = 0;
        g_acctCmdGetCountryList.context = g_acctDomain;
        g_acctCmdGetCountryList.name = "GetCountryList";
        g_acctCmdGetCountryList.code = 0;
        g_acctCmdNuGetTos.context = g_acctDomain;
        g_acctCmdNuGetTos.name = "NuGetTos";
        g_acctCmdNuGetTos.code = 0;
        g_acctCmdNuCreateEncryptedToken.context = g_acctDomain;
        g_acctCmdNuCreateEncryptedToken.name = "NuCreateEncryptedToken";
        g_acctCmdNuCreateEncryptedToken.code = 0;
        g_acctCmdNuSuggestPersonas.context = g_acctDomain;
        g_acctCmdNuSuggestPersonas.name = "NuSuggestPersonas";
        g_acctCmdNuSuggestPersonas.code = 0;
        g_acctCmdNuLoginPersona.context = g_acctDomain;
        g_acctCmdNuLoginPersona.name = "NuLoginPersona";
        g_acctCmdNuLoginPersona.code = 0;
        g_acctCmdNuUpdatePassword.context = g_acctDomain;
        g_acctCmdNuUpdatePassword.name = "NuUpdatePassword";
        g_acctCmdNuUpdatePassword.code = 0;
        g_acctCmdNuGetAccount.context = g_acctDomain;
        g_acctCmdNuGetAccount.name = "NuGetAccount";
        g_acctCmdNuGetAccount.code = 0;
        g_acctCmdNuGetAccountByNuid.context = g_acctDomain;
        g_acctCmdNuGetAccountByNuid.name = "NuGetAccountByNuid";
        g_acctCmdNuGetAccountByNuid.code = 0;
        g_acctCmdNuGetAccountByPS3Ticket.context = g_acctDomain;
        g_acctCmdNuGetAccountByPS3Ticket.name = "NuGetAccountByPS3Ticket";
        g_acctCmdNuGetAccountByPS3Ticket.code = 0;
        g_acctCmdNuGetPersonas.context = g_acctDomain;
        g_acctCmdNuGetPersonas.name = "NuGetPersonas";
        g_acctCmdNuGetPersonas.code = 0;
        g_acctCmdNuUpdateAccount.context = g_acctDomain;
        g_acctCmdNuUpdateAccount.name = "NuUpdateAccount";
        g_acctCmdNuUpdateAccount.code = 0;
        g_acctCmdGameSpyPreAuth.context = g_acctDomain;
        g_acctCmdGameSpyPreAuth.name = "GameSpyPreAuth";
        g_acctCmdGameSpyPreAuth.code = 0;
        g_acctCmdNuXBL360Login.context = g_acctDomain;
        g_acctCmdNuXBL360Login.name = "NuXBL360Login";
        g_acctCmdNuXBL360Login.code = 0;
        g_acctCmdNuXBL360AddAccount.context = g_acctDomain;
        g_acctCmdNuXBL360AddAccount.name = "NuXBL360AddAccount";
        g_acctCmdNuXBL360AddAccount.code = 0;
        g_acctCmdNuPS3Login.context = g_acctDomain;
        g_acctCmdNuPS3Login.name = "NuPS3Login";
        g_acctCmdNuPS3Login.code = 0;
        g_acctCmdNuPS3AddAccount.context = g_acctDomain;
        g_acctCmdNuPS3AddAccount.name = "NuPS3AddAccount";
        g_acctCmdNuPS3AddAccount.code = 0;
        g_acctCmdTransactionException.context = g_acctDomain;
        g_acctCmdTransactionException.name = "TransactionException";
        g_acctCmdTransactionException.code = 0;
        g_acctCmdNuLookupUserInfo.context = g_acctDomain;
        g_acctCmdNuLookupUserInfo.name = "NuLookupUserInfo";
        g_acctCmdNuLookupUserInfo.code = 0;
        g_acctCmdNuSearchOwners.context = g_acctDomain;
        g_acctCmdNuSearchOwners.name = "NuSearchOwners";
        g_acctCmdNuSearchOwners.code = 0;
        g_acctCmdGetTelemetryToken.context = g_acctDomain;
        g_acctCmdGetTelemetryToken.name = "GetTelemetryToken";
        g_acctCmdGetTelemetryToken.code = 0;
        g_acctCmdNuGetEntitlements.context = g_acctDomain;
        g_acctCmdNuGetEntitlements.name = "NuGetEntitlements";
        g_acctCmdNuGetEntitlements.code = 0;
        g_acctCmdNuGetEntitlementCount.context = g_acctDomain;
        g_acctCmdNuGetEntitlementCount.name = "NuGetEntitlementCount";
        g_acctCmdNuGetEntitlementCount.code = 0;
        g_acctCmdNuEntitleGame.context = g_acctDomain;
        g_acctCmdNuEntitleGame.name = "NuEntitleGame";
        g_acctCmdNuEntitleGame.code = 0;
        g_acctCmdNuEntitleUser.context = g_acctDomain;
        g_acctCmdNuEntitleUser.name = "NuEntitleUser";
        g_acctCmdNuEntitleUser.code = 0;
        g_acctCmdGetLockerURL.context = g_acctDomain;
        g_acctCmdGetLockerURL.name = "GetLockerURL";
        g_acctCmdGetLockerURL.code = 0;
        g_acctCommandsInitialized = 1;
    }
}

namespace Fesl
{
// FUNCTION: 0x00421930
CountryListReader *CountryListReader::Init(TxnPacket *fields)
{
    owner = fields;
    const char *value = fields->Find("countryList.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00421970
bool ErrorContainerReader::ReadNext(char *name, int *error, int size)
{
    char key[64];
    sprintf(key, "errorContainer.%d.fieldName", index);
    if (ReadErrorField(owner, key, name, size))
    {
        sprintf(key, "errorContainer.%d.fieldError", index);
        *error = ReadErrorCode(owner, key);
        ++index;
        return true;
    }
    index = 0;
    return false;
}

// FUNCTION: 0x00421A30
NameListReader *NameListReader::Init(TxnPacket *fields)
{
    owner = fields;
    const char *value = fields->Find("names.[]");
    if (value)
    {
        count = DirtySDK::TagFieldGetNumber(value, 0);
        index = 0;
    }
    else
    {
        const struct
        {
            int count, index;
        } empty = {};
        count = empty.count;
        _ReadWriteBarrier();
        index = empty.index;
    }
    return this;
}

// FUNCTION: 0x00421A70
bool NameListReader::ReadNext(char *out, int size)
{
    char key[64];
    sprintf(key, "names.%d", index);
    const char *value = owner->Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        ++index;
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x00421AE0
PersonaListReader *PersonaListReader::Init(TxnPacket *fields)
{
    owner = fields;
    const char *value = fields->Find("personas.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00421B20
bool PersonaListReader::ReadNext(char *out, int size)
{
    char key[64];
    sprintf(key, "personas.%d", index);
    const char *value = owner->Find(key);
    if (value != 0)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        ++index;
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x00421B90
bool CountryRecord::ReadFromPacket(TxnPacket *owner, int index)
{
    struct
    {
        int data[16];
    } buffer;
    char *key = (char *)&buffer;
    key[0] = 0;
    memset(key + 1, 0, 63);
    sprintf(key, "countryList.%d.description", index);
    if (!ReadString(owner, key, description, 128))
        return false;
    sprintf(key, "countryList.%d.ISOCode", index);
    ReadString(owner, key, iso, 4);
    sprintf(key, "countryList.%d.parentalControlAgeLimit", index);
    age = ReadNumber(owner, key, 18);
    sprintf(key, "countryList.%d.registrationAgeLimit", index);
    registrationAge = ReadNumber(owner, key, 13);
    sprintf(key, "countryList.%d.allowEmailsDefaultValue", index);
    emails = ReadNumber(owner, key, 0) != 0;
    return true;
}

// FUNCTION: 0x00421D00
UserInfoListReader *UserInfoListReader::Init(TxnPacket *fields)
{
    count = 0;
    owner = fields;
    const char *value = fields->Find("userInfo.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    return this;
}

// FUNCTION: 0x00421D40
TelemetryToken::TelemetryToken(TxnPacket *fields)
{
    memset(token, 0, sizeof(token));
    fields->GetBinaryField("telemetryToken", token, sizeof(token));
    char *output = enabled;
    memset(output, 0, sizeof(enabled));
    const char *value = fields->Find("enabled");
    if (value)
        DirtySDK::TagFieldGetString(value, output, sizeof(enabled), "");
    else
        *output = 0;
    output = disabled;
    memset(output, 0, sizeof(disabled));
    value = fields->Find("disabled");
    if (value)
        DirtySDK::TagFieldGetString(value, output, sizeof(disabled), "");
    else
        *output = 0;
}

// FUNCTION: 0x00421E00
TagBufferReader *TagBufferReader::ReadUrl(TxnPacket *fields)
{
    owner = fields;
    char *out = value;
    const char *field = fields->Find("url");
    if (field)
        DirtySDK::TagFieldGetString(field, out, sizeof(value), "");
    else
        out[0] = 0;
    return this;
}

} // namespace Fesl

// FUNCTION: 0x00421E40
inline void Fesl::AchievementService::FUN_00421E40()
{
    if (!g_achiCommandsInitialized)
    {
        g_achiCmdGetOwnerAchievements.context = g_achiDomain;
        g_achiCmdGetOwnerAchievements.name = "GetOwnerAchievements";
        g_achiCmdGetOwnerAchievements.code = 0;
        g_achiCmdGetOwnerAchievementsByGroup.context = g_achiDomain;
        g_achiCmdGetOwnerAchievementsByGroup.name = "GetOwnerAchievementsByGroup";
        g_achiCmdGetOwnerAchievementsByGroup.code = 0;
        g_achiCmdGetAchievementDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitions.name = "GetAchievementDefinitions";
        g_achiCmdGetAchievementDefinitions.code = 0;
        g_achiCmdGetAchievementDefinitionsByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitionsByGroup.name = "GetAchievementDefinitionsByGroup";
        g_achiCmdGetAchievementDefinitionsByGroup.code = 0;
        g_achiCmdGetAchievementGroupDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementGroupDefinitions.name = "GetAchievementGroupDefinitions";
        g_achiCmdGetAchievementGroupDefinitions.code = 0;
        g_achiCmdGetAchievementHistories.context = g_achiDomain;
        g_achiCmdGetAchievementHistories.name = "GetAchievementHistories";
        g_achiCmdGetAchievementHistories.code = 0;
        g_achiCmdGetAchievementHistoriesByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementHistoriesByGroup.name = "GetAchievementHistoriesByGroup";
        g_achiCmdGetAchievementHistoriesByGroup.code = 0;
        g_achiCmdSetAchievements.context = g_achiDomain;
        g_achiCmdSetAchievements.name = "SetAchievements";
        g_achiCmdSetAchievements.code = 0;
        g_achiCmdUnsetAchievements.context = g_achiDomain;
        g_achiCmdUnsetAchievements.name = "UnsetAchievements";
        g_achiCmdUnsetAchievements.code = 0;
        g_achiCmdSynchAchievements.context = g_achiDomain;
        g_achiCmdSynchAchievements.name = "SynchAchievements";
        g_achiCmdSynchAchievements.code = 0;
        g_achiCmdEvalAchievements.context = g_achiDomain;
        g_achiCmdEvalAchievements.name = "EvalAchievements";
        g_achiCmdEvalAchievements.code = 0;
        g_achiCmdEvalAchievementsByGroup.context = g_achiDomain;
        g_achiCmdEvalAchievementsByGroup.name = "EvalAchievementsByGroup";
        g_achiCmdEvalAchievementsByGroup.code = 0;
        g_achiCmdAchievementStatusChange.context = g_achiDomain;
        g_achiCmdAchievementStatusChange.name = "AchievementStatusChange";
        g_achiCmdAchievementStatusChange.code = 0;
        g_achiCommandsInitialized = 1;
    }
}

// FUNCTION: 0x00421F70
Fesl::AchievementRecord::AchievementRecord()
{
    name[0] = 0;
    count = 0;
}

// FUNCTION: 0x00421FB0
Fesl::AchievementDefinitionRecord::AchievementDefinitionRecord()
{
    group[0] = 0;
}

// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool Fesl::NextChunkReader::ReadNextAchievementDef(AchievementDefPacket *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiDefs.%d.name", index);
    if (!ReadDefinitionString(owner, key, out->key))
        return false;
    sprintf(key, "achiDefs.%d.groupName", index);
    ReadDefinitionString(owner, key, out->group);
    const char *value;
    sprintf(key, "achiDefs.%d.pos", index);
    value = owner->Find(key);
    out->id = value ? FieldNumber(value, -1) : -1;
    sprintf(key, "achiDefs.%d.attribs.{", index);
    out->fields.Init(owner, key, "}");
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
Fesl::AchievementGroupDefinition::AchievementGroupDefinition()
{
    name[0] = 0;
}

// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool Fesl::NextChunkReader::ReadNextGroupDef(AchievementGroupDefinition *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiGrpDefs.%d.name", index);
    if (!ReadGroupString(owner, key, out->name))
        return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", index);
    out->fields.Init(owner, key, "}");
    ++index;
    return true;
}

// FUNCTION: 0x004221B0
Fesl::AchievementHistoryPacket::AchievementHistoryPacket() : ownerIdLow(0), ownerIdHigh(0), ownerType(0)
{
    text10[0] = 0;
    text30[0] = 0;
    count = 0;
}

// FUNCTION: 0x00422230
Fesl::NextChunkReader::NextChunkReader(TxnPacket *fields)
{
    owner = fields;
    index = 0;
    const char *tag = fields->Find("nextChunkFlag");
    int value = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    nextChunk = value != 0;
}

// FUNCTION: 0x00422280
Fesl::ChangeRecord::ChangeRecord()
{
    name[0] = 0;
    type = 0;
}

namespace Fesl
{
// Reads the next change's name, type and date from tag fields.
// FUNCTION: 0x004222B0
bool AchievementRecordReader::ReadNextChange(ChangeRecord *out)
{
    char date[32];
    char key[64];
    sprintf(key, "changes.%d.name", index);
    if (!ReadTagString(owner, key, out->name, 32))
        return false;
    sprintf(key, "changes.%d.typeId", index);
    out->type = ReadTagNumber(owner, key);
    date[0] = 0;
    sprintf(key, "changes.%d.date", index);
    ReadTagString(owner, key, date, 32);
    out->date.Parse(date);
    ++index;
    return true;
}

// FUNCTION: 0x004223B0
bool ExceptionListReader::ReadNext(char *name, int size, int *error)
{
    char key[64];
    sprintf(key, "exceptions.%d.name", index);
    if (ReadExceptionName(owner, key, name, size))
    {
        sprintf(key, "exceptions.%d.errorCode", index);
        const char *code = owner->Find(key);
        *error = code ? DirtySDK::TagFieldGetNumber(code, -1) : -1;
        ++index;
        return true;
    }
    index = 0;
    return false;
}

} // namespace Fesl

// FUNCTION: 0x00422490 Fesl::AriesTransport::`scalar deleting destructor'
Fesl::AriesTransport::~AriesTransport()
{
}
inline Fesl::AriesTransport::AriesTransport()
{
}
// FUNCTION: 0x004224B0 Fesl::TagFieldReader::`scalar deleting destructor'

namespace Fesl
{
// FUNCTION: 0x00422500
bool TagFieldReader::FUN_00422500(const char *key, char *out, int size, bool raw)
{
    char buffer[128];
    if (!raw)
        _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    const char *value = owner->Find(raw ? key : buffer);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x004225A0
bool TagFieldReader::FUN_004225A0(const char *key, char fallback, char raw)
{
    char buffer[128];
    if (!raw)
        _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    const char &first = raw ? *key : *buffer;
    TxnPacket *fields = owner;
    int defaultValue = fallback != 0;
    const char *value = fields->Find(&first);
    int result = value ? DirtySDK::TagFieldGetNumber(value, defaultValue) : defaultValue;
    return result != 0;
}

} // namespace Fesl

// FUNCTION: 0x00422640
inline void Fesl::PendingTransaction::Invoke(TxnPacket *response)
{
    Dispatch(&callback, reinterpret_cast<int>(response), reinterpret_cast<int>(context));
}

// Invokes the registered callback, or its fallback, with the object's data.
// FUNCTION: 0x00422670
inline void Fesl::PendingTransaction::InvokeStatusCallback(TxnPacket *value)
{
    DispatchStatus(&statusCallback, value, payload, payloadSize);
}

// The "fsys" command table (Hello, Ping, Goodbye, Suicide, MemCheck, GetPingSites), filled once.
// FUNCTION: 0x00422740
inline void Fesl::SystemService::FUN_00422740()
{
    if (!g_fsysCommandsInitialized)
    {
        g_fsysCmdHello.context = g_fsysDomain;
        g_fsysCmdHello.name = "Hello";
        g_fsysCmdHello.code = 0;
        g_fsysCmdPing.context = g_fsysDomain;
        g_fsysCmdPing.name = "Ping";
        g_fsysCmdPing.code = 0;
        g_fsysCmdGoodbye.context = g_fsysDomain;
        g_fsysCmdGoodbye.name = "Goodbye";
        g_fsysCmdGoodbye.code = 0;
        g_fsysCmdSuicide.context = g_fsysDomain;
        g_fsysCmdSuicide.name = "Suicide";
        g_fsysCmdSuicide.code = 0;
        g_fsysCmdMemCheck.context = g_fsysDomain;
        g_fsysCmdMemCheck.name = "MemCheck";
        g_fsysCmdMemCheck.code = 0;
        g_fsysCmdGetPingSites.context = g_fsysDomain;
        g_fsysCmdGetPingSites.name = "GetPingSites";
        g_fsysCmdGetPingSites.code = 0;
        g_fsysCommandsInitialized = true;
    }
}

// From src/ThirdParty_Fesl/0x004227E0_FUN_004227E0.cpp
// Reads connection settings and the current time from tag fields.
// FUNCTION: 0x004227E0
Fesl::HelloResponse::HelloResponse(TxnPacket *fields)
{
    owner = fields;
    const char *p = owner->Find("theaterPort");
    theaterPort = p ? ReadSettingNumber(p, 0) : 0;
    p = owner->Find("messengerPort");
    messengerPort = p ? ReadSettingNumber(p, 0) : 0;
    ReadSettingString(owner, "theaterIp", theaterIp, 64);
    ReadSettingString(owner, "messengerIp", messengerIp, 64);
    ReadSettingString(owner, "addressRemapping", addressRemapping, 1024);
    p = owner->Find("activityTimeoutSecs");
    timeout = p ? ReadSettingNumber(p, 200) : 200;
    CurrentTimeText buffer = {0};
    char *time = (char *)&buffer;
    p = owner->Find("curTime");
    if (p)
        DirtySDK::TagFieldGetString(p, time, 32, "");
    else
        time[0] = 0;
    currentTime.Parse(time);
    DAT_00C1D9E8->Printf(128, "Current Time: %s\n", time);
}

// From src/ThirdParty_Fesl/0x004229A0_FUN_004229A0.cpp
// Reads memcheck entries and combines the stored text with the salt.
// FUNCTION: 0x004229A0
Fesl::MemCheckRequest::MemCheckRequest(TxnPacket *owner)
{
    this->owner = owner;
    this->text[0] = 0;
    const char *p = owner->Find("salt");

    this->salt = p ? FieldNumber(p, 0) : 0;
    p = this->owner->Find("type");
    int type = p ? FieldNumber(p, 0) : 0;
    int i = 0;
    p = this->owner->Find("memcheck.[]");
    if (!p)
        return;
    {
        int count = FieldNumber(p, 0);
        if (count > 0)
        {
            MemcheckEntry entries[32];
            MemcheckText32 addrkey, lenkey, value;
            for (; i < count; ++i)
            {
                sprintf((char *)&addrkey, "memcheck.%d.addr", i);
                sprintf((char *)&lenkey, "memcheck.%d.len", i);
                p = this->owner->Find((char *)&addrkey);
                if (ReadMemcheckString(p, value))
                    sscanf((char *)&value, "0x%x", &entries[i].addr);
                else
                    entries[i].addr = 0;
                p = this->owner->Find((char *)&lenkey);
                entries[i].len = p ? FieldNumber(p, 0) : 0;
            }
            if (!type)
                this->text[0] = 0;
            unsigned n = 0;
            MemcheckText16 buf = {{0}};
            strncpy((char *)&buf, this->text, 8);
            sscanf((char *)&buf, "%x", &n);
            n ^= this->salt;
            sprintf((char *)&buf, "%08x", n);
            strncpy(this->text, (char *)&buf, 8);
        }
    }
}

// FUNCTION: 0x00422B60
bool Fesl::FeslDate::IsEqual(const DateRangeFilter *range)
{
    return range->CompareDate(this) == 0;
}

// FUNCTION: 0x00422B80
bool Fesl::FeslDate::IsLess(const DateRangeFilter *range)
{
    return range->CompareDate(this) < 0;
}

// FUNCTION: 0x00422BA0
bool Fesl::FeslDate::IsGreater(const DateRangeFilter *range)
{
    return range->CompareDate(this) > 0;
}

// FUNCTION: 0x00422BC0
void Fesl::FeslDateTime::SetToNow()
{
    __int64 now;
    _time64(&now);
    SetFromTime64(now);
}

void Fesl::DebugImpl::operator delete(void *p)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

// FUNCTION: 0x00422BF0
Fesl::DebugImpl::DebugImpl()
{
    outputCallback = FUN_0041DF70;
    flushCallback = NoOp;
    unk0C = 0;
    bufferSize = 0x400;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    buffer = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(bufferSize, 0));
    memset(buffer, 0, bufferSize);
    DirtySDK::NetCritInit(reinterpret_cast<DirtySDK::NetCrit *>(crit), "PlasmaLoggingCrit");
    enabled = true;
}

// FUNCTION: 0x00422C70
void Fesl::DebugImpl::Enable()
{
    enabled = true;
}

// FUNCTION: 0x00422C80
void Fesl::DebugImpl::Disable()
{
    enabled = false;
}

// FUNCTION: 0x00422C90
Fesl::DebugImpl::~DebugImpl() throw()
{
    if (buffer)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buffer, 0);
        buffer = 0;
        bufferSize = 0;
    }
    DirtySDK::NetCritKill(reinterpret_cast<DirtySDK::NetCrit *>(crit));
}

// FUNCTION: 0x00422CF0
void FUN_00422CF0(Fesl::DomainPartition *out, Fesl::TxnPacket *fields)
{
    char a[33] = {0}, b[33] = {0}, c[33] = {0};
    const char *p = fields->Find("domainPartition.domain");
    if (p)
        DirtySDK::TagFieldGetString(p, a, 33, "");
    else
        a[0] = 0;
    p = fields->Find("domainPartition.subDomain");
    if (p)
        DirtySDK::TagFieldGetString(p, b, 33, "");
    else
        b[0] = 0;
    p = fields->Find("domainPartition.Key");
    if (p)
        DirtySDK::TagFieldGetString(p, c, 33, "");
    else
        c[0] = 0;
    strncpy(out->components[0], a, 33);
    strncpy(out->components[1], b, 33);
    strncpy(out->components[2], c, 33);
}

// FUNCTION: 0x00422E30
void Fesl::DomainPartition::Parse(const char *path) throw()
{
    char *self = components[0];
    char buffer[100];
    if (!path)
        return;
    if (*path != '/')
    {
        if (!*path)
        {
            self[0] = 0;
            self[33] = 0;
            self[66] = 0;
        }
        return;
    }
    strncpy(buffer, path, 100);
    char *a = strtok(buffer, "/");
    if (!a)
        a = "";
    char *b = strtok(0, "/");
    if (!b)
        b = "";
    char *c = strtok(0, "/");
    if (!c)
        c = "";
    if (!a)
        self[0] = 0;
    else
        strncpy(self, a, 33);
    char *d = self + 33;
    if (!b)
        *d = 0;
    else
        strncpy(d, b, 33);
    d = self + 66;
    if (!c)
        *d = 0;
    else
        strncpy(d, c, 33);
}

// FUNCTION: 0x00422F20
inline void Fesl::GameSummaryService::FUN_00422F20()
{
    if (!Fesl::g_gsumCommandsInitialized)
    {
        Fesl::g_gsumCmdGetSessionId.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetSessionId.name = "GetSessionId";
        Fesl::g_gsumCmdGetSessionId.code = 0;
        Fesl::g_gsumCmdStartReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdStartReport.name = "StartReport";
        Fesl::g_gsumCmdStartReport.code = 0;
        Fesl::g_gsumCmdAddGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameSummary.name = "AddGameSummary";
        Fesl::g_gsumCmdAddGameSummary.code = 0;
        Fesl::g_gsumCmdAddTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddTeamInfo.name = "AddTeamInfo";
        Fesl::g_gsumCmdAddTeamInfo.code = 0;
        Fesl::g_gsumCmdAddPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddPlayerInfo.name = "AddPlayerInfo";
        Fesl::g_gsumCmdAddPlayerInfo.code = 0;
        Fesl::g_gsumCmdAddGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameEvents.name = "AddGameEvents";
        Fesl::g_gsumCmdAddGameEvents.code = 0;
        Fesl::g_gsumCmdAddGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameData.name = "AddGameData";
        Fesl::g_gsumCmdAddGameData.code = 0;
        Fesl::g_gsumCmdAddStats.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddStats.name = "AddStats";
        Fesl::g_gsumCmdAddStats.code = 0;
        Fesl::g_gsumCmdAddAchievements.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddAchievements.name = "AddAchievements";
        Fesl::g_gsumCmdAddAchievements.code = 0;
        Fesl::g_gsumCmdEndReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdEndReport.name = "EndReport";
        Fesl::g_gsumCmdEndReport.code = 0;
        Fesl::g_gsumCmdGetGameHistory.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameHistory.name = "GetGameHistory";
        Fesl::g_gsumCmdGetGameHistory.code = 0;
        Fesl::g_gsumCmdGetGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameSummary.name = "GetGameSummary";
        Fesl::g_gsumCmdGetGameSummary.code = 0;
        Fesl::g_gsumCmdGetPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetPlayerInfo.name = "GetPlayerInfo";
        Fesl::g_gsumCmdGetPlayerInfo.code = 0;
        Fesl::g_gsumCmdGetTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetTeamInfo.name = "GetTeamInfo";
        Fesl::g_gsumCmdGetTeamInfo.code = 0;
        Fesl::g_gsumCmdGetGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameData.name = "GetGameData";
        Fesl::g_gsumCmdGetGameData.code = 0;
        Fesl::g_gsumCmdGetGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameEvents.name = "GetGameEvents";
        Fesl::g_gsumCmdGetGameEvents.code = 0;
        DAT_00BF19E4.context = Fesl::g_gsumDomain;
        DAT_00BF19E4.name = "GameSummaryUpdateState";
        DAT_00BF19E4.code = 0;
        Fesl::g_gsumCommandsInitialized = 1;
    }
}

// From src/ThirdParty_Fesl/0x004230A0_FUN_004230A0.cpp
// Initializes game and session identifiers and state from tag fields.
// FUNCTION: 0x004230A0
Fesl::GameRecord *Fesl::GameRecord::Read(TxnPacket *p)
{
    int storage[16];
    char *buf = (char *)storage;
    owner = p;
    *(volatile char *)gameId = 0;
    *(volatile char *)sessionId = 0;
    const char *v = static_cast<TxnPacket *volatile &>(owner)->Find("gameId");
    if (v)
        FieldString(v, buf, 64);
    else
        strcpy(buf, "<InvalidGameId>");
    strncpy(gameId, buf, 64);
    v = owner->Find("state");
    state = v ? FieldNumber(v, -2) : -2;
    v = owner->Find("sessionId");
    if (v)
    {
        FieldString(v, buf, 64);
        strncpy(sessionId, buf, 64);
    }

    return this;
}

// ~TransactorImpl inlines the interface destructor, so its vftable and scalar deleting destructor come from here.
// FUNCTION: 0x00423180 Fesl::Transactor::`scalar deleting destructor'
Fesl::Transactor::~Transactor()
{
}
inline Fesl::Transactor::Transactor()
{
}

static __forceinline bool Valid(const FeslCallback &cb)
{
    return cb.prefix.dispatchThunk || cb.prefix.callbackFunction;
}

namespace Fesl
{
// Unregisters the listener base from the hub while lookups are outstanding.
// FUNCTION: 0x004231A0 Fesl::HostResolver::`scalar deleting destructor'
HostResolver::~HostResolver()
{
}
inline HostResolver::HostResolver()
{
}
__forceinline HostResolverImpl::~HostResolverImpl()
{
    if (count > 0)
        hub->RemoveListener(this);
}

} // namespace Fesl

// FUNCTION: 0x004231C0
inline void Fesl::RankingService::FUN_004231C0()
{
    if (!g_rankCommandsInitialized)
    {
        g_rankCmdUpdateStats.context = g_rankDomain;
        g_rankCmdUpdateStats.name = "UpdateStats";
        g_rankCmdUpdateStats.code = 0;
        g_rankCmdGetStats.context = g_rankDomain;
        g_rankCmdGetStats.name = "GetStats";
        g_rankCmdGetStats.code = 0;
        g_rankCmdGetStatsForOwners.context = g_rankDomain;
        g_rankCmdGetStatsForOwners.name = "GetStatsForOwners";
        g_rankCmdGetStatsForOwners.code = 0;
        g_rankCmdGetRankedStats.context = g_rankDomain;
        g_rankCmdGetRankedStats.name = "GetRankedStats";
        g_rankCmdGetRankedStats.code = 0;
        g_rankCmdGetRankedStatsForOwners.context = g_rankDomain;
        g_rankCmdGetRankedStatsForOwners.name = "GetRankedStatsForOwners";
        g_rankCmdGetRankedStatsForOwners.code = 0;
        g_rankCmdGetTopN.context = g_rankDomain;
        g_rankCmdGetTopN.name = "GetTopN";
        g_rankCmdGetTopN.code = 0;
        g_rankCmdGetTopNAndMe.context = g_rankDomain;
        g_rankCmdGetTopNAndMe.name = "GetTopNAndMe";
        g_rankCmdGetTopNAndMe.code = 0;
        g_rankCmdGetTopNAndStats.context = g_rankDomain;
        g_rankCmdGetTopNAndStats.name = "GetTopNAndStats";
        g_rankCmdGetTopNAndStats.code = 0;
        g_rankCmdGetDateRange.context = g_rankDomain;
        g_rankCmdGetDateRange.name = "GetDateRange";
        g_rankCmdGetDateRange.code = 0;
        g_rankCmdTransactionException.context = g_rankDomain;
        g_rankCmdTransactionException.name = "TransactionException";
        g_rankCmdTransactionException.code = 0;
        g_rankCommandsInitialized = 1;
    }
}

namespace Fesl
{
// FUNCTION: 0x004232B0
static bool FUN_004232B0(TxnPacket *owner, const char *prefix, volatile FeslStatEntryOut outParam)
{
    StatsReader::Stat *out = outParam.p;
    char fieldName[0x40];
    char keyBuf[0x40];
    char textBuf[0x100];

    sprintf(fieldName, "%skey", prefix);
    const char *v = owner->Find(fieldName);
    bool ok = false;
    if (v)
    {
        DirtySDK::TagFieldGetString(v, keyBuf, 0x40, "");
        ok = true;
    }
    if (!ok)
        return false;
    strncpy(out->key, keyBuf, 0x40);

    sprintf(fieldName, "%svalue", prefix);
    const char *valStr = (const char *)owner->Find(fieldName);
    float val;
    if (valStr)
        val = (float)atof(valStr);
    else
        val = 0.0f;
    out->value = val;

    sprintf(fieldName, "%stext", prefix);
    v = owner->Find(fieldName);
    if (v)
        DirtySDK::TagFieldGetString(v, textBuf, 0xFF, "");
    else
        textBuf[0] = '\0';
    strncpy(out->text, textBuf, 0xFF);
    return true;
}

// FUNCTION: 0x004233C0
StatsReader *StatsReader::Attach(TxnPacket *fields)
{
    owner = fields;
    index = 0;
    const char *value = fields->Find("stats.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    return this;
}

// FUNCTION: 0x00423400
bool StatsReader::FUN_00423400(unsigned int index, Stat *out)
{
    char prefix[0x40];
    out->value = 0.0f;
    out->key[0] = '\0';
    out->text[0] = '\0';
    if (index >= count)
        return false;
    sprintf(prefix, "stats.%d.", index);
    FeslStatEntryOut outArg = {out};
    return FUN_004232B0(owner, prefix, outArg);
}

} // namespace Fesl

// Stores connection details and reports the connection result.
// FUNCTION: 0x00423460
void ServiceHubImpl::FUN_00423460(short a, int b)
{
    if (b)
    {
        feslFields.address = b;
        feslFields.port = a;
        feslTransactor->stateNotifier->NotifyStateChange(2, 0);
        *reinterpret_cast<bool *>(&b) =
            !static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->IsSSLDisabled();
        int result = feslConnection->Connect(&feslFields, *reinterpret_cast<bool *>(&b));
        if (!result)
            return;
        b = result;
    }
    else
        b = -203;
    feslTransactor->stateNotifier->NotifyStateChange(0, &b);
}

namespace Fesl
{
// FUNCTION: 0x00423500
void ConnectionStateNotifier::NotifyStateChange(int value, int *error)
{
    if (value != currentValue)
    {
        currentValue = value;
        for (Entry *entry = entries; entry < entries + 8; ++entry)
        {
            if (entry->listener)
                entry->listener->OnStateChange(value, entry->connection, error);
        }
    }
}

// FUNCTION: 0x00423550
void ConnectionStateNotifier::AddListener(ConnectionStateListener *listener, TransactorImpl *connection)
{
    for (Entry *entry = entries; entry < entries + 8; ++entry)
    {
        if (!entry->listener)
        {
            entry->listener = listener;
            entry->connection = connection;
            return;
        }
    }
}

// FUNCTION: 0x00423580
void ConnectionStateNotifier::RemoveListener(ConnectionStateListener *listener)
{
    Entry *entry = entries;
    Entry *end = entries + 8;
    if (!(entry < end))
        return;
loop:
    if (entry->listener == listener)
        goto clear;
    ++entry;
    if (entry < end)
        goto loop;
    return;
clear:
    entry->listener = 0;
    entry->connection = 0;
}

void ConnectionStateNotifier::operator delete(void *memory)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(memory, 0);
    else
        free(memory);
}

// FUNCTION: 0x004235B0 Fesl::ConnectionStateNotifier::`scalar deleting destructor'

// FUNCTION: 0x00423600 Fesl::ConnectionStateSource::`scalar deleting destructor'
ConnectionStateSource::~ConnectionStateSource()
{
}
ConnectionStateSource::ConnectionStateSource()
{
}

int ConnectionStateNotifier::GetValue() const
{
    return currentValue;
}

ConnectionStateNotifier::ConnectionStateNotifier()
{
    currentValue = 0;
}

// FUNCTION: 0x00423620
ConnectionStateNotifier *FUN_00423620()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(ConnectionStateNotifier), 0);
    else
        memory = malloc(sizeof(ConnectionStateNotifier));
    if (memory)
        return new (memory) ConnectionStateNotifier;
    return 0;
}

// FUNCTION: 0x004236A0 Fesl::TelemetryManagerImpl::`scalar deleting destructor'

} // namespace Fesl

// Starts telemetry with the token the server sent and picks the local mode from the country lists.
// FUNCTION: 0x004236F0
void Fesl::TelemetryManagerImpl::FUN_004236F0(TxnPacket *response, int)
{
    int country;
    if (response->GetStatusValue())
    {
        lastError = response->GetStatusValue();
        connectionState = 4;
        return;
    }
    TelemetryToken reply(response);
    DirtySDK::TelemApiControl(telemetry, 0x6364626c, 0, reply.disabled);
    if (DirtySDK::TelemApiAuthorize(telemetry, reply.token) == 0 && DirtySDK::TelemApiStart(telemetry) > 0)
    {
        connectionState = 3;
        DirtySDK::TelemApiStatus(telemetry, 0x6c6f636c, (char *)&country, 4);
        if (strstr(reply.disabled, (const char *)&country))
        {
            state = 0;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 1, 0);
        }
        else if (strstr(reply.enabled, (const char *)&country))
        {
            state = 1;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
        }
        else
        {
            state = 2;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
        }
        SubmitEvent(0x48445752, 0x434e5452, (const char *)&country);
        FUN_0041E6A0();
        return;
    }
    lastError = 99;
    connectionState = 4;
}

// Reports the operating system and available disk space.
// FUNCTION: 0x00423840
void Fesl::TelemetryManagerImpl::ReportSystemInfo()
{
    SubmitEvent(0x48445752, 0x4f505359, FUN_0041E700());
    float space = 0.0f;
    LARGE_INTEGER available;
    if (GetDiskFreeSpaceExA(0, reinterpret_cast<PULARGE_INTEGER>(&available), 0, 0))
        space = static_cast<float>(available.QuadPart * 9.313225746154785e-10);
    FUN_0041E610(0x48445752, 0x48445350, space);
}

// FUNCTION: 0x004238B0
inline void Fesl::TheaterService::FUN_004238B0()
{
    if (!g_theaterCommandsInitialized)
    {
        const char *v = g_theaterDomain;
        const char *p = "";
        DAT_00bf1b70.context = v;
        DAT_00bf1b70.code = 0x434f4e4e;
        DAT_00bf1b70.name = p;
        g_thtrCmdUSER.context = v;
        g_thtrCmdUSER.code = 0x55534552;
        g_thtrCmdUSER.name = p;
        g_thtrCmdRLST.context = v;
        g_thtrCmdRLST.code = 0x524c5354;
        g_thtrCmdRLST.name = p;
        g_thtrCmdRDAT.context = v;
        g_thtrCmdRDAT.code = 0x52444154;
        g_thtrCmdRDAT.name = p;
        g_thtrCmdLLST.context = v;
        g_thtrCmdLLST.code = 0x4c4c5354;
        g_thtrCmdLLST.name = p;
        g_thtrCmdLDAT.context = v;
        g_thtrCmdLDAT.code = 0x4c444154;
        g_thtrCmdLDAT.name = p;
        g_thtrCmdGLST.context = v;
        g_thtrCmdGLST.code = 0x474c5354;
        g_thtrCmdGLST.name = p;
        g_thtrCmdGDAT.context = v;
        g_thtrCmdGDAT.code = 0x47444154;
        g_thtrCmdGDAT.name = p;
        g_thtrCmdGDET.context = v;
        g_thtrCmdGDET.code = 0x47444554;
        g_thtrCmdGDET.name = p;
        g_thtrCmdPDAT.context = v;
        g_thtrCmdPDAT.code = 0x50444154;
        g_thtrCmdPDAT.name = p;
        g_thtrCmdCGAM.context = v;
        g_thtrCmdCGAM.code = 0x4347414d;
        g_thtrCmdCGAM.name = p;
        g_thtrCmdUGAM.context = v;
        g_thtrCmdUGAM.code = 0x5547414d;
        g_thtrCmdUGAM.name = p;
        g_thtrCmdUGDE.context = v;
        g_thtrCmdUGDE.code = 0x55474445;
        g_thtrCmdUGDE.name = p;
        g_thtrCmdUPLA.context = v;
        g_thtrCmdUPLA.code = 0x55504c41;
        g_thtrCmdUPLA.name = p;
        g_thtrCmdUBRA.context = v;
        g_thtrCmdUBRA.code = 0x55425241;
        g_thtrCmdUBRA.name = p;
        g_thtrCmdEGAM.context = v;
        g_thtrCmdEGAM.code = 0x4547414d;
        g_thtrCmdEGAM.name = p;
        g_thtrCmdEGEG.context = v;
        g_thtrCmdEGEG.code = 0x45474547;
        g_thtrCmdEGEG.name = p;
        g_thtrCmdECNL.context = v;
        g_thtrCmdECNL.code = 0x45434e4c;
        g_thtrCmdECNL.name = p;
        g_thtrCmdEGRQ.context = v;
        g_thtrCmdEGRQ.code = 0x45475251;
        g_thtrCmdEGRQ.name = p;
        g_thtrCmdEGRS.context = v;
        g_thtrCmdEGRS.code = 0x45475253;
        g_thtrCmdEGRS.name = p;
        g_thtrCmdQLEN.context = v;
        g_thtrCmdQLEN.code = 0x514c454e;
        g_thtrCmdQLEN.name = p;
        g_thtrCmdPENT.context = v;
        g_thtrCmdPENT.code = 0x50454e54;
        g_thtrCmdPENT.name = p;
        g_thtrCmdPLVT.context = v;
        g_thtrCmdPLVT.code = 0x504c5654;
        g_thtrCmdPLVT.name = p;
        g_thtrCmdRGAM.context = v;
        g_thtrCmdRGAM.code = 0x5247414d;
        g_thtrCmdRGAM.name = p;
        g_thtrCmdPING.context = v;
        g_thtrCmdPING.code = 0x50494e47;
        g_thtrCmdPING.name = p;
        g_thtrCmdHOMG.context = v;
        g_thtrCmdHOMG.code = 0x484f4d47;
        g_thtrCmdHOMG.name = p;
        g_thtrCmdHMRQ.context = v;
        g_thtrCmdHMRQ.code = 0x484d5251;
        g_thtrCmdHMRQ.name = p;
        g_thtrCmdKICK.context = v;
        g_thtrCmdKICK.code = 0x4b49434b;
        g_thtrCmdKICK.name = p;
        g_thtrCmdGREM.context = v;
        g_thtrCmdGREM.code = 0x4752454d;
        g_thtrCmdGREM.name = p;
        g_thtrCmdKGAM.context = v;
        g_thtrCmdKGAM.code = 0x4b47414d;
        g_thtrCmdKGAM.name = p;
        g_thtrCmdABUS.context = v;
        g_thtrCmdABUS.code = 0x41425553;
        g_thtrCmdABUS.name = p;
        g_thtrCmdDISC.context = v;
        g_thtrCmdDISC.code = 0x44495343;
        g_thtrCmdDISC.name = p;
        g_thtrCmdRESV.context = v;
        g_thtrCmdRESV.code = 0x52455356;
        g_thtrCmdRESV.name = p;
        g_thtrCmdKEEP.context = v;
        g_thtrCmdKEEP.code = 0x4b454550;
        g_thtrCmdKEEP.name = p;
        g_thtrCmdHGAM.context = v;
        g_thtrCmdHGAM.code = 0x4847414d;
        g_thtrCmdHGAM.name = p;
        g_thtrCmdGRST.context = v;
        g_thtrCmdGRST.code = 0x47525354;
        g_thtrCmdGRST.name = p;
        g_thtrCmdRCLM.context = v;
        g_thtrCmdRCLM.code = 0x52434c4d;
        g_thtrCmdRCLM.name = p;
        g_thtrCmdPCNT.context = v;
        g_thtrCmdPCNT.code = 0x50434e54;
        g_thtrCmdPCNT.name = p;
        g_thtrCmdHLST.context = v;
        g_thtrCmdHLST.code = 0x484c5354;
        g_thtrCmdHLST.name = p;
        g_thtrCmdHACK.context = v;
        g_thtrCmdHACK.code = 0x4841434b;
        g_thtrCmdHACK.name = p;
        g_thtrCmdHXFR.context = v;
        g_thtrCmdHXFR.code = 0x48584652;
        g_thtrCmdHXFR.name = p;
        g_thtrCmdHTSN.context = v;
        g_thtrCmdHTSN.code = 0x4854534e;
        g_thtrCmdHTSN.name = p;
        g_thtrCmdHTRS.context = v;
        g_thtrCmdHTRS.code = 0x48545253;
        g_thtrCmdHTRS.name = p;
        g_thtrCmdHTFN.context = v;
        g_thtrCmdHTFN.code = 0x4854464e;
        g_thtrCmdHTFN.name = p;
        g_thtrCmdRSRQ.context = v;
        g_thtrCmdRSRQ.code = 0x52535251;
        g_thtrCmdRSRQ.name = p;
        g_thtrCmdRSCL.context = v;
        g_thtrCmdRSCL.code = 0x5253434c;
        g_thtrCmdRSCL.name = p;
        g_thtrCmdQENT.context = v;
        g_thtrCmdQENT.code = 0x51454e54;
        g_thtrCmdQENT.name = p;
        g_thtrCmdQLVT.context = v;
        g_thtrCmdQLVT.code = 0x514c5654;
        g_thtrCmdQLVT.name = p;
        g_thtrCmdDQEG.context = v;
        g_thtrCmdDQEG.code = 0x44514547;
        g_thtrCmdDQEG.name = p;
        g_thtrCmdQKCK.context = v;
        g_thtrCmdQKCK.code = 0x514b434b;
        g_thtrCmdQKCK.name = p;
        g_thtrCmdUQUE.context = v;
        g_thtrCmdUQUE.code = 0x55515545;
        g_thtrCmdUQUE.name = p;
        g_theaterCommandsInitialized = 1;
    }
}

namespace Fesl
{
// FUNCTION: 0x00423D00 Fesl::CriticalSection::`scalar deleting destructor'
CriticalSection::~CriticalSection()
{
    DirtySDK::NetCritKill(crit);
    crit = 0;
}

CriticalSection::CriticalSection(DirtySDK::NetCrit *c, const char *name) : crit(c)
{
    DirtySDK::NetCritInit(crit, name);
}

GlobalCriticalSection::GlobalCriticalSection() : CriticalSection(&g_plasmaGlobalCrit, "PlasmaGlobalCrit")
{
}

// FUNCTION: 0x00423D40
void TitleInfoImpl::SetClientVersion(const char *text)
{
    char *dst = clientVersion;
    if (!text)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x10);
}

// FUNCTION: 0x00423D60
void TitleInfoImpl::SetSKU(const char *s)
{
    char *dst = sku;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423D80
void TitleInfoImpl::SetPS3TitleId(const char *value)
{
    char *destination = ps3TitleId;
    if (value == 0)
    {
        *destination = 0;
        return;
    }
    strncpy(destination, value, 0x10);
}

} // namespace Fesl

// FUNCTION: 0x00423DA0
const char *Fesl::TitleInfoImpl::GetPS3CommunicationId() const
{
    return ps3CommunicationId;
}

namespace Fesl
{
// FUNCTION: 0x00423DB0
void TitleInfoImpl::SetPS3CommunicationId(const char *s)
{
    char *dst = ps3CommunicationId;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x0a);
}

// FUNCTION: 0x00423DD0
void TitleInfoImpl::SetPS3SPID(const char *s)
{
    char *dst = ps3Spid;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 8);
}

// FUNCTION: 0x00423E00
void TitleInfoImpl::SetUnk38(const char *s)
{
    char *dst = unk38;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423E20
void TitleInfoImpl::SetXb360MultiSessionsCheck(bool value)
{
    xb360MultiSessionsCheck = value;
}

// FUNCTION: 0x00423E30
bool TitleInfoImpl::GetXb360MultiSessionsCheck() const
{
    return xb360MultiSessionsCheck;
}

// The same body as TitleInfoImpl::SetSKU, folded with it at 0x00423D60.
void ServerInfoImpl::SetClientString(const char *value)
{
    char *dst = clientString;
    if (value == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, value, 0x20);
}

// FUNCTION: 0x00423E40
int ServerInfoImpl::GetEnvironment() const
{
    return environment;
}

// FUNCTION: 0x00423E50
void ServerInfoImpl::SetUnk30(const char *s)
{
    char *dst = clientType;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

} // namespace Fesl

// FUNCTION: 0x00423E80 Fesl::ServerInfo::`scalar deleting destructor'
Fesl::ServerInfo::~ServerInfo()
{
}
inline Fesl::ServerInfo::ServerInfo()
{
}
inline Fesl::ServerInfoImpl::ServerInfoImpl()
{
}

// FUNCTION: 0x00423EA0
bool Fesl::FrameworkParametersImpl::vf10() const
{
    return ps3AutoRegisterSysutilCallback;
}

// FUNCTION: 0x00423EB0
void Fesl::FrameworkParametersImpl::SetNpIdLookupLimits(int maxLookups, int threadPriority)
{
    maxActiveNpIdLookups = maxLookups;
    npIdLookupThreadPriority = threadPriority;
}

extern const char *DAT_00BF1088;

namespace Fesl
{
// FUNCTION: 0x00423F30
void AssociationManagerParametersImpl::FUN_00423F30(unsigned bit, bool enabled)
{
    if (bit < 0x20)
    {
        if (enabled)
            flags04 |= 1 << bit;
        else
            flags04 &= ~(1 << bit);
    }
}

// FUNCTION: 0x00423F60
bool AssociationManagerParametersImpl::FUN_00423F60(unsigned bit)
{
    return (1 << (bit & 0x1f) & flags04) != 0;
}

// FUNCTION: 0x00423F80
AssociationManagerParametersImpl *AssociationManagerParametersImpl::FUN_00423F80(unsigned bit, bool enabled)
{
    if (bit < 0x20)
    {
        unsigned mask = 1 << bit;
        if (enabled)
            flags08 |= mask;
        else
            flags08 &= ~mask;
    }
    return this;
}

// FUNCTION: 0x00423FB0
bool AssociationManagerParametersImpl::FUN_00423FB0(int bit) const
{
    return (1 << (bit & 0x1f) & flags08) != 0;
}

} // namespace Fesl

// FUNCTION: 0x00423FD0
bool Fesl::GameManagerParametersImpl::IsUnsafeGamePacketDeliveryEnabled() const
{
    return (flags & 1) != 0;
}

// FUNCTION: 0x00423FE0
bool Fesl::GameManagerParametersImpl::IsTunnelingDisabled() const
{
    return ((flags >> 1) & 1) != 0;
}

// FUNCTION: 0x00423FF0
bool Fesl::GameManagerParametersImpl::IsUnsecureChannelEnabled() const
{
    return ((flags >> 2) & 1) != 0;
}

// FUNCTION: 0x00424000
void Fesl::GameManagerParametersImpl::SetGameListenPort(unsigned short value)
{
    gameListenPort = value;
}

// FUNCTION: 0x00424020
void Fesl::GameManagerParametersImpl::SetLanBroadcastPort(unsigned short value)
{
    lanBroadcastPort = value;
}

// FUNCTION: 0x00424040
int Fesl::GameManagerParametersImpl::GetDemanglerType() const
{
    return demanglerType;
}

// FUNCTION: 0x00424050
void Fesl::GameManagerParametersImpl::SetUnk4C(int value)
{
    param4C = value;
}

// FUNCTION: 0x00424070
void Fesl::GameManagerParametersImpl::SetUnk50(float value)
{
    param50 = value;
}

// FUNCTION: 0x00424080
float Fesl::GameManagerParametersImpl::GetUnk50() const
{
    return param50;
}

// FUNCTION: 0x004240A0 Fesl::GameManagerParameters::`scalar deleting destructor'
Fesl::GameManagerParameters::~GameManagerParameters()
{
}
inline Fesl::GameManagerParameters::GameManagerParameters()
{
}
inline Fesl::GameManagerParametersImpl::GameManagerParametersImpl()
{
}

namespace Fesl
{
// FUNCTION: 0x004240C0 Fesl::ClubManagerParametersImpl::`scalar deleting destructor'
inline ClubManagerParametersImpl::ClubManagerParametersImpl()
{
}

// FUNCTION: 0x004240E0
void TitleInfoImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  TitleInfo:\n");
    log->Printf(0, "\tclientVersion: \"%s\"\n", clientVersion);
    log->Printf(0, "\tSKU: \"%s\"\n", sku);
    const char *platform;
    switch (platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
        break;
    }
    log->Printf(0, "\tplatformOverride: \"%s\"  (Actual Platform: \"%s\")\n", platform, "PC");
    log->Printf(0, "\t360TitleId: %d (0x%x)\n", xb360TitleId, xb360TitleId);
    log->Printf(0, "\tPS3TitleId: \"%s\"\n", ps3TitleId);
    log->Printf(0, "\tPS3CommunicationId: \"%s\"\n", ps3CommunicationId);
    log->Printf(0, "\tPS3SPID: \"%s\"\n", ps3Spid);
    log->Printf(0, "\tPS3ContentMinimumAge: %d\n", ps3ContentMinimumAge);
    log->Printf(0, "\tXb360MultiSessionsCheck: %s\n", xb360MultiSessionsCheck ? "YES" : "NO");
}

// FUNCTION: 0x004241F0
void ServiceRegistrar::RegisterCoreServices()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(CoreServicesRegistration), 0);
    else
        memory = malloc(sizeof(CoreServicesRegistration));
    FUN_0041F530(memory ? new (memory) CoreServicesRegistration : 0);
}

// FUNCTION: 0x00424260
void ServiceRegistrar::RegisterGameSummaryService()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(GameSummaryServiceRegistration), 0);
    else
        memory = malloc(sizeof(GameSummaryServiceRegistration));
    FUN_0041F530(memory ? new (memory) GameSummaryServiceRegistration : 0);
}

// FUNCTION: 0x004242D0
void ServiceRegistrar::RegisterRankingService()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(RankingServiceRegistration), 0);
    else
        memory = malloc(sizeof(RankingServiceRegistration));
    FUN_0041F530(memory ? new (memory) RankingServiceRegistration : 0);
}

// FUNCTION: 0x00424340
void ServiceRegistrar::RegisterAchievementManager()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(AchievementManagerRegistration), 0);
    else
        memory = malloc(sizeof(AchievementManagerRegistration));
    FUN_0041F4A0(memory ? new (memory) AchievementManagerRegistration : 0);
}

// FUNCTION: 0x004243B0
void ServiceRegistrar::RegisterTelemetryManager()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(TelemetryManagerRegistration), 0);
    else
        memory = malloc(sizeof(TelemetryManagerRegistration));
    FUN_0041F4A0(memory ? new (memory) TelemetryManagerRegistration : 0);
}

// FUNCTION: 0x00424420
TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

// FUNCTION: 0x00424460
TxnPacket::TxnPacket(char *buffer, int size)
{
    data = buffer;
    capacity = size;
    length = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 1;
    ownsChunks = false;
}

// FUNCTION: 0x004244C0
inline TxnPacket::~TxnPacket()
{
    Reset();
}

// FUNCTION: 0x004244D0
int TxnPacket::Reserve(unsigned size, const char *key)
{
    if (!chunkCount)
    {
        unsigned initialSize = GetFragmentationSize();
        if (size > initialSize)
            initialSize *= size / initialSize + 1;
        FUN_0041FA90(initialSize);
    }
    else
    {
        Delete(key);
    }
    return 0;
}

void EmitTxnPacketComdats(char *buffer, int size);

// FUNCTION: 0x00424530
char *TxnPacket::FormatDebugString(char *output, unsigned size)
{
    if (first != 0)
    {
        if (output == 0 || size < length)
            return 0;
        {
            Chunk *chunk = first;
            do
            {
                Chunk *next = chunk->next;
                FUN_00420510(chunk->used, chunk->Data(), output);
                chunk = next;
            } while (chunk != 0);
            return output;
        }
    }
    return 0;
}

// FUNCTION: 0x00424580
void TxnPacket::SetNumber(const char *key, int value)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetNumber(data, capacity, key, value);
        if (result < 0)
        {
            status = -100;
            return;
        }
        length = result;
        return;
    }

    Reserve(4, key);
    int result = DirtySDK::TagFieldSetNumber(data, last->size, key, value);
    if (result < 0)
    {
        FUN_0041FA20(GetFragmentationSize());
        result = DirtySDK::TagFieldSetNumber(data, last->size, key, value);
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x00424630
__int64 TxnPacket::GetNumber64(const char *key, __int64 fallback)
{
    __int64 result = fallback;
    char storage[64];
    const char *value = Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, storage, 64, "");
        sscanf(storage, "%I64d", &result);
    }
    return result;
}

// FUNCTION: 0x00424690
void TxnPacket::SetString(const char *key, const char *value)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetString(data, capacity, key, value);
        if (result < 0)
            status = -100;
        else
            length = result;
        return;
    }
    if (!key)
    {
        status = 21;
        return;
    }

    unsigned size = value ? strlen(value) : strlen(key) + 32;
    int offset = Reserve(size, key);
    int result = DirtySDK::TagFieldSetString(data, last->size, key, value ? value : "");
    if (result < 0)
    {
        unsigned growth = FUN_0041F9C0(offset, size);
        do
        {
            FUN_0041FA20(growth);
            result = DirtySDK::TagFieldSetString(data, last->size, key, value ? value : "");
            if (result >= 0)
                break;
            FUN_0041FB30();
            growth += GetFragmentationSize();
        } while (true);
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x004247C0
void TxnPacket::SetBinary(const char *key, const unsigned char *bytes, int count)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
        if (result < 0)
        {
            status = -100;
            return;
        }
        length = result;
        return;
    }

    unsigned size = strlen(key) + count + 32;
    int offset = Reserve(size, key);
    int result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
    if (result < 0)
    {
        unsigned growth = FUN_0041F9C0(offset, size);
        while (result < 0)
        {
            FUN_0041FA20(growth);
            result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
            if (result < 0)
            {
                FUN_0041FB30();
                growth += GetFragmentationSize();
            }
        }
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x004248C0
void TxnPacket::FUN_004248C0(const char *key, const char *value, int size)
{
    if (!first && chunkCount)
    {
        int written = FUN_00420170(data, capacity, key, value, size);
        if (written < 0)
        {
            status = -100;
            return;
        }
        length = written;
        return;
    }

    unsigned needed = strlen(key) + size + 32;
    int offset = Reserve(needed, key);
    int written = FUN_00420170(data, capacity, key, value, size);
    if (written < 0)
    {
        needed = FUN_0041F9C0(offset, needed);
        while (written < 0)
        {
            FUN_0041FA20(needed);
            written = FUN_00420170(data, capacity, key, value, size);
            if (written < 0)
            {
                FUN_0041FB30();
                needed += GetFragmentationSize();
            }
        }
    }
    length += written;
    last->used += written;
}

// FUNCTION: 0x004249C0
void TxnPacket::SetBinaryField(const char *key, const unsigned char *value, unsigned size)
{
    unsigned encodedSize = ((size + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned capacity = encodedSize + 1;
    char *encoded = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(capacity, 2));
    if (!encoded)
    {
        DAT_00C1D9E8->Printf(reinterpret_cast<unsigned>(encoded), "--- out of memory\n");
        return;
    }
    DirtySDK::Base64Encode(size, value, encoded);
    FUN_004248C0(key, encoded, capacity);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(encoded, 2);
}

} // namespace Fesl

// FUNCTION: 0x00424A80
TransactorImpl::Slot *TransactorImpl::FUN_00424A80(const char *name)
{
    if (!strcmp(name, DAT_00BF17C8.qualifier))
        return FUN_004209A0(&DAT_00BF17C8);
    if (!strcmp(name, DAT_00BF172C.qualifier))
        return FUN_004209A0(&DAT_00BF172C);
    if (!strcmp(name, DAT_00BF1738.qualifier))
        return FUN_004209A0(&DAT_00BF1738);
    if (!strcmp(name, DAT_00BF1744.qualifier))
        return FUN_004209A0(&DAT_00BF1744);
    return 0;
}

// Dispatches a transaction to its registered handler.
// FUNCTION: 0x00424B90
bool TransactorImpl::FUN_00424B90(Fesl::TxnPacket *fields)
{
    Fesl::TxnService *service = transactionTransport->vf14(owner, fields);
    if (!service)
    {
        char txn[32] = {0};
        const char *field = fields->Find("TXN");
        if (field)
            DirtySDK::TagFieldGetString(field, txn, 32, "");
        else
            txn[0] = 0;
        DAT_00C1D9E8->Printf(0, "Received serviceless TXN: %s\n", txn);
        return false;
    }
    Fesl::HandlerKey *command = reinterpret_cast<Fesl::HandlerKey *>(service->vf04(fields));
    if (command)
    {
        Slot *slot;
        if (command->Matches(Fesl::g_chunkCmdGetNextChunk))
        {
            char chunkTxn[32] = {0};
            fields->GetString("chunkTxn", chunkTxn, 32);
            slot = FUN_00424A80(chunkTxn);
        }
        else
            slot = FUN_004209A0(command);
        if (slot)
        {
            ++dispatchDepth;
            slot->callback.Invoke(fields, slot->context);
            --dispatchDepth;
            return true;
        }
    }
    return false;
}

// Accumulates decoded data and forwards a completed message.
// FUNCTION: 0x00424CE0
bool TransactorImpl::FUN_00424CE0(Fesl::TxnPacket *msg, Fesl::PendingTransaction *req)
{
    Fesl::TransactionPayload *b = req->block;
    if (!b)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *p = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TransactionPayload), 0)
                               : malloc(sizeof(Fesl::TransactionPayload));
        b = p ? new (p) Fesl::TransactionPayload : 0;
        req->block = b;
        b->expectedSize = transactionTransport->vf24(msg);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        b->data = DAT_00C1D9E0->vf07_Allocate(b->expectedSize + 4, 1);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned capacity = msg->capacity;
    char *text = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(capacity, 0));
    volatile unsigned &capRef = msg->capacity;
    capacity = capRef;
    const char *field = msg->Find("data");
    if (field)
        DirtySDK::TagFieldGetString(field, text, capacity, "");
    else
        *text = 0;
    unsigned len = strlen(text);
    DirtySDK::Base64Decode(len, text, static_cast<char *>(b->data) + b->size);
    b->size += (len >> 2) * 3;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(text, 0);
    if (b->size < static_cast<unsigned>(b->expectedSize))
        return false;
    Fesl::FeslAriesPacket result(msg->messageType, msg->flags & 0xdfffffff);
    result.payload = static_cast<const char *>(b->data);
    result.size = b->expectedSize;
    result.fields.address = msg->value.address;
    result.fields.port = msg->value.port;
    OnPacket(&result);
    return true;
}

// FUNCTION: 0x00424EC0
void TransactorImpl::SendRaw(Fesl::TxnPacket *request, void(__cdecl *callback)(void *, FeslHandler *), void *context,
                             unsigned timeout)
{
    Fesl::MemberCallback cb(0, 0, &callback, sizeof(callback));
    SendWithCallback(request, cb, context, timeout);
}

// FUNCTION: 0x00424F10
int TransactorImpl::FUN_00424F10(const Fesl::TxnPacket &other)
{
    unsigned length = strlen(other.GetData()) + 1;
    Fesl::TxnPacket *copy = static_cast<Fesl::TxnPacket *>(list.Append(length + sizeof(Fesl::TxnPacket)));
    *copy = other;
    char *text = reinterpret_cast<char *>(copy + 1);
    copy->Reset();
    copy->data = text;
    copy->chunkCount = 1;
    strncpy(text, other.GetData(), length);
    return 0;
}

// Registers a plain callback for a legacy command through virtual slot 6.
// FUNCTION: 0x00424F80
void TransactorImpl::RegisterCommandHandler(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                                            void *context)
{
    Fesl::MemberCallback descriptor(0, 0, &callback, sizeof(callback));
    RegisterHandler(reinterpret_cast<Fesl::HandlerKey *>(const_cast<Fesl::LegacyCommand *>(command)),
                    descriptor.rawWords, reinterpret_cast<int>(context));
}

// FUNCTION: 0x00424FC0
void TransactorImpl::RegisterHandler(Fesl::HandlerKey *key, const int *data, int value)
{
    Slot *slot = FUN_004209A0(key);
    if (!slot)
        slot = FUN_00420960();
    slot->key = *key;
    memcpy(&slot->callback, data, sizeof(slot->callback));
    slot->context = value;
}

// Returns the pending transaction with the given id, or null.
// FUNCTION: 0x00425020
Fesl::PendingTransaction *TransactorImpl::FUN_00425020(int id)
{
    unsigned count = transactions.size();
    unsigned i = 0;
    if (count != 0)
    {
        Fesl::PendingTransaction *p = transactions.begin();
        do
        {
            if (p->id == id)
                return p;
            ++i;
            ++p;
        } while (i < count);
    }
    return 0;
}

// Clears a transaction record and releases its block.
// FUNCTION: 0x00425060
void TransactorImpl::FUN_00425060(Fesl::PendingTransaction *transaction)
{
    if (transaction->id == activeTransaction)
        activeTransaction = 0;
    if (transaction->block)
        delete transaction->block;
    transaction->state = 0;
    transaction->id = 0;
    transaction->response = 0;
    transaction->context = 0;
    transaction->timeout = 0;
    transaction->block = 0;
    transaction->payloadSize = 0;
    transaction->callback.Clear();
    transaction->statusCallback.Clear();
    transaction->debugError = 0;
}

// Processes debug error overrides for pending transactions.
// FUNCTION: 0x004250D0
void TransactorImpl::FUN_004250D0()
{
    unsigned n = transactions.size();
    for (unsigned i = 0; i < n; ++i)
    {
        if (submittedTransactionCount <= 0)
            break;
        Fesl::PendingTransaction *p = &transactions[i];
        if (p->state && p->debugError && p->debugError != -102)
        {
            --submittedTransactionCount;
            if (p->response)
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                p->response->SetStatus(p->debugError);
                p->state = 2;
                return;
            }
            if (p->callback.dispatch ? 1 : (int)p->callback.storage.words[0])
            {
                char buffer[256];
                Fesl::TxnPacket fields(buffer, 256);
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                transactionTransport->vf04(&fields, p->id);
                fields.SetStatus(p->debugError);
                p->Invoke(&fields);
            }
            else
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- ignoring debug error override, err=%i\n", p->id, p->debugError);
            }
            FUN_00425060(p);
        }
    }
}

// FUNCTION: 0x00425230
void Fesl::FeslTransactionTransport::vf04(Fesl::TxnPacket *fields, int value)
{
    fields->SetUnk24(value);
}

// FUNCTION: 0x00425240
int Fesl::FeslTransactionTransport::vf08(Fesl::TxnPacket *fields)
{
    return static_cast<int>(fields->GetFlags() & 0x00ffffff);
}

// FUNCTION: 0x00425250
int Fesl::FeslTransactionTransport::vf0C(const Fesl::TxnPacket *fields)
{
    const char *value = const_cast<Fesl::TxnPacket *>(fields)->Find(Fesl::g_errorCodeKey);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00425280
bool Fesl::FeslTransactionTransport::vf10(Fesl::TxnPacket *fields, char *out, int size)
{
    const char *value = fields->Find(PTR_s_localizedMessage_00bf1488);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x004252C0
Fesl::TxnService *Fesl::FeslTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *fields)
{
    switch (fields->GetMessageType())
    {
    case 0x61636869:
        return static_cast<Fesl::TxnService *>(hub->services[1]);
    case 0x61636374:
        return static_cast<Fesl::TxnService *>(hub->services[0]);
    case 0x6173736f:
        return static_cast<Fesl::TxnService *>(hub->services[2]);
    case 0x626c6f62:
        return static_cast<Fesl::TxnService *>(hub->services[3]);
    case 0x63686e6b:
        return static_cast<Fesl::TxnService *>(hub->services[4]);
    case 0x636c7562:
        return static_cast<Fesl::TxnService *>(hub->services[5]);
    case 0x6664626b:
        return static_cast<Fesl::TxnService *>(hub->services[8]);
    case 0x66696c74:
        return static_cast<Fesl::TxnService *>(hub->services[15]);
    case 0x66706c61:
        return static_cast<Fesl::TxnService *>(hub->services[9]);
    case 0x66737973:
        return static_cast<Fesl::TxnService *>(hub->services[6]);
    case 0x6773756d:
        return static_cast<Fesl::TxnService *>(hub->services[10]);
    case 0x706e6f77:
        return static_cast<Fesl::TxnService *>(hub->services[13]);
    case 0x70726573:
        return static_cast<Fesl::TxnService *>(hub->services[14]);
    case 0x72616e6b:
        return static_cast<Fesl::TxnService *>(hub->services[16]);
    case 0x72656370:
        return static_cast<Fesl::TxnService *>(hub->services[17]);
    case 0x786d7367:
        return static_cast<Fesl::TxnService *>(hub->services[7]);
    default:
        return 0;
    }
}

// FUNCTION: 0x00425420
unsigned Fesl::FeslTransactionTransport::vf18(const Fesl::TxnPacket *fields, char flagA, char flagB)
{
    unsigned int v = (fields->GetUnk24() & 0xffffff) | 0x80000000;
    if (flagB != 0)
    {
        v |= 0x30000000;
    }
    if (flagA != 0)
    {
        v |= 0x40000000;
    }
    return v;
}

// FUNCTION: 0x00425450
bool Fesl::FeslTransactionTransport::vf20(const Fesl::TxnPacket *packet)
{
    return (packet->GetFlags() >> 29 & 1) != 0;
}

// FUNCTION: 0x00425460
int Fesl::FeslTransactionTransport::vf24(Fesl::TxnPacket *packet)
{
    const char *value = packet->Find(DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00425490
bool Fesl::FeslTransactionTransport::vf28(const Fesl::TxnPacket *fields)
{
    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned length = fields->GetLength();
    return parameters->GetPacketFragmentationSize() < length;
}

// FUNCTION: 0x004254C0
void Fesl::TheaterTransactionTransport::vf04(Fesl::TxnPacket *packet, int value)
{
    packet->SetNumber(DAT_00BF1490, value);
}

// FUNCTION: 0x004254E0
void Fesl::TheaterTransactionTransportV2::vf04(Fesl::TxnPacket *packet, int value)
{
    packet->SetNumber(DAT_00BF1494, value);
}

// ============================================================================
// FESL Core .bss (0x00C1D9BC..0x00C1DA18) in exact GOG ascending order
// ============================================================================
DirtySDK::NetCrit g_plasmaGlobalCrit = {0};
Fesl::AllocatorImpl *DAT_00C1D9E0 = 0;
ServiceHubImpl *DAT_00C1D9E4 = 0;
Fesl::Debug *DAT_00C1D9E8 = 0;
namespace Fesl
{
char g_acctCommandsInitialized = 0;
char g_achiCommandsInitialized = 0;
} // namespace Fesl
namespace
{
bool s_assoCommandsInitialized = false;
bool s_blobCommandsInitialized = false;
} // namespace
namespace Fesl
{
unsigned char g_chunkCommandsInitialized = 0;
} // namespace Fesl
namespace
{
bool s_clubCommandsInitialized = false;
} // namespace
namespace Fesl
{
bool g_fsysCommandsInitialized = false;
} // namespace Fesl
namespace
{
bool s_xmsgCommandsInitialized = false;
bool s_fdbkCommandsInitialized = false;
bool s_fplaCommandsInitialized = false;
} // namespace
namespace Fesl
{
unsigned char g_gsumCommandsInitialized = 0;
} // namespace Fesl
namespace
{
bool s_httpgetCommandsInitialized = false;
} // namespace
bool DAT_00C1D9FC = false;
bool DAT_00C1D9FD = false;
bool DAT_00C1D9FE = false;
namespace
{
bool s_pnowCommandsInitialized = false;
bool s_presCommandsInitialized = false;
bool s_fltrCommandsInitialized = false;
} // namespace
namespace Fesl
{
char g_rankCommandsInitialized = 0;
} // namespace Fesl
namespace
{
bool s_recpCommandsInitialized = false;
} // namespace
namespace Fesl
{
unsigned char g_theaterCommandsInitialized = 0;
} // namespace Fesl
Fesl::TitleParametersImpl *DAT_00C1DA08 = 0;
int DAT_00C1DA0C = 0;
eastl::uint32_t_may_alias eastl::gEmptyString = 0;

// ============================================================================
// FESL Core .data (0x00BF1004..0x00BF1DEC) in exact GOG ascending order
// ============================================================================
namespace
{
struct FeslClubFieldDesc
{
    const char *name;
    int id;
};

// Forward declarations of internal unreferenced service legacy commands
extern Fesl::LegacyCommand s_assoCmd0;
extern Fesl::LegacyCommand s_assoCmd1;
extern Fesl::LegacyCommand s_assoCmd2;
extern Fesl::LegacyCommand s_assoCmd3;
extern Fesl::LegacyCommand s_assoCmd4;

extern Fesl::LegacyCommand s_blobCmd0;
extern Fesl::LegacyCommand s_blobCmd1;
extern Fesl::LegacyCommand s_blobCmd2;
extern Fesl::LegacyCommand s_blobCmd3;
extern Fesl::LegacyCommand s_blobCmd4;
extern Fesl::LegacyCommand s_blobCmd5;
extern Fesl::LegacyCommand s_blobCmd6;
extern Fesl::LegacyCommand s_blobCmd10;

extern Fesl::LegacyCommand s_clubCmd0;
extern Fesl::LegacyCommand s_clubCmd1;
extern Fesl::LegacyCommand s_clubCmd2;
extern Fesl::LegacyCommand s_clubCmd3;
extern Fesl::LegacyCommand s_clubCmd4;
extern Fesl::LegacyCommand s_clubCmd5;
extern Fesl::LegacyCommand s_clubCmd6;
extern Fesl::LegacyCommand s_clubCmd8;
extern Fesl::LegacyCommand s_clubCmd9;
extern Fesl::LegacyCommand s_clubCmd10;
extern Fesl::LegacyCommand s_clubCmd11;
extern Fesl::LegacyCommand s_clubCmd12;
extern Fesl::LegacyCommand s_clubCmd13;
extern Fesl::LegacyCommand s_clubCmd14;
extern Fesl::LegacyCommand s_clubCmd15;
extern Fesl::LegacyCommand s_clubCmd16;

extern Fesl::LegacyCommand s_xmsgCmd0;
extern Fesl::LegacyCommand s_xmsgCmd1;
extern Fesl::LegacyCommand s_xmsgCmd2;
extern Fesl::LegacyCommand s_xmsgCmd3;
extern Fesl::LegacyCommand s_xmsgCmd4;
extern Fesl::LegacyCommand s_xmsgCmd5;
extern Fesl::LegacyCommand s_xmsgCmd6;
extern Fesl::LegacyCommand s_xmsgCmd7;

extern Fesl::LegacyCommand s_fdbkCmd0;
extern Fesl::LegacyCommand s_fdbkCmd1;

extern Fesl::LegacyCommand s_httpgetCmd0;
extern Fesl::LegacyCommand s_httpgetCmd1;
extern Fesl::LegacyCommand s_httpgetCmd2;
extern Fesl::LegacyCommand s_httpgetCmd3;

extern Fesl::LegacyCommand s_pnowCmd0;
extern Fesl::LegacyCommand s_pnowCmd1;
extern Fesl::LegacyCommand s_pnowCmd2;
extern Fesl::LegacyCommand s_pnowCmd3;
extern Fesl::LegacyCommand s_pnowCmd4;

extern Fesl::LegacyCommand s_presCmd0;
extern Fesl::LegacyCommand s_presCmd1;
extern Fesl::LegacyCommand s_presCmd2;
extern Fesl::LegacyCommand s_presCmd3;

extern Fesl::LegacyCommand s_fltrCmd0;
extern Fesl::LegacyCommand s_fltrCmd1;

extern Fesl::LegacyCommand s_recpCmd0;
extern Fesl::LegacyCommand s_recpCmd1;
extern Fesl::LegacyCommand s_recpCmd2;
extern Fesl::LegacyCommand s_recpCmd3;
extern Fesl::LegacyCommand s_recpCmd4;
extern Fesl::LegacyCommand s_recpCmd5;
extern Fesl::LegacyCommand s_recpCmd6;
} // namespace

// --- Pass 1: Service domains, command pointer tables, and scalar constants (0x00BF1004..0x00BF14A3) ---

namespace Fesl
{
const char *g_acctDomain = "acct";

LegacyCommand *g_acctCommandTable[] = {
    &g_acctCmdNuLogin,
    &g_acctCmdNuAddAccount,
    &g_acctCmdNuAddPersona,
    &g_acctCmdNuDisablePersona,
    &g_acctCmdGetCountryList,
    &g_acctCmdNuGetTos,
    &g_acctCmdNuCreateEncryptedToken,
    &g_acctCmdNuSuggestPersonas,
    &g_acctCmdNuLoginPersona,
    &g_acctCmdNuUpdatePassword,
    &g_acctCmdNuGetAccount,
    &g_acctCmdNuGetAccountByNuid,
    &g_acctCmdNuGetAccountByPS3Ticket,
    &g_acctCmdNuGetPersonas,
    &g_acctCmdNuUpdateAccount,
    &g_acctCmdGameSpyPreAuth,
    &g_acctCmdNuXBL360Login,
    &g_acctCmdNuXBL360AddAccount,
    &g_acctCmdNuPS3Login,
    &g_acctCmdNuPS3AddAccount,
    &g_acctCmdTransactionException,
    &g_acctCmdNuLookupUserInfo,
    &g_acctCmdNuSearchOwners,
    &g_acctCmdGetTelemetryToken,
    &g_acctCmdNuGetEntitlements,
    &g_acctCmdNuGetEntitlementCount,
    &g_acctCmdNuEntitleGame,
    &g_acctCmdNuEntitleUser,
    &g_acctCmdGetLockerURL,
    0,
};

const char *g_achiDomain = "achi";
} // namespace Fesl

const char *DAT_00BF1084 = "NULL";
const char *DAT_00BF1088 = "gclient";

namespace
{
const char *s_csrDomain = "csr";
const char *s_achiGsumDomain = "gsum";
} // namespace

namespace Fesl
{
LegacyCommand *g_achiCommandTable[] = {
    &g_achiCmdGetOwnerAchievements,
    &g_achiCmdGetOwnerAchievementsByGroup,
    &g_achiCmdGetAchievementDefinitions,
    &g_achiCmdGetAchievementDefinitionsByGroup,
    &g_achiCmdGetAchievementGroupDefinitions,
    &g_achiCmdGetAchievementHistories,
    &g_achiCmdGetAchievementHistoriesByGroup,
    &g_achiCmdSetAchievements,
    &g_achiCmdUnsetAchievements,
    &g_achiCmdSynchAchievements,
    &g_achiCmdEvalAchievements,
    &g_achiCmdEvalAchievementsByGroup,
    &g_achiCmdAchievementStatusChange,
    0,
};
} // namespace Fesl

namespace
{
const char *s_assoDomain = "asso";
Fesl::LegacyCommand *s_assoCommandTable[6] = {
    &s_assoCmd0, &s_assoCmd1, &s_assoCmd2, &s_assoCmd3, &s_assoCmd4, 0,
};

const char *s_blobDomain = "blob";
void *s_blobCommandTable[12] = {
    &s_blobCmd0, &s_blobCmd1,   &s_blobCmd2,   &s_blobCmd3,   &s_blobCmd4,  &s_blobCmd5,
    &s_blobCmd6, &DAT_00BF172C, &DAT_00BF1738, &DAT_00BF1744, &s_blobCmd10, 0,
};
} // namespace

namespace Fesl
{
const char *g_chunkDomain = "chunk";

LegacyCommand *g_chunkCommandTable[] = {
    reinterpret_cast<LegacyCommand *>(&g_chunkCmdGetNextChunk),
    &g_chunkCmdExpireAllChunks,
    0,
};
} // namespace Fesl

namespace
{
const char *s_clubDomain = "club";
void *s_clubCommandTable[18] = {
    &s_clubCmd0,  &s_clubCmd1,   &s_clubCmd2,  &s_clubCmd3,  &s_clubCmd4,  &s_clubCmd5,
    &s_clubCmd6,  &DAT_00BF17C8, &s_clubCmd8,  &s_clubCmd9,  &s_clubCmd10, &s_clubCmd11,
    &s_clubCmd12, &s_clubCmd13,  &s_clubCmd14, &s_clubCmd15, &s_clubCmd16, 0,
};
} // namespace

namespace Fesl
{
const char *g_fsysDomain = "fsys";

LegacyCommand *g_fsysCommandTable[] = {
    &g_fsysCmdHello,
    &g_fsysCmdPing,
    &g_fsysCmdGoodbye,
    &g_fsysCmdSuicide,
    &g_fsysCmdMemCheck,
    &g_fsysCmdGetPingSites,
    0,
};
} // namespace Fesl

namespace
{
unsigned int s_xmsgMaxSize = 0x02000000;
const char *s_xmsgStrInbox = "inbox";
const char *s_xmsgStrOutbox = "outbox";
const char *s_xmsgStrMimeBinary = "application/octet-stream";
const char *s_xmsgStrMimeText = "text/plain";
const char *s_xmsgStrTypeC = "TYPE/C";
const char *s_xmsgStrTypeA = "TYPE/A";
const char *s_xmsgStrInviteFriend = "invite/friend";
const char *s_xmsgStrInviteRespFriend = "inviteResp/friend";
const char *s_xmsgStrInviteGame = "invite/game";
const char *s_xmsgStrInviteRespGame = "inviteResp/game";
const char *s_xmsgStrInviteClub = "invite/club";
const char *s_xmsgStrInviteRespClub = "inviteResp/club";
const char *s_xmsgStrInvitePlaygroup = "invite/playgroup";
const char *s_xmsgStrInviteRespPlaygroup = "inviteResp/playgroup";
const char *s_xmsgDomain = "xmsg";
const char *s_xmsgStrStandard = "standard";
const char *s_xmsgStrDirect = "direct";
const char *s_xmsgStrAll = "all";
const char *s_xmsgStrAllRecipients = "all-recipients";
const char *s_xmsgStrOnLogoff = "on-logoff";

Fesl::LegacyCommand *s_xmsgCommandTable[9] = {
    &s_xmsgCmd0, &s_xmsgCmd1, &s_xmsgCmd2, &s_xmsgCmd3, &s_xmsgCmd4, &s_xmsgCmd5, &s_xmsgCmd6, &s_xmsgCmd7, 0,
};

const char *s_fdbkDomain = "fdbk";
Fesl::LegacyCommand *s_fdbkCommandTable[3] = {
    &s_fdbkCmd0,
    &s_fdbkCmd1,
    0,
};

FeslClubFieldDesc s_feslClubFields[] = {
    {"Club.ClubName", 0},
    {"Club.ClubDesc", 1},
    {"Club.ClubAttrib", 2},
};
} // namespace

// EA FESL locale codes table (GOG .data 0x00BF1238..0x00BF1293, .rdata 0x00AE0CE0..0x00AE0D58).
const char *g_localeCodes[23] = {"en_US", "en_UK", "zh_CN", "zh_TW", "cs", "da", "nl", "fi",
                                 "fr_FR", "de",    "el",    "hu",    "it", "ja", "ko", "no",
                                 "pl",    "pt_PT", "pt_BR", "ru",    "es", "sv", "th"};

namespace Fesl
{
const char *g_fplaDomain = "fpla";
} // namespace Fesl

namespace
{
void *s_fplaCommandTable[4] = {
    &Fesl::g_fplaCmdEnterLocation,
    &Fesl::g_fplaCmdLeaveLocation,
    &Fesl::g_fplaCmdKickFromLocation,
    0,
};
} // namespace

namespace Fesl
{
const char *g_gsumDomain = "gsum";

const char *g_gsumFinishTimeKey = "finishTime";

LegacyCommand *g_gsumCommandTable[] = {
    &g_gsumCmdGetSessionId,
    &g_gsumCmdStartReport,
    &g_gsumCmdAddGameSummary,
    &g_gsumCmdAddTeamInfo,
    &g_gsumCmdAddPlayerInfo,
    &g_gsumCmdAddGameEvents,
    &g_gsumCmdAddGameData,
    &g_gsumCmdAddStats,
    &g_gsumCmdAddAchievements,
    &g_gsumCmdEndReport,
    &g_gsumCmdGetGameHistory,
    &g_gsumCmdGetGameSummary,
    &g_gsumCmdGetPlayerInfo,
    &g_gsumCmdGetTeamInfo,
    &g_gsumCmdGetGameData,
    &g_gsumCmdGetGameEvents,
    &DAT_00BF19E4,
    0,
};
} // namespace Fesl

namespace
{
const char *s_httpgetDomain = "httpget";
Fesl::LegacyCommand *s_httpgetCommandTable[5] = {
    &s_httpgetCmd0, &s_httpgetCmd1, &s_httpgetCmd2, &s_httpgetCmd3, 0,
};

const char *s_pnowDomain = "pnow";
Fesl::LegacyCommand *s_pnowCommandTable[6] = {
    &s_pnowCmd0, &s_pnowCmd1, &s_pnowCmd2, &s_pnowCmd3, &s_pnowCmd4, 0,
};

const char *s_presDomain = "pres";
Fesl::LegacyCommand *s_presCommandTable[5] = {
    &s_presCmd0, &s_presCmd1, &s_presCmd2, &s_presCmd3, 0,
};

const char *s_fltrDomain = "fltr";
Fesl::LegacyCommand *s_fltrCommandTable[3] = {
    &s_fltrCmd0,
    &s_fltrCmd1,
    0,
};
} // namespace

namespace Fesl
{
const char *g_rankDomain = "rank";

LegacyCommand *g_rankCommandTable[] = {
    &g_rankCmdUpdateStats,
    &g_rankCmdGetStats,
    &g_rankCmdGetStatsForOwners,
    &g_rankCmdGetRankedStats,
    &g_rankCmdGetRankedStatsForOwners,
    &g_rankCmdGetTopN,
    &g_rankCmdGetTopNAndMe,
    &g_rankCmdGetTopNAndStats,
    &g_rankCmdGetDateRange,
    &g_rankCmdTransactionException,
    0,
};
} // namespace Fesl

namespace
{
const char *s_recpDomain = "recp";
Fesl::LegacyCommand *s_recpCommandTable[8] = {
    &s_recpCmd0, &s_recpCmd1, &s_recpCmd2, &s_recpCmd3, &s_recpCmd4, &s_recpCmd5, &s_recpCmd6, 0,
};
} // namespace

namespace Fesl
{
const char *g_theaterDomain = "thtr";
} // namespace Fesl

const char *PTR_DAT_00bf13ac = "2";

Fesl::LegacyCommand *PTR_PTR_00bf13b0[] = {
    &DAT_00bf1b70,        &Fesl::g_thtrCmdUSER, &Fesl::g_thtrCmdRLST, &Fesl::g_thtrCmdRDAT,
    &Fesl::g_thtrCmdLLST, &Fesl::g_thtrCmdLDAT, &Fesl::g_thtrCmdGLST, &Fesl::g_thtrCmdGDAT,
    &Fesl::g_thtrCmdGDET, &Fesl::g_thtrCmdPDAT, &Fesl::g_thtrCmdCGAM, &Fesl::g_thtrCmdUGAM,
    &Fesl::g_thtrCmdUGDE, &Fesl::g_thtrCmdUPLA, &Fesl::g_thtrCmdUBRA, &Fesl::g_thtrCmdEGAM,
    &Fesl::g_thtrCmdEGEG, &Fesl::g_thtrCmdECNL, &Fesl::g_thtrCmdEGRQ, &Fesl::g_thtrCmdEGRS,
    &Fesl::g_thtrCmdQLEN, &Fesl::g_thtrCmdPENT, &Fesl::g_thtrCmdPLVT, &Fesl::g_thtrCmdRGAM,
    &Fesl::g_thtrCmdPING, &Fesl::g_thtrCmdHOMG, &Fesl::g_thtrCmdHMRQ, &Fesl::g_thtrCmdKICK,
    &Fesl::g_thtrCmdGREM, &Fesl::g_thtrCmdKGAM, &Fesl::g_thtrCmdABUS, &Fesl::g_thtrCmdDISC,
    &Fesl::g_thtrCmdRESV, &Fesl::g_thtrCmdKEEP, &Fesl::g_thtrCmdHGAM, &Fesl::g_thtrCmdGRST,
    &Fesl::g_thtrCmdRCLM, &Fesl::g_thtrCmdPCNT, &Fesl::g_thtrCmdHLST, &Fesl::g_thtrCmdHACK,
    &Fesl::g_thtrCmdHXFR, &Fesl::g_thtrCmdHTSN, &Fesl::g_thtrCmdHTRS, &Fesl::g_thtrCmdHTFN,
    &Fesl::g_thtrCmdRSRQ, &Fesl::g_thtrCmdRSCL, &Fesl::g_thtrCmdQENT, &Fesl::g_thtrCmdQLVT,
    &Fesl::g_thtrCmdDQEG, &Fesl::g_thtrCmdQKCK, &Fesl::g_thtrCmdUQUE, 0,
};

unsigned short DAT_00BF1480 = 9999;
char DAT_00bf1482 = 10;

namespace Fesl
{
const char *g_errorCodeKey = "errorCode";
} // namespace Fesl

const char *PTR_s_localizedMessage_00bf1488 = "localizedMessage";
const char *DAT_00BF148C = "decodedSize";
const char *DAT_00BF1490 = "TID";
const char *DAT_00BF1494 = "TID";

namespace
{
void (*s_feslAssertHandler)(const char *) = FUN_00421060;
} // namespace

Fesl::FeslHandlerNode *DAT_00BF149C[2] = {0, (Fesl::FeslHandlerNode *)(uintptr_t)-1};

// --- Pass 2: Constructed command records and global singletons (0x00BF14A4..0x00BF1DEB) ---

namespace Fesl
{
LegacyCommand g_acctCmdNuLogin;
LegacyCommand g_acctCmdNuAddAccount;
LegacyCommand g_acctCmdNuAddPersona;
LegacyCommand g_acctCmdNuDisablePersona;
LegacyCommand g_acctCmdGetCountryList;
LegacyCommand g_acctCmdNuGetTos;
LegacyCommand g_acctCmdNuCreateEncryptedToken;
LegacyCommand g_acctCmdNuSuggestPersonas;
LegacyCommand g_acctCmdNuLoginPersona;
LegacyCommand g_acctCmdNuUpdatePassword;
LegacyCommand g_acctCmdNuGetAccount;
LegacyCommand g_acctCmdNuGetAccountByNuid;
LegacyCommand g_acctCmdNuGetAccountByPS3Ticket;
LegacyCommand g_acctCmdNuGetPersonas;
LegacyCommand g_acctCmdNuUpdateAccount;
LegacyCommand g_acctCmdGameSpyPreAuth;
LegacyCommand g_acctCmdNuXBL360Login;
LegacyCommand g_acctCmdNuXBL360AddAccount;
LegacyCommand g_acctCmdNuPS3Login;
LegacyCommand g_acctCmdNuPS3AddAccount;
LegacyCommand g_acctCmdTransactionException;
LegacyCommand g_acctCmdNuLookupUserInfo;
LegacyCommand g_acctCmdNuSearchOwners;
LegacyCommand g_acctCmdGetTelemetryToken;
LegacyCommand g_acctCmdNuGetEntitlements;
LegacyCommand g_acctCmdNuGetEntitlementCount;
LegacyCommand g_acctCmdNuEntitleGame;
LegacyCommand g_acctCmdNuEntitleUser;
LegacyCommand g_acctCmdGetLockerURL;

LegacyCommand g_achiCmdGetOwnerAchievements;
LegacyCommand g_achiCmdGetOwnerAchievementsByGroup;
LegacyCommand g_achiCmdGetAchievementDefinitions;
LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup;
LegacyCommand g_achiCmdGetAchievementGroupDefinitions;
LegacyCommand g_achiCmdGetAchievementHistories;
LegacyCommand g_achiCmdGetAchievementHistoriesByGroup;
LegacyCommand g_achiCmdSetAchievements;
LegacyCommand g_achiCmdUnsetAchievements;
LegacyCommand g_achiCmdSynchAchievements;
LegacyCommand g_achiCmdEvalAchievements;
LegacyCommand g_achiCmdEvalAchievementsByGroup;
LegacyCommand g_achiCmdAchievementStatusChange;
} // namespace Fesl

namespace
{
Fesl::LegacyCommand s_assoCmd0;
Fesl::LegacyCommand s_assoCmd1;
Fesl::LegacyCommand s_assoCmd2;
Fesl::LegacyCommand s_assoCmd3;
Fesl::LegacyCommand s_assoCmd4;

Fesl::LegacyCommand s_blobCmd0;
Fesl::LegacyCommand s_blobCmd1;
Fesl::LegacyCommand s_blobCmd2;
Fesl::LegacyCommand s_blobCmd3;
Fesl::LegacyCommand s_blobCmd4;
Fesl::LegacyCommand s_blobCmd5;
Fesl::LegacyCommand s_blobCmd6;
} // namespace

Fesl::HandlerKey DAT_00BF172C("");
Fesl::HandlerKey DAT_00BF1738("");
Fesl::HandlerKey DAT_00BF1744("");

namespace
{
Fesl::LegacyCommand s_blobCmd10;
} // namespace

namespace Fesl
{
// FUNCTION: 0x00ACE420 Fesl::`dynamic initializer for 'g_chunkCmdGetNextChunk''
HandlerKey g_chunkCmdGetNextChunk(g_chunkDomain, "GetNextChunk");

// FUNCTION: 0x00ACE430 Fesl::`dynamic initializer for 'g_chunkCmdExpireAllChunks''
LegacyCommand g_chunkCmdExpireAllChunks(g_chunkDomain, "ExpireAllChunks");
} // namespace Fesl

namespace
{
Fesl::LegacyCommand s_clubCmd0;
Fesl::LegacyCommand s_clubCmd1;
Fesl::LegacyCommand s_clubCmd2;
Fesl::LegacyCommand s_clubCmd3;
Fesl::LegacyCommand s_clubCmd4;
Fesl::LegacyCommand s_clubCmd5;
Fesl::LegacyCommand s_clubCmd6;
} // namespace

Fesl::HandlerKey DAT_00BF17C8("");

namespace
{
Fesl::LegacyCommand s_clubCmd8;
Fesl::LegacyCommand s_clubCmd9;
Fesl::LegacyCommand s_clubCmd10;
Fesl::LegacyCommand s_clubCmd11;
Fesl::LegacyCommand s_clubCmd12;
Fesl::LegacyCommand s_clubCmd13;
Fesl::LegacyCommand s_clubCmd14;
Fesl::LegacyCommand s_clubCmd15;
Fesl::LegacyCommand s_clubCmd16;
} // namespace

namespace Fesl
{
LegacyCommand g_fsysCmdHello;
LegacyCommand g_fsysCmdPing;
LegacyCommand g_fsysCmdGoodbye;
LegacyCommand g_fsysCmdSuicide;
LegacyCommand g_fsysCmdMemCheck;
LegacyCommand g_fsysCmdGetPingSites;
} // namespace Fesl

namespace
{
Fesl::LegacyCommand s_xmsgCmd0;
Fesl::LegacyCommand s_xmsgCmd1;
Fesl::LegacyCommand s_xmsgCmd2;
Fesl::LegacyCommand s_xmsgCmd3;
Fesl::LegacyCommand s_xmsgCmd4;
Fesl::LegacyCommand s_xmsgCmd5;
Fesl::LegacyCommand s_xmsgCmd6;
Fesl::LegacyCommand s_xmsgCmd7;

Fesl::LegacyCommand s_fdbkCmd0;
Fesl::LegacyCommand s_fdbkCmd1;
} // namespace

namespace Fesl
{
// FUNCTION: 0x00ACE440 Fesl::`dynamic initializer for 'g_fplaCmdEnterLocation''
HandlerKey g_fplaCmdEnterLocation(g_fplaDomain, "EnterLocation");

// FUNCTION: 0x00ACE450 Fesl::`dynamic initializer for 'g_fplaCmdLeaveLocation''
LegacyCommand g_fplaCmdLeaveLocation(g_fplaDomain, "LeaveLocation");

// FUNCTION: 0x00ACE460 Fesl::`dynamic initializer for 'g_fplaCmdKickFromLocation''
LegacyCommand g_fplaCmdKickFromLocation(g_fplaDomain, "KickFromLocation");

LegacyCommand g_gsumCmdGetSessionId;
LegacyCommand g_gsumCmdStartReport;
LegacyCommand g_gsumCmdAddGameSummary;
LegacyCommand g_gsumCmdAddTeamInfo;
LegacyCommand g_gsumCmdAddPlayerInfo;
LegacyCommand g_gsumCmdAddGameEvents;
LegacyCommand g_gsumCmdAddGameData;
LegacyCommand g_gsumCmdAddStats;
LegacyCommand g_gsumCmdAddAchievements;
LegacyCommand g_gsumCmdEndReport;
LegacyCommand g_gsumCmdGetGameHistory;
LegacyCommand g_gsumCmdGetGameSummary;
LegacyCommand g_gsumCmdGetPlayerInfo;
LegacyCommand g_gsumCmdGetTeamInfo;
LegacyCommand g_gsumCmdGetGameData;
LegacyCommand g_gsumCmdGetGameEvents;
} // namespace Fesl

Fesl::LegacyCommand DAT_00BF19E4;

namespace
{
Fesl::LegacyCommand s_httpgetCmd0;
Fesl::LegacyCommand s_httpgetCmd1;
Fesl::LegacyCommand s_httpgetCmd2;
Fesl::LegacyCommand s_httpgetCmd3;

Fesl::LegacyCommand s_pnowCmd0;
Fesl::LegacyCommand s_pnowCmd1;
Fesl::LegacyCommand s_pnowCmd2;
Fesl::LegacyCommand s_pnowCmd3;
Fesl::LegacyCommand s_pnowCmd4;

Fesl::LegacyCommand s_presCmd0;
Fesl::LegacyCommand s_presCmd1;
Fesl::LegacyCommand s_presCmd2;
Fesl::LegacyCommand s_presCmd3;

Fesl::LegacyCommand s_fltrCmd0;
Fesl::LegacyCommand s_fltrCmd1;
} // namespace

namespace Fesl
{
LegacyCommand g_rankCmdUpdateStats;
LegacyCommand g_rankCmdGetStats;
LegacyCommand g_rankCmdGetRankedStats;
LegacyCommand g_rankCmdGetStatsForOwners;
LegacyCommand g_rankCmdGetRankedStatsForOwners;
LegacyCommand g_rankCmdGetTopN;
LegacyCommand g_rankCmdGetTopNAndMe;
LegacyCommand g_rankCmdGetTopNAndStats;
LegacyCommand g_rankCmdGetDateRange;
LegacyCommand g_rankCmdTransactionException;
} // namespace Fesl

namespace
{
Fesl::LegacyCommand s_recpCmd0;
Fesl::LegacyCommand s_recpCmd1;
Fesl::LegacyCommand s_recpCmd2;
Fesl::LegacyCommand s_recpCmd3;
Fesl::LegacyCommand s_recpCmd4;
Fesl::LegacyCommand s_recpCmd5;
Fesl::LegacyCommand s_recpCmd6;
} // namespace

Fesl::LegacyCommand DAT_00bf1b70;

namespace Fesl
{
LegacyCommand g_thtrCmdUSER;
LegacyCommand g_thtrCmdRLST;
LegacyCommand g_thtrCmdRDAT;
LegacyCommand g_thtrCmdLLST;
LegacyCommand g_thtrCmdLDAT;
LegacyCommand g_thtrCmdGLST;
LegacyCommand g_thtrCmdGDAT;
LegacyCommand g_thtrCmdGDET;
LegacyCommand g_thtrCmdPDAT;
LegacyCommand g_thtrCmdCGAM;
LegacyCommand g_thtrCmdUGAM;
LegacyCommand g_thtrCmdUGDE;
LegacyCommand g_thtrCmdUPLA;
LegacyCommand g_thtrCmdUBRA;
LegacyCommand g_thtrCmdEGAM;
LegacyCommand g_thtrCmdEGEG;
LegacyCommand g_thtrCmdECNL;
LegacyCommand g_thtrCmdEGRQ;
LegacyCommand g_thtrCmdEGRS;
LegacyCommand g_thtrCmdQLEN;
LegacyCommand g_thtrCmdPENT;
LegacyCommand g_thtrCmdPLVT;
LegacyCommand g_thtrCmdRGAM;
LegacyCommand g_thtrCmdPING;
LegacyCommand g_thtrCmdHOMG;
LegacyCommand g_thtrCmdHMRQ;
LegacyCommand g_thtrCmdKICK;
LegacyCommand g_thtrCmdGREM;
LegacyCommand g_thtrCmdKGAM;
LegacyCommand g_thtrCmdABUS;
LegacyCommand g_thtrCmdDISC;
LegacyCommand g_thtrCmdRESV;
LegacyCommand g_thtrCmdKEEP;
LegacyCommand g_thtrCmdHGAM;
LegacyCommand g_thtrCmdGRST;
LegacyCommand g_thtrCmdRCLM;
LegacyCommand g_thtrCmdPCNT;
LegacyCommand g_thtrCmdHLST;
LegacyCommand g_thtrCmdHACK;
LegacyCommand g_thtrCmdHXFR;
LegacyCommand g_thtrCmdHTSN;
LegacyCommand g_thtrCmdHTRS;
LegacyCommand g_thtrCmdHTFN;
LegacyCommand g_thtrCmdRSRQ;
LegacyCommand g_thtrCmdRSCL;
LegacyCommand g_thtrCmdQENT;
LegacyCommand g_thtrCmdQLVT;
LegacyCommand g_thtrCmdDQEG;
LegacyCommand g_thtrCmdQKCK;
LegacyCommand g_thtrCmdUQUE;
} // namespace Fesl

// FUNCTION: 0x00ACE470 `dynamic initializer for 'DAT_00BF1DD4''
// FUNCTION: 0x00AD5390 `dynamic atexit destructor for 'DAT_00BF1DD4''
Fesl::GlobalCriticalSection DAT_00BF1DD4;

// FUNCTION: 0x00ACE4A0 `dynamic initializer for 'DAT_00BF1DDC''
// FUNCTION: 0x00AD5360 `dynamic atexit destructor for 'DAT_00BF1DDC''
Fesl::FeslTransactionTransport DAT_00BF1DDC;

// FUNCTION: 0x00ACE4B0 `dynamic initializer for 'DAT_00BF1DE0''
// FUNCTION: 0x00AD5370 `dynamic atexit destructor for 'DAT_00BF1DE0''
Fesl::TheaterTransactionTransport DAT_00BF1DE0;

// FUNCTION: 0x00ACE4C0 `dynamic initializer for 'DAT_00BF1DE4''
// FUNCTION: 0x00AD5380 `dynamic atexit destructor for 'DAT_00BF1DE4''
Fesl::TheaterTransactionTransportV2 DAT_00BF1DE4;

static inline unsigned char MakeLogNewlineDefault()
{
    return 1;
}

unsigned char DAT_00BF1DE8 = MakeLogNewlineDefault();

namespace Fesl
{
// FUNCTION: 0x00425500
UserInfoImpl::UserInfoImpl()
{
    name[0] = 0;
    userId = 0;
    sessionIdLow = 0;
    sessionIdHigh = 0;
    hasExternalId = 0;
    active = false;
    memset(flags, 0, sizeof(flags));
    flagA8 = false;
    sequenceId = DAT_00C1DA0C;
    DAT_00C1DA0C = DAT_00C1DA0C + 1;
}

// FUNCTION: 0x00425560
unsigned __int64 UserInfoImpl::GetUnk88() const
{
    return userId;
}

// FUNCTION: 0x00425570
unsigned __int64 UserInfoImpl::GetUnkB0() const
{
    return externalId;
}

// FUNCTION: 0x00425580
UserInfoImpl::~UserInfoImpl()
{
    name[0] = 0;
    userId = 0;
    sessionIdLow = 0;
    sessionIdHigh = 0;
    hasExternalId = 0;
    active = false;
    memset(flags, 0, sizeof(flags));
    flagA8 = false;
}

// FUNCTION: 0x004255D0
void UserInfoImpl::SetNameAndId(const char *source, int first, int second)
{
    if (!name[0])
    {
        if (!source)
            name[0] = 0;
        else
            strncpy(name, source, 0x80);
    }
    if (!userId)
    {
        unsigned *pair = reinterpret_cast<unsigned *>(&userId);
        pair[0] = first;
        pair[1] = second;
    }
}

// FUNCTION: 0x00425620
void IntrusiveList::ReleaseAll()
{
    Clear();
}

} // namespace Fesl

// FUNCTION: 0x00425630
void eastl::RBTreeErase(FeslTreeNode *node, FeslTreeNode *tree)
{
    FeslTreeNode *&root = tree->mpNodeParent;
    FeslTreeNode *&leftmost = tree->mpNodeLeft;
    FeslTreeNode *&rightmost = tree->mpNodeRight;
    FeslTreeNode *removed = node;
    FeslTreeNode *child = 0;
    FeslTreeNode *parent = 0;

    if (!removed->mpNodeLeft)
    {
        child = removed->mpNodeRight;
    }
    else if (!removed->mpNodeRight)
    {
        child = removed->mpNodeLeft;
    }
    else
    {
        removed = removed->mpNodeRight;
        while (removed->mpNodeLeft)
            removed = removed->mpNodeLeft;
        child = removed->mpNodeRight;
    }

    if (removed == node)
    {
        parent = removed->mpNodeParent;
        if (child)
            child->mpNodeParent = parent;
        if (node == root)
            root = child;
        else if (node == node->mpNodeParent->mpNodeLeft)
            node->mpNodeParent->mpNodeLeft = child;
        else
            node->mpNodeParent->mpNodeRight = child;

        if (node == leftmost)
        {
            if (node->mpNodeRight)
            {
                FeslTreeNode *extreme = child;
                while (extreme->mpNodeLeft)
                    extreme = extreme->mpNodeLeft;
                leftmost = extreme;
            }
            else
            {
                leftmost = node->mpNodeParent;
            }
        }
        if (node == rightmost)
        {
            if (node->mpNodeLeft)
            {
                FeslTreeNode *extreme = child;
                while (extreme->mpNodeRight)
                    extreme = extreme->mpNodeRight;
                rightmost = extreme;
            }
            else
            {
                rightmost = node->mpNodeParent;
            }
        }
    }
    else
    {
        FeslTreeNode *volatile &left = node->mpNodeLeft;
        left->mpNodeParent = removed;
        removed->mpNodeLeft = node->mpNodeLeft;
        if (removed == node->mpNodeRight)
        {
            parent = removed;
        }
        else
        {
            parent = removed->mpNodeParent;
            if (child)
                child->mpNodeParent = parent;
            parent->mpNodeLeft = child;
            removed->mpNodeRight = node->mpNodeRight;
            node->mpNodeRight->mpNodeParent = removed;
        }
        if (node == root)
            root = removed;
        else if (node == node->mpNodeParent->mpNodeLeft)
            node->mpNodeParent->mpNodeLeft = removed;
        else
            node->mpNodeParent->mpNodeRight = removed;
        removed->mpNodeParent = node->mpNodeParent;
        unsigned char color = removed->mColor;
        removed->mColor = node->mColor;
        node->mColor = color;
    }

    if (node->mColor == 1)
    {
        if (child != root)
        {
            do
            {
                if (child && child->mColor != 1)
                    break;
                if (child == parent->mpNodeLeft)
                {
                    FeslTreeNode *sibling = parent->mpNodeRight;
                    if (sibling->mColor == 0)
                    {
                        sibling->mColor = 1;
                        sibling = parent->mpNodeRight;
                        parent->mColor = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->mpNodeRight = sibling->mpNodeLeft;
                        if (sibling->mpNodeLeft)
                            sibling->mpNodeLeft->mpNodeParent = parent;
                        sibling->mpNodeParent = parent->mpNodeParent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->mpNodeParent->mpNodeLeft)
                            parent->mpNodeParent->mpNodeLeft = sibling;
                        else
                            parent->mpNodeParent->mpNodeRight = sibling;
                        sibling->mpNodeLeft = parent;
                        parent->mpNodeParent = sibling;
                        root = currentRoot;
                        sibling = parent->mpNodeRight;
                    }
                    if ((!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1) &&
                        (!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1))
                    {
                        sibling->mColor = 0;
                        child = parent;
                        parent = parent->mpNodeParent;
                    }
                    else
                    {
                        if (!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1)
                        {
                            sibling->mpNodeLeft->mColor = 1;
                            sibling->mColor = 0;
                            root = FUN_004211B0(sibling, root);
                            sibling = parent->mpNodeRight;
                        }
                        sibling->mColor = parent->mColor;
                        parent->mColor = 1;
                        if (sibling->mpNodeRight)
                            sibling->mpNodeRight->mColor = 1;
                        root = FUN_00421160(parent, root);
                        break;
                    }
                }
                else
                {
                    FeslTreeNode *sibling = parent->mpNodeLeft;
                    if (sibling->mColor == 0)
                    {
                        sibling->mColor = 1;
                        sibling = parent->mpNodeLeft;
                        parent->mColor = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->mpNodeLeft = sibling->mpNodeRight;
                        if (sibling->mpNodeRight)
                            sibling->mpNodeRight->mpNodeParent = parent;
                        sibling->mpNodeParent = parent->mpNodeParent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->mpNodeParent->mpNodeRight)
                            parent->mpNodeParent->mpNodeRight = sibling;
                        else
                            parent->mpNodeParent->mpNodeLeft = sibling;
                        sibling->mpNodeRight = parent;
                        parent->mpNodeParent = sibling;
                        root = currentRoot;
                        sibling = parent->mpNodeLeft;
                    }
                    if ((!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1) &&
                        (!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1))
                    {
                        sibling->mColor = 0;
                        child = parent;
                        parent = parent->mpNodeParent;
                    }
                    else
                    {
                        if (!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1)
                        {
                            sibling->mpNodeRight->mColor = 1;
                            sibling->mColor = 0;
                            root = FUN_00421160(sibling, root);
                            sibling = parent->mpNodeLeft;
                        }
                        sibling->mColor = parent->mColor;
                        parent->mColor = 1;
                        if (sibling->mpNodeLeft)
                            sibling->mpNodeLeft->mColor = 1;
                        root = FUN_004211B0(parent, root);
                        break;
                    }
                }
            } while (child != root);
        }
        if (child)
            child->mColor = 1;
    }
}

// FUNCTION: 0x004258F0 eastl::fixed_node_pool<28,32,4,0,1,Fesl::ContainerAllocator>::fixed_node_pool
template <>
ServiceRegNodePool::fixed_node_pool(const ServiceRegNodePool &x)
    : mPool(x.mPool.mpHead, kNodesSize, kNodeSize, kNodeAlignment, kNodeAlignmentOffset)
{
}

// FUNCTION: 0x00425940 eastl::basic_string<char,eastl::allocator>::DeallocateSelf
template <> inline __declspec(noinline) void eastl::string::DeallocateSelf()
{
    if ((mpCapacity - mpBegin) > 1)
    {
        if (mpBegin)
            Fesl::ContainerAllocator::deallocate(mpBegin, (size_type)(mpCapacity - mpBegin) * sizeof(value_type));
    }
}

static __forceinline const size_t &MaxCapacity(const size_t &first, const size_t &second)
{
    return first < second ? second : first;
}

static __forceinline char *CopyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

// FUNCTION: 0x00425990
Fesl::FeslHandlerNode *Fesl::HandlerMap::FUN_00425990(const InsertValue &value)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    FeslHandlerNode *node =
        DAT_00C1D9E0 ? static_cast<FeslHandlerNode *>(DAT_00C1D9E0->vf07_Allocate(sizeof(FeslHandlerNode), 0))
                     : static_cast<FeslHandlerNode *>(malloc(sizeof(FeslHandlerNode)));
    if (node)
    {
        node->key = value.key;
        node->value = value.handler;
    }
    node->next = 0;
    return node;
}

// FUNCTION: 0x004259F0
void Fesl::HandlerMap::FUN_004259F0(unsigned size)
{
    FeslHandlerNode **newBuckets = static_cast<FeslHandlerNode **>(FUN_004214A0(size));
    for (unsigned i = 0; i < bucketCount; ++i)
    {
        while (FeslHandlerNode *node = buckets[i])
        {
            unsigned index = node->key % size;
            buckets[i] = node->next;
            node->next = newBuckets[index];
            newBuckets[index] = node;
        }
    }
    FeslHandlerNode **old = buckets;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(old, 0);
        else
            free(old);
    }
    bucketCount = size;
    buckets = newBuckets;
}

// FUNCTION: 0x00425AB0
template <> eastl::string &eastl::string::append(const char *begin, const char *finish)
{
    if (begin != finish)
    {
        size_t count = finish - begin;
        size_t length = mpEnd - mpBegin;
        size_t capacity = mpCapacity - mpBegin - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t size = MaxCapacity(grown, needed) + 1;
            char *buffer = static_cast<char *>(reinterpret_cast<Fesl::CharBuffer *>(this)->Allocate(size));
            char *newEnd = CopyRange(mpBegin, mpEnd, buffer);
            newEnd = CopyRange(begin, finish, newEnd);
            *newEnd = 0;
            DeallocateSelf();
            mpBegin = buffer;
            mpCapacity = buffer + size;
            mpEnd = newEnd;
        }
        else
        {
            CopyRange(begin + 1, finish, mpEnd + 1);
            mpEnd[count] = 0;
            *mpEnd = *begin;
            mpEnd += count;
        }
    }
    return *this;
}

namespace Fesl
{
// FUNCTION: 0x00425BC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<Fesl::PendingTransaction *>>
} // namespace Fesl

typedef eastl::generic_iterator<Fesl::PendingTransaction *, void> PendingTxGenIter;

template <> inline PendingTxGenIter::generic_iterator(Fesl::PendingTransaction *const &x) : mIterator(x)
{
}

template <> inline PendingTxGenIter::reference PendingTxGenIter::operator*() const
{
    return *mIterator;
}

template <> inline PendingTxGenIter &PendingTxGenIter::operator++()
{
    ++mIterator;
    return *this;
}

template <> inline const PendingTxGenIter::iterator_type &PendingTxGenIter::base() const
{
    return mIterator;
}

template <> inline bool eastl::operator!=(const PendingTxGenIter &lhs, const PendingTxGenIter &rhs)
{
    return lhs.base() != rhs.base();
}

template <>
PendingTxGenIter eastl::uninitialized_copy_impl(PendingTxGenIter first, PendingTxGenIter last, PendingTxGenIter dest,
                                                eastl::false_type)
{
    PendingTxGenIter currentDest(dest);
    for (; first != last; ++first, ++currentDest)
        new (&*currentDest) Fesl::PendingTransaction(*first);
    return currentDest;
}

template <>
inline Fesl::PendingTransaction *eastl::uninitialized_copy_ptr(Fesl::PendingTransaction *first,
                                                               Fesl::PendingTransaction *last,
                                                               Fesl::PendingTransaction *result)
{
    const PendingTxGenIter i(eastl::uninitialized_copy_impl(PendingTxGenIter(first), PendingTxGenIter(last),
                                                            PendingTxGenIter(result),
                                                            eastl::has_trivial_assign<Fesl::PendingTransaction>()));
    return i.base();
}

template <>
inline Fesl::PendingTransaction *eastl::copy_backward(Fesl::PendingTransaction *first, Fesl::PendingTransaction *last,
                                                      Fesl::PendingTransaction *result)
{
    while (last != first)
        *--result = *--last;
    return result;
}

namespace Fesl
{

// FUNCTION: 0x00425C00
NullLogger *FUN_00425C00()
{
    return NullLogger::GetInstance();
}

// FUNCTION: 0x00425C30
bool CountryListReader::ReadNext(CountryRecord *record)
{
    bool result = record->ReadFromPacket(owner, index);
    if (!result)
        return result;
    ++index;
    return true;
}

// FUNCTION: 0x00425C60
bool UserInfoListReader::ReadAt(unsigned index, UserInfoRecord *out)
{
    char key[64];
    if (!out || index >= count)
        return false;
    sprintf(key, "userInfo.%i.userName", index);
    TxnPacket *fields = owner;
    const char *value = fields->Find(key);
    if (value)
        DirtySDK::TagFieldGetString(value, out->name, 64, "");
    else
        out->name[0] = 0;
    sprintf(key, "userInfo.%i.userId", index);
    out->userId = owner->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.masterUserId", index);
    fields = owner;
    out->masterUserId = fields->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.xuid", index);
    out->xuid = owner->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.namespace", index);
    fields = owner;
    char *nameSpace = out->nameSpace;
    value = fields->Find(key);
    if (value)
        DirtySDK::TagFieldGetString(value, nameSpace, 16, "");
    else
        nameSpace[0] = 0;
    return true;
}

// FUNCTION: 0x00425DA0
void TagFieldReader::GetStringField(const char *key, char *out, int size)
{
    FUN_00422500(key, out, size, false);
}

// FUNCTION: 0x00425DC0
void TagFieldReader::FUN_00425DC0(const char *key, char fallback)
{
    FUN_004225A0(key, fallback, 0);
}

// FUNCTION: 0x00425DE0
int TagFieldReader::FUN_00425DE0(const char *key, int fallback)
{
    char buffer[128];
    _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    TxnPacket *fields = owner;
    const char *value = fields->Find(buffer);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, fallback);
    return fallback;
}

// FUNCTION: 0x00425E50
float TagFieldReader::FUN_00425E50(const char *key, float fallback)
{
    char buffer[128];
    _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    TxnPacket *fields = owner;
    const char *value = fields->Find(buffer);
    if (value)
        return static_cast<float>(atof(value));
    volatile float result = fallback;
    return result;
}

// FUNCTION: 0x00425EE0
LegacyCommand *AchievementService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = g_achiCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00425F90
void AchievementService::FUN_00425F90(TxnPacket *fields, const char **values, unsigned count, const char *name)
{
    char key[64];
    char item[64];
    sprintf(key, "%s.[]", name);
    fields->SetNumber(key, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(item, "%s.%d", name, i);
        fields->SetString(item, values[i]);
    }
}

// FUNCTION: 0x00426020
void AchievementService::FUN_00426020(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementDefinitions.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x00426080
void AchievementService::GetAchievementDefinitionsByGroup(TxnPacket *fields, const char **names, unsigned count,
                                                          int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementDefinitionsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x004260E0
void AchievementService::GetAchievementGroupDefinitions(TxnPacket *fields, const char **names, unsigned count,
                                                        int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementGroupDefinitions.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

} // namespace Fesl

__forceinline Fesl::AchievementService::AchievementService(ServiceHubImpl *hub) : HubService(hub)
{
    FUN_00421E40();
}

// Allocates and initializes the achievement service.
// FUNCTION: 0x00426140
Fesl::AchievementService *FUN_00426140(ServiceHubImpl *hub)
{
    void *memory;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AchievementService), 0);
    else
        memory = malloc(sizeof(Fesl::AchievementService));
    if (memory)
        return new (memory) Fesl::AchievementService(hub);
    return 0;
}

// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool Fesl::NextChunkReader::ReadNextDefinition(AchievementDefinitionRecord *out)
{
    char key[64], value[64];
    char date[32];
    sprintf(key, "achievements.%d.ownerId", index);
    __int64 id = -1;
    const char *p = owner->Find(key);
    if (p)
    {
        DirtySDK::TagFieldGetString(p, value, 64, "");
        sscanf(value, "%I64d", &id);
    }
    if (id == -1)
        return false;
    out->owner.id = id;
    out->owner.type = 1;
    sprintf(key, "achievements.%d.count", index);
    p = owner->Find(key);
    out->count = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, out->name, 32, "");
    else
        out->name[0] = 0;
    sprintf(key, "achievements.%d.groupName", index);
    char *group = out->group;
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, group, 32, "");
    else
        group[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, date, 32, "");
    else
        date[0] = 0;
    out->date.Parse(date);
    ++index;
    return true;
}

// FUNCTION: 0x00426370
Fesl::AchievementDefPacket::AchievementDefPacket()
{
    group[0] = 0;
    id = -1;
    key[0] = 0;
}

namespace Fesl
{
// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool AchievementRecordReader::ReadNextAchievement(AchievementRecord *out)
{
    char key[64], value[64];
    char date[32];
    sprintf(key, "achievements.%d.ownerId", index);
    unsigned __int64 id = -1;
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, value, 64, "");
        sscanf(value, "%I64d", &id);
    }
    if (id == static_cast<unsigned __int64>(-1))
        return false;
    out->owner.id = id;
    out->owner.type = 1;
    sprintf(key, "achievements.%d.count", index);
    field = owner->Find(key);
    out->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, out->name, 32, "");
    else
        out->name[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, date, 32, "");
    else
        date[0] = 0;
    out->date.Parse(date);
    ++index;
    return true;
}

} // namespace Fesl

// Reads the next history record from tag fields.
// FUNCTION: 0x00426520
bool Fesl::NextChunkReader::ReadNextHistory(AchievementHistoryPacket *h)
{
    char value[32];
    char key[64];
    const char *field;
    sprintf(key, "histories.%d.name", index);
    if (!ReadHistoryText(owner, key, h->text10))
        return false;
    sprintf(key, "histories.%d.groupName", index);
    ReadHistoryText(owner, key, h->text30);
    value[0] = 0;
    sprintf(key, "histories.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, value, 32, "");
    else
        value[0] = 0;
    h->date50.Parse(value);
    sprintf(key, "histories.%d.expireDate", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, value, 32, "");
    else
        value[0] = 0;
    h->date5C.Parse(value);
    sprintf(key, "histories.%d.sourceType", index);
    ReadHistoryText(owner, key, h->source.type);
    sprintf(key, "histories.%d.sourceId", index);
    h->source.id = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    h->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    *reinterpret_cast<__int64 *>(&h->ownerIdLow) = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.typeId", index);
    field = owner->Find(key);
    h->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    ++index;
    return true;
}

// Reads the next history record from its tag fields.
// FUNCTION: 0x00426790
bool Fesl::NextChunkReader::ReadNextGroupHistory(AchievementHistoryPacket *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf;
    Buffer32 datebuf;
    char *key = (char *)&keybuf;
    char *date = (char *)&datebuf;
    sprintf(key, "histories.%d.name", index);
    if (!ReadHistoryText(owner, key, out->text10))
        return false;
    const char *field;
    sprintf(key, "histories.%d.groupName", index);
    ReadHistoryText(owner, key, out->text30);
    date[0] = 0;
    sprintf(key, "histories.%d.date", index);
    ReadHistoryText(owner, key, date);
    FeslDateTime &start = out->date50;
    start.Parse(date);
    sprintf(key, "histories.%d.expireDate", index);
    ReadHistoryText(owner, key, date);
    FeslDateTime &expiry = out->date5C;
    expiry.Parse(date);
    sprintf(key, "histories.%d.sourceType", index);
    ReadHistoryText(owner, key, out->source.type);
    sprintf(key, "histories.%d.sourceId", index);
    out->source.id = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    out->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    __int64 ownerId = owner->GetNumber64(key, -1);
    out->ownerIdLow = static_cast<int>(ownerId);
    out->ownerIdHigh = static_cast<int>(static_cast<unsigned __int64>(ownerId) >> 32);
    ++index;
    return true;
}

// FUNCTION: 0x004269C0
void Fesl::Allocator::Shutdown()
{
    if (DAT_00C1D9E0)
    {
        if (DAT_00C1DA08)
        {
            delete DAT_00C1DA08;
            DAT_00C1DA08 = 0;
        }
        DAT_00C1D9E0->pFreeFn(DAT_00C1D9E0, 0);
        DAT_00C1D9E0 = 0;
    }
}

// FUNCTION: 0x00426A10
void Fesl::Allocator::Init(AllocFn alloc, FreeFn freeFn)
{
    if (!DAT_00C1D9E0)
    {
        AllocatorImpl *p;
        if (alloc)
        {
            p = static_cast<AllocatorImpl *>(alloc(sizeof(AllocatorImpl), "AllocatorImpl::Init", 0));
            if (p)
            {
                p->pAllocFn = alloc;
                p->pFreeFn = freeFn;
                ::new (p) AllocatorImpl;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        else
        {
            p = static_cast<AllocatorImpl *>(malloc(sizeof(AllocatorImpl)));
            if (p)
            {
                p->pAllocFn = FUN_0041CDD0;
                p->pFreeFn = FUN_0041CDE0;
                ::new (p) AllocatorImpl;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        DAT_00C1D9E0 = 0;
    }
}

// FUNCTION: 0x00426A80
void Fesl::AriesConnection::Close()
{
    connectTime = 0;
    lastReceiveTime = 0;
    if (connected)
    {
        connected = false;
        listener->OnClosed();
    }
    DirtySDK::ProtoAriesClose(aries);
}

// FUNCTION: 0x00426AB0
void Fesl::AriesConnection::SetTimeout(unsigned value)
{
    timeoutEnabled = true;
    timeout = 240000;
    if (value > 0)
        timeout = value;
}

// FUNCTION: 0x00426AD0
void Fesl::AriesConnection::FUN_00426AD0()
{
    disconnectPending = true;
}

// FUNCTION: 0x00426AE0
int Fesl::AriesConnection::Send(const FeslAriesPacket *packet)
{
    if (!connected)
        return -205;
    return DirtySDK::ProtoAriesSend(aries, packet->type, packet->subtype, packet->payload, packet->size);
}

// FUNCTION: 0x00426B10
int Fesl::AriesConnection::Connect(EndpointAddress *__restrict address, bool secure)
{
    if (!aries)
        return -202;

    AriesConnection *__restrict state = this;
    CriticalSection &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    DirtySDK::ProtoAriesRef *session = state->aries;
    state->connectTime = now;
    unsigned short port = static_cast<unsigned short>(address->port);
    int result = ConnectAries(port, static_cast<unsigned>(address->address), session);
    if (secure)
        DirtySDK::ProtoAriesSecure(aries, 1);
    return result;
}

// Updates the connection and dispatches received messages and timeout events.
// FUNCTION: 0x00426B80
int Fesl::AriesConnection::Update(unsigned now)
{
    if (!aries)
        return -202;
    DirtySDK::ProtoAriesUpdate(aries);

    const char *payload;
    // Initialize the wire fields before constructing the packet in place.
    unsigned storage[sizeof(FeslAriesPacket) / sizeof(unsigned)];
    storage[0] = 0;
    storage[1] = 0;
    storage[2] = 0;
    storage[3] = 0;
    reinterpret_cast<unsigned char *>(storage)[offsetof(FeslAriesPacket, encrypted)] = 0;
    FeslAriesPacket *packet = new (storage) FeslAriesPacket;
    int size = DirtySDK::ProtoAriesPeek(aries, &packet->type, &packet->subtype, &payload);
    if (size >= 0)
    {
        connectTime = 0;
        if (packet->type == 0xffffffff)
        {
            if (packet->subtype == 0xffffffff)
            {
                if (!connected)
                {
                    connected = true;
                    listener->OnConnected();
                }
            }
            else if (packet->subtype == 0xfefefefe && connected)
            {
                listener->OnClosed();
                connected = false;
            }
        }
        else if (connected)
        {
            packet->payload = payload;
            packet->size = size;
            listener->OnPacket(packet);
        }
        DirtySDK::ProtoAriesRecv(aries, &packet->type, &packet->subtype, 0, 0);
        lastReceiveTime = now;
    }
    if (connectTime && now - connectTime > 16000)
    {
        listener->OnError(-201);
        Close();
    }
    if (connected && timeoutEnabled && timeout > 0 && now - lastReceiveTime > timeout)
    {
        listener->OnError(-206);
        Close();
    }
    if (disconnectPending)
    {
        disconnectPending = false;
        listener->OnError(-206);
        Close();
    }
    return 0;
}

// Destroys the ProtoAries object and drops the listener; inlined into the
// deleting destructor 0x00426CF0.
Fesl::AriesConnection::~AriesConnection()
{
    DirtySDK::ProtoAriesDestroy(aries);
    aries = 0;
    listener = 0;
}

__forceinline Fesl::AriesConnection::AriesConnection(int size)
{
    aries = DirtySDK::ProtoAriesCreate(size + 0x80);
    listener = 0;
    connectTime = 0;
    lastReceiveTime = 0;
    connected = false;
    timeoutEnabled = false;
    disconnectPending = false;
    timeout = 240000;
}

// FUNCTION: 0x00426CF0 Fesl::AriesConnection::`scalar deleting destructor'

// FUNCTION: 0x00426D60
Fesl::AriesConnection *FUN_00426D60(int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");

    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AriesConnection), 0)
                                : malloc(sizeof(Fesl::AriesConnection));
    if (memory)
        return new (memory) Fesl::AriesConnection(size);
    return 0;
}

void Fesl::AriesConnection::SetListener(FeslAriesConnectionListener *value)
{
    listener = value;
}

namespace Fesl
{
// FUNCTION: 0x00426DE0
ChunkService::ChunkService(ServiceHubImpl *hub) throw() : HubService(hub)
{
    if (!g_chunkCommandsInitialized)
    {
        g_chunkCmdGetNextChunk.name = g_chunkDomain;
        g_chunkCmdGetNextChunk.qualifier = "GetNextChunk";
        g_chunkCmdGetNextChunk.id = 0;
        g_chunkCmdExpireAllChunks.context = g_chunkDomain;
        g_chunkCmdExpireAllChunks.name = "ExpireAllChunks";
        g_chunkCmdExpireAllChunks.code = 0;
        g_chunkCommandsInitialized = 1;
    }
}

// FUNCTION: 0x00426E50
LegacyCommand *ChunkService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = g_chunkCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00426F00
void ChunkService::FUN_00426F00(TxnPacket *fields)
{
    const char *txn = g_chunkCmdGetNextChunk.qualifier;
    fields->Clear();
    fields->SetMessageType(0x63686e6b);
    fields->SetString("TXN", txn);
}

// FUNCTION: 0x00426F30
void ChunkService::FUN_00426F30(TxnPacket *fields)
{
    const char *txn = g_chunkCmdExpireAllChunks.name;
    fields->Clear();
    fields->SetMessageType(0x63686e6b);
    fields->SetString("TXN", txn);
}

::TransactorImpl *ChunkService::vf00()
{
    return GetHub()->feslTransactor;
}

} // namespace Fesl

// FUNCTION: 0x00426F60
Fesl::PendingTransaction::~PendingTransaction()
{
    if (block)
        delete block;
    state = 0;
    id = 0;
    response = 0;
    context = 0;
    timeout = 0;
    block = 0;
    payloadSize = 0;
    callback.Clear();
    statusCallback.Clear();
    debugError = 0;
}

// FUNCTION: 0x00426FE0
Fesl::LegacyCommand *Fesl::SystemService::vf04(Fesl::TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_fsysCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void Fesl::SystemService::HandlePing(void *)
{
    char buffer[32];
    TxnPacket fields(buffer, 32);
    Ping(&fields);
    vf00()->SendResponse(&fields);
}

// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void Fesl::SystemService::HandleGoodbye(void *value)
{
    TxnPacket *owner = static_cast<TxnPacket *>(value);
    char buffer[256];
    const char *field = owner->Find("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    int error = 0;
    if (reason == 4)
        error = -207;
    else if (reason == 2)
        error = -204;
    sprintf(buffer, "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->ReportError(error, 4, 5, buffer);
}

// FUNCTION: 0x004271B0
void Fesl::SystemService::Hello(Fesl::TxnPacket *fields, const char *clientString, const char *sku, const char *locale,
                                const char *clientVersion, const char *sdkVersion, const char *clientPlatform,
                                const char *clientType)
{
    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned fragmentSize = parameters->GetPacketFragmentationSize();
    const char *txn = g_fsysCmdHello.name;
    fields->Clear();
    fields->SetMessageType(0x66737973);
    fields->SetString("TXN", txn);
    fields->SetString("clientString", clientString);
    fields->SetString("sku", sku);
    fields->SetString("locale", locale);
    fields->SetString("clientPlatform", clientPlatform);
    fields->SetString("clientVersion", clientVersion);
    fields->SetString("SDKVersion", sdkVersion);
    fields->SetString("protocolVersion", "2.0");
    fields->SetNumber("fragmentSize", fragmentSize);
    fields->SetUnk28(3);
    if (clientType)
        fields->SetString("clientType", clientType);
}

// FUNCTION: 0x004272A0
void Fesl::SystemService::Goodbye(Fesl::TxnPacket *receiver, int reasonCode, const char *message)
{
    const char *txnValue = g_fsysCmdGoodbye.name;
    receiver->Clear();
    receiver->SetMessageType(0x66737973);
    receiver->SetString("TXN", txnValue);
    const char *reason = reasonCode != 5 ? "" : "GOODBYE_CLIENT_NORMAL";
    receiver->SetString("reason", reason);
    receiver->SetString("message", message);
}

// FUNCTION: 0x00427300
void Fesl::SystemService::vf1C(Fesl::TxnPacket *p)
{
    const char *context = g_fsysCmdGetPingSites.name;
    p->Clear();
    p->SetMessageType(0x66737973);
    p->SetString("TXN", context);
}

// FUNCTION: 0x00427330
void Fesl::SystemService::Ping(Fesl::TxnPacket *txn)
{
    const char *value = g_fsysCmdPing.name;
    txn->Clear();
    txn->SetMessageType(0x66737973);
    txn->SetString("TXN", value);
}

// FUNCTION: 0x00427360
void Fesl::SystemService::vf18(Fesl::TxnPacket *fields)
{
    const char *value = g_fsysCmdSuicide.name;
    fields->Clear();
    fields->SetMessageType(0x66737973);
    fields->SetString("TXN", value);
}

// FUNCTION: 0x00427390 Fesl::SystemService::`scalar deleting destructor'
inline Fesl::SystemService::~SystemService()
{
}

__forceinline Fesl::SystemService::SystemService(::ServiceHubImpl *owner) : HubService(owner)
{
    unk11 = false;
    unk10 = false;
    FUN_00422740();
}

// Constructs the hub's handler for FESL system transactions and initializes its message names.
// FUNCTION: 0x00427400
Fesl::SystemService *FUN_00427400(::ServiceHubImpl *owner)
{
    return new Fesl::SystemService(owner);
}

// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void *value, void *context)
{
    static_cast<Fesl::SystemService *>(context)->HandlePing(value);
}

// Forwards the first argument to HandleGoodbye on the second argument.
// FUNCTION: 0x00427490
void __cdecl FUN_00427490(void *value, void *object)
{
    static_cast<Fesl::SystemService *>(object)->HandleGoodbye(value);
}

// Sends a memory check result and notifies the listener on the first response.
// FUNCTION: 0x004274A0
void Fesl::SystemService::HandleMemCheck(TxnPacket *response)
{
    if (response->GetStatusValue() == 0)
    {
        MemCheckRequest check(response);
        char buffer[256];
        TxnPacket fields(buffer, 256);
        fields.Clear();
        fields.SetMessageType(0x66737973);
        fields.SetString("TXN", "MemCheck");
        fields.SetString("result", check.text);
        fields.SetUnk28((unk11 != 0) + 3);
        vf00()->SendResponse(&fields);
        if (unk10 && !unk11)
            NotifyConnected(vf00());
        unk11 = 1;
    }
}

// FUNCTION: 0x00427580
void Fesl::Debug::Init()
{
    if (!DAT_00C1D9E8)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
        {
            DebugImpl *p = (DebugImpl *)DAT_00C1D9E0->vf07_Allocate(0x40, 0);
            if (p)
                DAT_00C1D9E8 = new (p) DebugImpl;
            else
                DAT_00C1D9E8 = 0;
        }
        else
        {
            OutputDebugStringA("Cannot call Fesl::Debug::Init without first calling "
                               "Fesl::Allocator::Init\n");
        }
    }
}

// FUNCTION: 0x004275E0 Fesl::DebugImpl::`scalar deleting destructor'

// Formats and reports an assertion, then invokes the optional callback.
// FUNCTION: 0x00427630
int Fesl::DebugImpl::vf18(const char *expr, const char *file, int line)
{
    char buffer[384];
    sprintf(buffer, "assert '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    Write(buffer);
    if (NullLogger::GetInstance()->vf04(6, 0, 0))
    {
        NullLogger::GetInstance()->vf18(line, "", file, expr, expr);
    }
    if (assertCallback)
        assertCallback(expr, file, line);
    return 0;
}

// Formats a "verify ... failed" message and logs it.
// FUNCTION: 0x00427710
int Fesl::DebugImpl::vf1C(const char *expr, const char *file, int line)
{
    char buf[384];
    sprintf(buf, "verify '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    if (NullLogger::GetInstance()->vf04(6, 0, 0))
    {
        NullLogger::GetInstance()->vf18(line, "", file, expr, expr);
    }
    Write(buf);
    return 0;
}

// Formats a mask as a comma-separated list of bit indices.
// FUNCTION: 0x004277E0
void FUN_004277E0(Fesl::TxnPacket *object, const char *name, unsigned mask)
{
    char buffer[32] = {0};
    char *p = buffer;
    bool first = true;
    for (int i = 0; i < 7; ++i)
    {
        unsigned bit;
        switch (i)
        {
        case 0:
            bit = 1;
            break;
        case 1:
            bit = 2;
            break;
        case 2:
            bit = 4;
            break;
        case 3:
            bit = 8;
            break;
        case 4:
            bit = 16;
            break;
        case 5:
            bit = 32;
            break;
        case 6:
            bit = 64;
            break;
        default:
            bit = 1;
            break;
        }
        if (mask & bit)
        {
            int written;
            if (first)
            {
                first = false;
                written = sprintf(buffer, "%d", i);
            }
            else
            {
                written = sprintf(p, ",%d", i);
            }
            p += written;
        }
    }
    object->SetString(name, buffer);
}

extern char DAT_00bf1482;

// FUNCTION: 0x004278D0
Fesl::LegacyCommand *Fesl::GameSummaryService::vf04(Fesl::TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_gsumCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00427980
void Fesl::GameSummaryService::GetSessionId(TxnPacket *self, int numberOfReporters)
{
    const char *value = g_gsumCmdGetSessionId.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", value);
    self->SetNumber("numberOfReporters", numberOfReporters);
}

// FUNCTION: 0x004279C0
void Fesl::GameSummaryService::StartReport(TxnPacket *self, const char *sessionId, int type)
{
    const char *txn = g_gsumCmdStartReport.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("sessionId", sessionId);
    self->SetNumber("type", type);
}

// FUNCTION: 0x00427A10
void Fesl::GameSummaryService::AddGameData(TxnPacket *fields, const char *session, const GameSummaryData *data,
                                           unsigned count)
{
    char key[32];
    const char *txn = g_gsumCmdAddGameData.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    if (count > 0)
    {
        fields->SetString("sessionId", session);
        fields->SetNumber("data.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "data.%d.key", i);
            fields->SetString(key, data[i].key);
            sprintf(key, "data.%d.size", i);
            fields->SetNumber(key, data[i].size);
            sprintf(key, "data.%d.content", i);
            fields->SetBinaryField(key, data[i].content, data[i].size);
        }
    }
}

// FUNCTION: 0x00427B00
void Fesl::GameSummaryService::EndReport(TxnPacket *self, const char *sessionId)
{
    const char *p = g_gsumCmdEndReport.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", p);
    self->SetString("sessionId", sessionId);
}

// FUNCTION: 0x00427B40
void Fesl::GameSummaryService::GetGameSummary(TxnPacket *obj, const char *gameId)
{
    const char *value = g_gsumCmdGetGameSummary.name;
    obj->Clear();
    obj->SetMessageType(0x6773756d);
    obj->SetString("TXN", value);
    obj->SetString("gameId", gameId);
}

// FUNCTION: 0x00427B80
void Fesl::GameSummaryService::GetTeamInfo(TxnPacket *self, const char *gameId, const char *teamId)
{
    const char *txn = g_gsumCmdGetTeamInfo.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetString("teamId", teamId);
}

// FUNCTION: 0x00427BD0
void Fesl::GameSummaryService::GetGameEvents(TxnPacket *self, const char *gameId, int chunkSize)
{
    const char *txn = g_gsumCmdGetGameEvents.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x00427C20
void Fesl::GameSummaryService::GetGameData(TxnPacket *self, const char *gameId, const char *key)
{
    const char *txn = g_gsumCmdGetGameData.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetString("key", key);
}

// FUNCTION: 0x00427C70
void Fesl::GameSummaryService::WriteAttributes(TxnPacket *fields, const char *name, const GameSummaryField *first,
                                               unsigned firstCount, const GameSummaryField *second,
                                               unsigned secondCount)
{
    char key[128];
    const char *prefix = name;
    unsigned count = secondCount;
    TxnPacket *output = fields;

    sprintf(key, "%s.[]", prefix);
    output->SetNumber(key, firstCount + count);
    unsigned i;
    for (i = 0; i < count; ++i)
    {
        sprintf(key, "%s.%d.key", prefix, i);
        output->SetString(key, second[i].key);
        sprintf(key, "%s.%d.value", prefix, i);
        output->SetString(key, second[i].value);
    }
    for (i = 0; i < firstCount; ++i, ++count)
    {
        sprintf(key, "%s.%d.key", prefix, count);
        output->SetString(key, first[i].key);
        sprintf(key, "%s.%d.value", prefix, count);
        output->SetString(key, first[i].value);
    }
}

TransactorImpl *Fesl::GameSummaryService::vf00()
{
    return GetHub()->feslTransactor;
}

__forceinline Fesl::GameSummaryService::GameSummaryService(::ServiceHubImpl *hub) : HubService(hub)
{
    FUN_00422F20();
}

// Creates a 12-byte object through the FESL allocator.
// FUNCTION: 0x00427DB0
Fesl::GameSummaryService *FUN_00427DB0(ServiceHubImpl *param)
{
    void *mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::GameSummaryService), 0);
    else
        mem = malloc(sizeof(Fesl::GameSummaryService));
    if (mem)
        return new (mem) Fesl::GameSummaryService(param);
    return 0;
}

// FUNCTION: 0x00427E20
void FUN_00427E20()
{
    Fesl::DefaultConnectionManager::FUN_00434FD0();
    if (DAT_00C1D9E4)
    {
        delete DAT_00C1D9E4;
        DAT_00C1D9E4 = 0;
    }
    if (DAT_00C1DA08)
    {
        delete DAT_00C1DA08;
        DAT_00C1DA08 = 0;
    }
    if (DAT_00C1D9FD)
    {
        if (DAT_00C1D9E8)
            delete DAT_00C1D9E8;
        DAT_00C1D9E8 = 0;
    }
    if (DAT_00C1D9FC && DAT_00C1D9E0)
    {
        if (DAT_00C1DA08)
        {
            delete DAT_00C1DA08;
            DAT_00C1DA08 = 0;
        }
        DAT_00C1D9E0->GetFreeCallback()(DAT_00C1D9E0, 0);
        DAT_00C1D9E0 = 0;
    }
}

namespace Fesl
{
// FUNCTION: 0x00427EC0
HostResolverImpl::HostResolverImpl(ServiceHubImpl *owner)
{
    DomainPartition *target = &path;
    target->components[0][0] = 0;
    target->components[1][0] = 0;
    target->components[2][0] = 0;
    target->Parse("");
    hub = owner;
    count = 0;
    defaultHost[0] = 0;
    overrideHost[0] = 0;
    overridePort = 0;
    defaultPort = 0;
}

// FUNCTION: 0x00427F60
int HostResolverImpl::LookupService(const char *name, const char *unused, const char *suffix, int port,
                                    const Callbacks &callbacks)
{
    char host[132];
    host[0] = 0;
    if (strlen(name) + strlen(suffix) + 13 < 130)
    {
        strcat(host, name);
        strcat(host, ".fesl");
        if (suffix && *suffix)
        {
            strcat(host, ".");
            strcat(host, suffix);
        }
        strcat(host, ".ea.com");
        return Lookup(host, port, callbacks);
    }
    return 0;
}

// FUNCTION: 0x004280D0
void HostResolverImpl::vf0C(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = overridePort;
    Lookup(overrideHost, port, callbacks);
}

// FUNCTION: 0x00428100
void HostResolverImpl::vf10(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = defaultPort;
    Lookup(defaultHost, port, callbacks);
}

// FUNCTION: 0x00428130
void HostResolverImpl::SetDefaultHost(const char *host, int port)
{
    strncpy(defaultHost, host, sizeof(defaultHost));
    defaultPort = port;
}

// FUNCTION: 0x00428160
void HostResolverImpl::SetOverrideHost(const char *host, int port)
{
    strncpy(overrideHost, host, sizeof(overrideHost));
    overridePort = port;
}

// FUNCTION: 0x00428190
DomainPartition *HostResolverImpl::GetDomainPartition()
{
    return &path;
}

__forceinline int HostResolverImpl::FindAvailableEntry()
{
    int index = 0;
    Entry *entry = entries;
    do
    {
        if (!entry->callbacks.callback && !entry->callbacks.payload.fallback)
            return index;
        ++index;
        ++entry;
    } while (index < 4);
    return -1;
}

// FUNCTION: 0x004281A0
void HostResolverImpl::SetDomainPartition(const DomainPartition &partition)
{
    path = partition;
}

// FUNCTION: 0x004281D0
int HostResolverImpl::Lookup(const char *host, int port, const Callbacks &callbacks)
{
    if (count < 4)
    {
        int index = FindAvailableEntry();
        entries[index].callbacks = callbacks;
        entries[index].port = port;
        entries[index].lookup = DirtySDK::ProtoNameAsync(host, 10000);
        ++count;
        if (count == 1)
        {
            hub->AddListener(this);
        }
        return 0;
    }
    return -1;
}

} // namespace Fesl

// Finishes completed hostname lookups: reports each result and frees the slot.
// FUNCTION: 0x00428290
void Fesl::HostResolverImpl::Idle(int)
{
    for (int i = 0; i < 4; ++i)
    {
        Entry &entry = entries[i];
        if ((entry.callbacks.callback || entry.callbacks.payload.fallback) && entry.lookup &&
            entry.lookup->done(entry.lookup))
        {
            --count;
            if (count < 1)
                hub->RemoveListener(this);
            unsigned address = entry.lookup->address;
            int port = entry.port;
            if (entry.callbacks.callback)
                entry.callbacks.callback(&entry.callbacks, port, address);
            else if (entry.callbacks.payload.fallback)
                entry.callbacks.payload.fallback(port, address);
            Fesl::Debug *logger = DAT_00C1D9E8;
            logger->Printf(0x100, "name: %s,port: %d,address: %d\n", entry.lookup->name, entry.port,
                           entry.lookup->address);
            entry.lookup->release(entry.lookup);
            entry.callbacks.Clear();
            entry.port = 0;
            entry.lookup = 0;
        }
    }
}

// FUNCTION: 0x00428380 Fesl::HostResolverImpl::`scalar deleting destructor'

// Creates the hostname lookup manager for the service hub.
// FUNCTION: 0x00428400
Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::HostResolverImpl), 0)
                                : malloc(sizeof(Fesl::HostResolverImpl));
    return memory ? new (memory) Fesl::HostResolverImpl(hub) : 0;
}

template void FeslTransactionVectorBase::DoFree(Fesl::PendingTransaction *, FeslTransactionVectorBase::size_type);

// FUNCTION: 0x00428460
TransactorImpl *Fesl::AccountService::vf00()
{
    return GetHub()->feslTransactor;
}

// Finds the stats command whose name matches the TXN tag.
// FUNCTION: 0x00428480
Fesl::LegacyCommand *Fesl::RankingService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;

    LegacyCommand **entry = g_rankCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00428530
void Fesl::RankingService::WriteKeys(TxnPacket *fields, const char **keys, unsigned count)
{
    int keyStorage[8];
    char *key = (char *)keyStorage;
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            sprintf(key, "keys.%d", i);
            fields->SetString(key, keys[i]);
            ++i;
        } while (i < count);
    }
    fields->SetNumber("keys.[]", count);
}

// FUNCTION: 0x004285A0
void Fesl::RankingService::WriteRankedKeys(TxnPacket *fields, const RankedKey *keys, unsigned count)
{
    int storage[8];
    char *buffer = (char *)storage;
    for (unsigned i = 0; i < count; ++i, ++keys)
    {
        sprintf(buffer, "keys.%d", i);
        fields->SetString(buffer, keys->key);
        sprintf(buffer, "rankOrders.%d", i);
        fields->SetNumber(buffer, keys->rankOrder);
    }
    fields->SetNumber("keys.[]", count);
    fields->SetNumber("rankOrders.[]", count);
}

// FUNCTION: 0x00428640
void Fesl::RankingService::WriteLeaderboard(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                            unsigned periodId, int periodPast, int rankOrder)
{
    fields->SetString("key", key);
    fields->SetNumber("ownerType", ownerType);
    fields->SetNumber("minRank", minRank);
    fields->SetNumber("maxRank", maxRank);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    fields->SetNumber("rankOrder", rankOrder);
}

// FUNCTION: 0x004286D0
void Fesl::RankingService::GetTopN(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                   unsigned periodId, int periodPast, int rankOrder)
{
    const char *txn = g_rankCmdGetTopN.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
}

// FUNCTION: 0x00428730
void Fesl::RankingService::GetTopNAndMe(TxnPacket *fields, const char *key, int minRank, int maxRank, unsigned periodId,
                                        int periodPast, int rankOrder)
{
    const char *txn = g_rankCmdGetTopNAndMe.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, 1, minRank, maxRank, periodId, periodPast, rankOrder);
    fields->SetNumber("includeUser", 1);
}

// FUNCTION: 0x004287A0
void Fesl::RankingService::GetTopNAndStats(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                           unsigned periodId, int periodPast, const char **keys, unsigned keyCount,
                                           int rankOrder)
{
    const char *txn = g_rankCmdGetTopNAndStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x00428810
void Fesl::RankingService::GetDateRange(TxnPacket *fields, const char *key, unsigned periodId)
{
    const char *txn = g_rankCmdGetDateRange.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
}

__forceinline Fesl::RankingService::RankingService(::ServiceHubImpl *hub) : HubService(hub)
{
    FUN_004231C0();
}

// Creates the stats service for the shared hub.
// FUNCTION: 0x00428870
Fesl::RankingService *FUN_00428870(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::RankingService), 0)
                                : malloc(sizeof(Fesl::RankingService));
    return memory ? new (memory) Fesl::RankingService(hub) : 0;
}

namespace Fesl
{
// FUNCTION: 0x004288E0
bool StatsReader::ReadNext(Stat *out)
{
    const unsigned current = index;
    index = current + 1;
    return FUN_00423400(current, out);
}

} // namespace Fesl

#pragma pointers_to_members(full_generality, multiple_inheritance)

// Runs each deferred call that has a callback, then empties the list.
// FUNCTION: 0x00428900
void ServiceHubImpl::FUN_00428900()
{
    DeferredCall *end = deferredCalls.end();
    for (DeferredCall *p = deferredCalls.begin(); p != end; ++p)
    {
        if (p->callback)
        {
            p->data = p->payload;
            p->callback(p);
        }
    }
    deferredCalls.clear();
}

// Records the MAC address and starts a connection using the configured host or
// environment.
// FUNCTION: 0x00428940
void ServiceHubImpl::ConnectFesl()
{
    const char *mac = DirtySDK::NetConnGetMacAddressString();
    strncpy(macAddress, mac, sizeof(macAddress) - 1);
    GetService6()->RegisterHandlers();
    feslTransactor->stateNotifier->NotifyStateChange(1, 0);

    const Fesl::ServerInfoImpl *serverInfo = static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo());
    const char *host = serverInfo->GetFeslHostOverride();
    int port = serverInfo->GetFeslPort();

    typedef void (ServiceHubImpl::*Method)(short, int);
    Method method;
    if (*host)
    {
        method = &ServiceHubImpl::FUN_00423460;
        hostResolver->Lookup(host, port, LookupCallback(this, &method, sizeof(method)));
        return;
    }

    const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
    method = &ServiceHubImpl::FUN_00423460;
    hostResolver->LookupService(serverInfo->GetClientString(), locale, Environment(serverInfo->environment), port,
                                LookupCallback(this, &method, sizeof(method)));
}

// FUNCTION: 0x00428A90
Fesl::TelemetryManagerImpl::TelemetryManagerImpl(::ServiceHubImpl *hub) : connectionState(1), lastError(0), state(0)
{
    int size =
        static_cast<const FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())->GetMaxTelemetryEvents();
    telemetry = DirtySDK::TelemApiCreate(size, 1);
    hub->AddListener(static_cast<IdleListener *>(this));
    DAT_00C1DA20->AddStateListener(static_cast<ConnectionLifecycleListener *>(this));
}

// FUNCTION: 0x00428B40
TransactorImpl *Fesl::TheaterService::vf00()
{
    return GetHub()->theaterTransactor;
}

// FUNCTION: 0x00428B60
Fesl::LegacyCommand *Fesl::TheaterService::vf04(TxnPacket *fields)
{
    int code = fields->GetMessageType();
    if (code == -1)
        return 0;

    LegacyCommand **cursor = PTR_PTR_00bf13b0;
    LegacyCommand *entry = *cursor;
    while (entry)
    {
        if (entry->code == static_cast<unsigned>(code))
            return *cursor;
        ++cursor;
        entry = *cursor;
    }
    return 0;
}

// FUNCTION: 0x00428BC0
void Fesl::TheaterService::FUN_00428BC0(TxnPacket *packet)
{
    packet->Clear();
    packet->SetMessageType(0x524c5354);
    packet->SetUnk28(3);
}

// FUNCTION: 0x00428BE0
void Fesl::TheaterService::FUN_00428BE0(TxnPacket *fields, int, int)
{
    fields->Clear();
    fields->SetMessageType(0x47444154);
    fields->SetUnk28(3);
    fields->SetStatus(-0x70);
}

// FUNCTION: 0x00428C10
void Fesl::TheaterService::FUN_00428C10(TxnPacket *fields)
{
    fields->Clear();
    fields->SetMessageType(0x50494e47);
    fields->SetUnk28(3);
}

// FUNCTION: 0x00428C30
void Fesl::TheaterService::FUN_00428C30(TxnPacket *__restrict buf, const char *prod, const char *vers, const char *plat,
                                        const char *locale, const char *sdk)
{
    buf->Clear();
    buf->SetMessageType(0x434f4e4e);
    buf->SetUnk28(3);
    buf->SetString("PROT", PTR_DAT_00bf13ac);
    buf->SetString("PROD", prod);
    buf->SetString("VERS", vers);
    if (plat && strlen(plat) != 0)
        buf->SetString("PLAT", plat);
    buf->SetString("LOCALE", locale);
    buf->SetString("SDKVERSION", sdk);
}

// FUNCTION: 0x00428CE0
void Fesl::TheaterService::FUN_00428CE0(TxnPacket *fields, const char *a, const char *b, const char *c, const char *d,
                                        const char *e)
{
    fields->Clear();
    fields->SetMessageType(0x55534552);
    fields->SetUnk28(3);
    fields->SetString("CID", a);
    fields->SetString("MAC", b);
    fields->SetString("SKU", c);
    fields->SetString("LKEY", d);
    fields->SetString("NAME", e);
}

// Builds a lobby list request and writes its filters and favorites.
// FUNCTION: 0x00428D60
void Fesl::TheaterService::FUN_00428D60(TxnPacket *out, char fav, char full, char priv, char closed, unsigned size,
                                        TagFieldReader *attrs, const char *player, const char *game,
                                        const char *playerUid, const char *gameUid)
{
    out->Clear();
    out->SetMessageType(0x4c4c5354);
    out->SetUnk28(3);
    out->SetNumber("FILTER-FAV-ONLY", fav != 0);
    out->SetNumber("FILTER-NOT-FULL", full != 0);
    out->SetNumber("FILTER-NOT-PRIVATE", priv != 0);
    out->SetNumber("FILTER-NOT-CLOSED", closed != 0);
    out->SetNumber("FILTER-MIN-SIZE", size);
    if (attrs)
        attrs->vf58(out, "FILTER-ATTR-U-", "");
    out->SetString("FAV-PLAYER", player);
    out->SetString("FAV-GAME", game);
    out->SetString("FAV-PLAYER-UID", playerUid);
    out->SetString("FAV-GAME-UID", gameUid);
}

// FUNCTION: 0x00428E50
void Fesl::TheaterService::FUN_00428E50(TxnPacket *self, int param2, int param3)
{
    self->Clear();
    self->SetMessageType(0x47444154);
    self->SetUnk28(3);
    self->SetNumber("LID", param2);
    self->SetNumber("GID", param3);
}

// FUNCTION: 0x00428E90
void Fesl::TheaterService::FUN_00428E90(TxnPacket *object, int status)
{
    switch (status)
    {
    case 0:
        object->SetString("JOIN", "O");
        break;
    case 1:
        object->SetString("JOIN", "W");
        break;
    case 2:
        object->SetString("JOIN", "C");
        break;
    }
}

// FUNCTION: 0x00428EF0
void Fesl::TheaterService::FUN_00428EF0(TxnPacket *target, int lid, int gid, int status, const LobbyLimits *limits,
                                        const ObserverCounts *counts)
{
    target->Clear();
    target->SetMessageType(0x5547414d);
    target->SetUnk28(3);
    target->SetNumber("LID", lid);
    target->SetNumber("GID", gid);
    FUN_00428E90(target, status);
    target->SetNumber("MAX-PLAYERS", limits->maxPlayers);
    target->SetNumber("B-maxObservers", limits->maxObservers);
    target->SetNumber("B-numObservers", counts->numObservers);
}

// Builds a MAGU request with LID, GID, NAME, optional B-U- attributes, JOIN status, and optional RT.
// FUNCTION: 0x00428F80
void Fesl::TheaterService::FUN_00428F80(TxnPacket *fields, unsigned lid, unsigned gid, const char *name,
                                        TagFieldReader *attrs, int status, const char *rt)
{
    fields->Clear();
    fields->SetMessageType(0x5547414d);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetString("NAME", name);
    if (attrs)
        attrs->vf58(fields, "B-U-", "");
    FUN_00428E90(fields, status);
    if (rt)
        fields->SetString("RT", rt);
}

// FUNCTION: 0x00429020
void Fesl::TheaterService::FUN_00429020(TxnPacket *fields, int lid, int gid, TagFieldReader *attrs)
{
    fields->Clear();
    fields->SetMessageType(0x55474445);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    attrs->vf58(fields, "D-", "");
}

// FUNCTION: 0x00429080
void Fesl::TheaterService::FUN_00429080(TxnPacket *fields, int lid, int gid, int pid, TagFieldReader *attrs,
                                        int hostMode)
{
    fields->Clear();
    fields->SetMessageType(0x55504c41);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetNumber("PID", pid);
    fields->SetNumber("HMO", hostMode);
    attrs->vf58(fields, "P-", "");
}

// FUNCTION: 0x00429100
void Fesl::TheaterService::FUN_00429100(TxnPacket *message, int param2, int param3, char param4)
{
    message->Clear();
    message->SetMessageType(0x55425241);
    message->SetUnk28(3);
    message->SetNumber("LID", param2);
    message->SetNumber("GID", param3);
    message->SetNumber("START", param4 != 0);
}

// FUNCTION: 0x00429160
void Fesl::TheaterService::FUN_00429160(TxnPacket *fields, int lid, int gid, unsigned port, unsigned internalPort,
                                        void *callback, __int64 *groups, unsigned count, int type, __int64 groupId)
{
    FUN_0042DB70(fields, port, internalPort, callback, groups, count, type, groupId);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
}

// FUNCTION: 0x004291C0
void Fesl::TheaterService::FUN_004291C0(TxnPacket *message, int param2, int param3)
{
    message->Clear();
    message->SetMessageType(0x45434E4C);
    message->SetUnk28(3);
    message->SetNumber("LID", param2);
    message->SetNumber("GID", param3);
}

// FUNCTION: 0x00429200
void Fesl::TheaterService::FUN_00429200(TxnPacket *msg, int lid, int gid, bool allowed, int pid, int reason)
{
    int storage[7];
    char *buf = (char *)storage;
    msg->Clear();
    msg->SetMessageType(0x45475253);
    msg->SetUnk28(3);
    msg->SetNumber("LID", lid);
    msg->SetNumber("GID", gid);
    msg->SetNumber("ALLOWED", allowed ? 1 : 0);
    msg->SetNumber("PID", pid);
    sprintf(buf, "%d", reason);
    if (!allowed)
        msg->SetString("REASON", buf);
}

// FUNCTION: 0x004292A0
void Fesl::TheaterService::FUN_004292A0(TxnPacket *fields, int lid, int gid, int pid, const FieldPair *pairs, int count)
{
    fields->Clear();
    fields->SetMessageType(0x50454e54);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetNumber("PID", pid);
    for (int i = 0; i < count; ++i)
    {
        char name[64];
        name[0] = 0;
        memset(name + 1, 0, 63);
        sprintf(name, "P-%s", pairs[i].name);
        fields->SetString(name, pairs[i].value);
    }
}

// FUNCTION: 0x00429350
void Fesl::TheaterService::FUN_00429350(TxnPacket *self, int a, int b, int c)
{
    self->Clear();
    self->SetMessageType(0x504c5654);
    self->SetUnk28(3);
    self->SetNumber("LID", a);
    self->SetNumber("GID", b);
    self->SetNumber("PID", c);
}

// FUNCTION: 0x004293B0
void Fesl::TheaterService::FUN_004293B0(TxnPacket *object, int lid, int gid)
{
    object->Clear();
    object->SetMessageType(0x5247414d);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
}

// FUNCTION: 0x004293F0
void Fesl::TheaterService::FUN_004293F0(TxnPacket *fields, unsigned lid, unsigned gid, unsigned pid, int type,
                                        const char *reason)
{
    fields->Clear();
    fields->SetMessageType(0x41425553);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    if (pid)
        fields->SetNumber("PID", pid);
    const char *s;
    switch (type)
    {
    case 1:
        s = "Language";
        break;
    case 2:
        s = "Harassment";
        break;
    case 3:
        s = "Cheating";
        break;
    case 4:
        s = "Illegal";
        break;
    case 5:
        s = "General";
        break;
    case 6:
        s = "Other";
        break;
    default:
        s = 0;
        break;
    }
    if (s)
        fields->SetString("TYPE", s);
    if (reason && strlen(reason))
        fields->SetString("REASON", reason);
}

// FUNCTION: 0x004294D0
void Fesl::TheaterService::FUN_004294D0(TxnPacket *obj, unsigned lid, unsigned gid, const __int64 *values,
                                        unsigned count, int action, unsigned timo)
{
    int buffer[64];
    obj->Clear();
    obj->SetMessageType(0x52455356);
    obj->SetUnk28(3);
    ((char *)buffer)[0] = 0;
    FUN_00420C20(values, count, (char *)buffer, 256, 59);
    obj->SetNumber("LID", lid);
    obj->SetNumber("GID", gid);
    obj->SetString("UIDS", (char *)buffer);
    obj->SetNumber("TIMO", timo);
    switch (action)
    {
    case 0:
        obj->SetString("ACTION", "HLD");
        break;
    case 1:
        obj->SetString("ACTION", "REL");
        break;
    case 2:
        obj->SetString("ACTION", "RAL");
        break;
    }
}

// FUNCTION: 0x004295B0
void Fesl::TheaterService::FUN_004295B0(TxnPacket *packet, int value)
{
    packet->Clear();
    packet->SetMessageType(0x50434e54);
    packet->SetUnk28(3);
    packet->SetNumber("LID", value);
}

// FUNCTION: 0x004295E0
void Fesl::TheaterService::FUN_004295E0(TxnPacket *p, int lid, int gid, int pid, int reason)
{
    int buffer[4];
    p->Clear();
    p->SetMessageType(0x514b434b);
    p->SetUnk28(3);
    p->SetNumber("LID", lid);
    p->SetNumber("GID", gid);
    p->SetNumber("PID", pid);
    sprintf((char *)buffer, "%d", reason);
    p->SetString("REASON", (char *)buffer);
}

// FUNCTION: 0x00429660
void Fesl::TheaterService::FUN_00429660(TxnPacket *self, int a, int b, int c)
{
    self->Clear();
    self->SetMessageType(0x44514547);
    self->SetUnk28(3);
    self->SetNumber("LID", a);
    self->SetNumber("GID", b);
    self->SetNumber("PID", c);
}

// FUNCTION: 0x004296C0
void Fesl::TheaterService::FUN_004296C0(TxnPacket *obj, unsigned lid, unsigned gid, unsigned *ids, unsigned count)
{
    int tempStorage[4];
    int queueStorage[128];
    char *temp = (char *)tempStorage;
    char *queue = (char *)queueStorage;
    obj->Clear();
    obj->SetMessageType(0x55515545);
    obj->SetUnk28(3);
    obj->SetNumber("LID", lid);
    obj->SetNumber("GID", gid);
    queue[0] = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        if (i == 0)
            sprintf(temp, "%d", ids[i]);
        else
            sprintf(temp, ",%d", ids[i]);
        strcat(queue, temp);
    }
    if (count > 0)
        obj->SetString("QUEUE", queue);
}

__forceinline Fesl::TheaterService::TheaterService(::ServiceHubImpl *hub) : HubService(hub)
{
    FUN_004238B0();
}

// Creates the lobby service for the shared hub.
// FUNCTION: 0x004297C0
Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TheaterService), 0)
                                : malloc(sizeof(Fesl::TheaterService));
    return memory ? new (memory) Fesl::TheaterService(hub) : 0;
}

inline Fesl::ServiceRegistrar::~ServiceRegistrar()
{
    Clear();
}
__forceinline Fesl::ServiceRegistrar::ServiceRegistrar() : first(0), last(0), otherFirst(0), otherLast(0)
{
}

// The members construct themselves: only their vftables and the zeroed fields of the lookup options, the
// registrar and the association parameters are written.
// FUNCTION: 0x00429830
Fesl::TitleParametersImpl::TitleParametersImpl()
{
}

// FUNCTION: 0x004298D0
void *Fesl::TitleParametersImpl::GetServerInfo()
{
    return &serverInfo;
}

// FUNCTION: 0x004298E0
void *Fesl::TitleParametersImpl::GetFrameworkParameters()
{
    return &frameworkParameters;
}

// FUNCTION: 0x004298F0
void *Fesl::TitleParametersImpl::GetAchievementManagerParameters()
{
    return &achievementManagerParameters;
}

// FUNCTION: 0x00429900
void *Fesl::TitleParametersImpl::GetAssociationManagerParameters()
{
    return &associationManagerParameters;
}

// FUNCTION: 0x00429910
void *Fesl::TitleParametersImpl::GetClubManagerParameters()
{
    return &clubManagerParameters;
}

// FUNCTION: 0x00429920
void *Fesl::TitleParametersImpl::GetGameManagerParameters()
{
    return &gameManagerParameters;
}

// FUNCTION: 0x00429930
void *Fesl::TitleParametersImpl::GetSubobject1D8()
{
    return &registrar;
}

// FUNCTION: 0x00429940 Fesl::TitleParametersImpl::~TitleParametersImpl

// FUNCTION: 0x004299C0
void Fesl::TitleParametersImpl::Dump(const char *name)
{
    Debug *log = DAT_00C1D9E8;
    log->Printf(0, DAT_00AE4158, name);
    log->Write("---------------------------------------\n");
    serverInfo.Dump();
    log->Write("\n");
    titleInfo.Dump();
    log->Write("\n");
    frameworkParameters.Dump();
    log->Write("\n");
    registrar.Dump();
    log->Write("\n");
    achievementManagerParameters.Dump();
    log->Write("\n");
    Debug *associationLog = DAT_00C1D9E8;
    associationLog->Write("  AssociationManagerParameters:\n");
    associationLog->Printf(0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n",
                           associationManagerParameters.HasRecentPlayersPresence() ? "YES" : "NO");
    log->Write("\n");
    clubManagerParameters.Dump();
    log->Write("\n");
    gameManagerParameters.Dump();
    log->Write("---------------------------------------\n");
}

// FUNCTION: 0x00429AF0 Fesl::ServiceRegistrar::`scalar deleting destructor'

namespace Fesl
{
// FUNCTION: 0x00429B20
void GameSummaryServiceRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    GameSummaryService *service = FUN_00427DB0(DAT_00C1D9E4);
    hub->services[10] = service;
}

// FUNCTION: 0x00429B40
void RankingServiceRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    RankingService *service = FUN_00428870(DAT_00C1D9E4);
    hub->services[16] = service;
}

// FUNCTION: 0x00429B60
void AchievementManagerRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    AchievementService *service = FUN_00426140(DAT_00C1D9E4);
    hub->services[1] = service;

    hub = DAT_00C1D9E4;
    AchievementManagerImpl *manager = FUN_004405D0(DAT_00C1D9E4);
    hub->managers[0] = manager;
}

static __forceinline Fesl::TelemetryManagerImpl *MakeTelemetryManager(ServiceHubImpl *hub)
{
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TelemetryManagerImpl), 0);
    else
        p = malloc(sizeof(Fesl::TelemetryManagerImpl));
    if (p)
        return new (p) Fesl::TelemetryManagerImpl(hub);
    return 0;
}

// Allocates and initializes the telemetry manager held at offset 0xd4 (managers[7]).
// FUNCTION: 0x00429B90
void TelemetryManagerRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E4->managers[7] = MakeTelemetryManager(hub);
}

} // namespace Fesl

// Splits a base64 payload into queued packets of the configured fragment size.
// FUNCTION: 0x00429C00
int TransactorImpl::FUN_00429C00(Fesl::TxnPacket *input)
{
    using Fesl::TxnPacket;
    unsigned length = input->GetLength();
    unsigned encoded = ((length + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *buf = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(encoded + 1, 0));
    if (input->HasChunks())
    {
        memset(buf, 0, encoded + 1);
        input->FormatDebugString(buf, encoded + 1);
    }
    else
        DirtySDK::Base64Encode(length, reinterpret_cast<const unsigned char *>(input->GetData()), buf);
    TxnPacket fragment(*input);
    fragment.SetFlags(transactionTransport->vf18(&fragment, 1, 1));
    unsigned size = static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())
                        ->GetPacketFragmentationSize();
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *text = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
    fragment.Reset();
    fragment.data = text;
    fragment.capacity = size;
    fragment.chunkCount = 1;
    unsigned pos = 0;
    unsigned limit = size - 32;
    encoded = ((length + 2) / 3) * 4;
    while (pos < encoded)
    {
        unsigned remaining = encoded - pos;
        char *part = pos + buf;
        unsigned n = remaining > limit ? limit : remaining;
        char saved = part[n];
        part[n] = 0;
        *text = 0;
        fragment.SetNumber("size", encoded);
        fragment.SetString("data", part);
        unsigned len = strlen(fragment.GetData()) + 1;
        void *mem = list.Append(len + sizeof(fragment));
        TxnPacket *queued = static_cast<TxnPacket *>(mem);
        *queued = fragment;
        char *data = static_cast<char *>(mem) + sizeof(TxnPacket);
        queued->Reset();
        queued->data = data;
        queued->chunkCount = 1;
        strncpy(data, fragment.GetData(), len);
        part[n] = saved;
        pos += n;
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(buf, 0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(text, 0);
    return 0;
}

// Handles a request timeout and dispatches its callback if present.
// FUNCTION: 0x00429F00
void TransactorImpl::FUN_00429F00(Fesl::PendingTransaction *transaction, int status)
{
    if (transaction)
    {
        if (transaction->response)
        {
            DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Block request\n", transaction->id);
            transaction->response->SetStatus(status);
            transaction->state = 2;
            return;
        }
        if (transaction->callback.dispatch ? 1 : (int)transaction->callback.storage.words[0])
        {
            {
                char buffer[0x100];
                Fesl::TxnPacket fields(buffer, 0x100);
                DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Nonblock request\n", transaction->id);
                transactionTransport->vf04(&fields, transaction->id);
                fields.SetStatus(status);
                transaction->Invoke(&fields);
            }
            FUN_00425060(transaction);
            return;
        }
        DAT_00C1D9E8->Printf(0, "TID %i --- ignored timeout\n", transaction->id);
        FUN_00425060(transaction);
    }
}

// Processes expired entries and records the earliest remaining deadline.
// From src/ThirdParty_Fesl/0x0042A010_FUN_0042A010.cpp
// FUNCTION: 0x0042A010
void TransactorImpl::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = transactions.mpEnd - transactions.mpBegin;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {
            Fesl::PendingTransaction *entry = &transactions.mpBegin[i];
            if (entry->state)
            {
                unsigned entryDeadline = entry->timeout;
                if (now >= entryDeadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > entryDeadline)
                        earliest = entryDeadline;
                }
            }
        }
        if (!clean)
            return;
    }
    deadline = earliest;
}

namespace Fesl
{
// FUNCTION: 0x0042A090 Fesl::UserInfoImpl::`scalar deleting destructor'

const char *UserInfoImpl::GetUnk04() const
{
    return name;
}

unsigned UserInfoImpl::GetUnkAC() const
{
    return static_cast<unsigned>(sequenceId);
}

} // namespace Fesl

// Clears the ten error cases and marks the queue empty.
// FUNCTION: 0x0042A0F0
ErrorQueue::ErrorQueue()
{
    ErrorCase *errorCase = cases;
    int count = 9;
    do
    {
        errorCase->statusCallback.Clear();
        errorCase->callback.Clear();
        errorCase->code = 0;
        errorCase->payload[0] = 0;
        errorCase->statusCallbackContext = 0;
        errorCase->size = 0;
        ++errorCase;
        --count;
    } while (count >= 0);
    this->count = -1;
}

// FUNCTION: 0x0042A150
void Fesl::HandlerMap::FUN_0042A150()
{
    FUN_00421420(buckets, bucketCount);
    FeslHandlerNode **buffer = buckets;
    count = 0;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(buffer, 0);
        else
            free(buffer);
    }
}

__forceinline Fesl::HandlerMap::~HandlerMap()
{
    FUN_0042A150();
}

// FUNCTION: 0x0042A1B0
Fesl::HandlerMap::Iterator Fesl::HandlerMap::Find(const unsigned &key)
{
    unsigned k = key;
    unsigned count = bucketCount;
    FeslHandlerNode **array = buckets;
    FeslHandlerNode **slot = &array[k % count];
    FeslHandlerNode *entry = *slot;
    while (entry)
    {
        if (k == entry->key)
            break;
        entry = entry->next;
    }
    return entry ? Iterator(entry, slot) : Iterator(array[count], &array[count]);
}

// FUNCTION: 0x0042A210
unsigned int *LowerBoundU32(unsigned int *first, unsigned int *last, const unsigned int &val)
{
    int count = last - first;
    while (count > 0)
    {
        int half = count >> 1;
        unsigned int *mid = first + half;
        if (*mid < val)
        {
            first = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}

// FUNCTION: 0x0042A250 eastl::basic_string<char,eastl::allocator>::assign
template <> eastl::string &eastl::string::assign(const char *begin, const char *finish)
{
    unsigned count = finish - begin;
    if (count <= static_cast<unsigned>(mpEnd - mpBegin))
    {
        memmove(mpBegin, begin, count);
        char *oldEnd = mpEnd;
        char *dest = mpBegin + count;
        if (dest != oldEnd)
        {
            memmove(dest, oldEnd, mpEnd - oldEnd + 1);
            mpEnd += dest - oldEnd;
        }
    }
    else
    {
        memmove(mpBegin, begin, mpEnd - mpBegin);
        append(begin + (mpEnd - mpBegin), finish);
    }
    return *this;
}

// FUNCTION: 0x0042A2D0 eastl::VectorBase<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoAllocate
template <> Fesl::PendingTransaction *FeslTransactionVectorBase::DoAllocate(FeslTransactionVectorBase::size_type n)
{
    return n ? (Fesl::PendingTransaction *)mAllocator.mOverflowAllocator.Allocate(n * sizeof(Fesl::PendingTransaction),
                                                                                  0)
             : 0;
}

// FUNCTION: 0x0042A320
int *Fesl::IntVector::FUN_0042A320(int count)
{
    if (count != 0)
    {
        unsigned int size = count * sizeof(int);
        if (DAT_00C1D9E0 == 0)
        {
            printf("no FESL allocator defined\n");
        }
        if (DAT_00C1D9E0 != 0)
            return static_cast<int *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        return static_cast<int *>(malloc(size));
    }
    return 0;
}

// FUNCTION: 0x0042A380
void Fesl::AccountService::vf64(TxnPacket *fields)
{
    char name[16];
    name[0] = 0;
    vf18(fields, name);
}

// FUNCTION: 0x0042A3A0
void Fesl::AccountService::vf0C(TxnPacket *txn, const char *password, const char *newPassword, char encrypted)
{
    vf7C(txn, password, newPassword, encrypted);
}

// FUNCTION: 0x0042A3B0
void Fesl::AccountService::vf10(TxnPacket *fields)
{
    vf80(fields);
}

// FUNCTION: 0x0042A3C0
void Fesl::AccountService::vf14(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zip, const char *country, const char *language)
{
    vf88(fields, nuid, password, optin, third, email, dob, first, last, gender, street, street2, city, state, zip,
         country, language);
}

// FUNCTION: 0x0042A3D0
void Fesl::AccountService::vf28(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                                __int64 *xuids, unsigned nxuids)
{
    vf8C(fields, ids, nids, names, nnames, xuids, nxuids);
}

// FUNCTION: 0x0042A3F0
Fesl::LegacyCommand *Fesl::AccountService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;

    LegacyCommand **entry = g_acctCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x0042A4A0
void Fesl::AccountService::vf48(TxnPacket *fields, const char *nuid, const char *password, char encrypted,
                                const char *info, const char *tos)
{
    const char *txn = g_acctCmdNuLogin.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetNumber("returnEncryptedInfo", encrypted != 0);
    if (info && *info)
    {
        fields->SetString("encryptedInfo", info);
    }
    else
    {
        fields->SetString("nuid", nuid);
        fields->SetString("password", password);
    }
    fields->SetString("macAddr", GetHub()->macAddress);
    if (tos)
        fields->SetString("tosVersion", tos);
}

// FUNCTION: 0x0042A550
void Fesl::AccountService::vf50(TxnPacket *fields, const char *nuid, const char *password, bool globalOptin,
                                bool thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuAddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin ? 1 : 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin ? 1 : 0);
    if (parentalEmail)
    {
        fields->SetString("parentalEmail", parentalEmail);
    }
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
    {
        fields->SetString("first_Name", firstName);
    }
    if (lastName)
    {
        fields->SetString("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->SetString("gender", "M");
    }
    else if (gender == 2)
    {
        fields->SetString("gender", "F");
    }
    if (street)
    {
        fields->SetString("street", street);
    }
    if (street2)
    {
        fields->SetString("street2", street2);
    }
    if (city)
    {
        fields->SetString("city", city);
    }
    if (state)
    {
        fields->SetString("state", state);
    }
    if (zipCode)
    {
        fields->SetString("zipCode", zipCode);
    }
    if (country)
    {
        fields->SetString("country", country);
    }
    if (language)
    {
        fields->SetString("language", language);
    }
    if (tosVersion)
    {
        fields->SetString("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042A710
void Fesl::AccountService::vf54(TxnPacket *fields, char *name)
{
    char *value = const_cast<char *>(g_acctCmdNuAddPersona.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("name", name);
}

// FUNCTION: 0x0042A750
void Fesl::AccountService::vf58(TxnPacket *fields, char *param2)
{
    char *p = const_cast<char *>(g_acctCmdNuDisablePersona.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", p);
    fields->SetString("name", param2);
}

// FUNCTION: 0x0042A790
void Fesl::AccountService::vf5C(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGetCountryList.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042A7C0
void Fesl::AccountService::vf1C(TxnPacket *fields, char *countryCode)
{
    char *value = const_cast<char *>(g_acctCmdNuGetTos.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    if (countryCode != 0)
    {
        fields->SetString("countryCode", countryCode);
    }
}

// FUNCTION: 0x0042A810
void Fesl::AccountService::vf20(TxnPacket *fields, int expires, char **attributes, unsigned count)
{
    int local_30[12];
    char *txn = const_cast<char *>(g_acctCmdNuCreateEncryptedToken.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetNumber("expires", expires);
    fields->SetNumber("attributes.[]", count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf((char *)local_30, "attributes.%u.name", i);
        fields->SetString((char *)local_30, attributes[i * 2]);
        sprintf((char *)local_30, "attributes.%u.value", i);
        fields->SetString((char *)local_30, attributes[i * 2 + 1]);
    }
}

// FUNCTION: 0x0042A8D0
void Fesl::AccountService::vf60(TxnPacket *fields, const char *name, const char **keywords, int count,
                                int maxSuggestions)
{
    int keybuf[8];
    char *key = (char *)keybuf;
    char *txn = const_cast<char *>(g_acctCmdNuSuggestPersonas.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("name", name);
    fields->SetNumber("maxSuggestions", maxSuggestions);
    for (int i = 0; i < count; i++)
    {
        sprintf(key, "keywords.%d", i);
        fields->SetString(key, keywords[i]);
    }
    fields->SetNumber("keywords.[]", count);
}

// FUNCTION: 0x0042A980
void Fesl::AccountService::vf7C(TxnPacket *fields, const char *password, const char *newPassword, char encrypted)
{
    char *txn = const_cast<char *>(g_acctCmdNuUpdatePassword.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("password", password);
    fields->SetString("newPassword", newPassword);
    fields->SetNumber("returnEncryptedInfo", encrypted != 0);
}

// FUNCTION: 0x0042A9F0
void Fesl::AccountService::vf4C(TxnPacket *fields, const char *name)
{
    const char *value = g_acctCmdNuLoginPersona.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("name", name);
}

// FUNCTION: 0x0042AA30
void Fesl::AccountService::vf80(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdNuGetAccount.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042AA60
void Fesl::AccountService::vf84(TxnPacket *fields, char *nuid, char *password)
{
    char *txn = const_cast<char *>(g_acctCmdNuGetAccountByNuid.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
}

// FUNCTION: 0x0042AAB0
void Fesl::AccountService::vf18(TxnPacket *fields, char *param2)
{
    char *p = const_cast<char *>(g_acctCmdNuGetPersonas.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", p);
    fields->SetString("namespace", param2);
}

// FUNCTION: 0x0042AAF0
void Fesl::AccountService::vf88(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zip, const char *country, const char *language)
{
    const char *txn = g_acctCmdNuUpdateAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", optin != 0);
    fields->SetNumber("thirdPartyOptin", third != 0);
    if (email)
        fields->SetString("parentalEmail", email);
    if (dob)
    {
        fields->SetNumber("DOBDay", dob->day);
        fields->SetNumber("DOBMonth", dob->month);
        fields->SetNumber("DOBYear", dob->year);
    }
    if (first)
        fields->SetString("first_Name", first);
    if (last)
        fields->SetString("last_Name", last);
    if (gender == 3)
        fields->SetString("gender", "M");
    else if (gender == 2)
        fields->SetString("gender", "F");
    if (street)
        fields->SetString("street", street);
    if (street2)
        fields->SetString("street2", street2);
    if (city)
        fields->SetString("city", city);
    if (state)
        fields->SetString("state", state);
    if (zip)
        fields->SetString("zipCode", zip);
    if (country)
        fields->SetString("country", country);
    if (language)
        fields->SetString("language", language);
}

// FUNCTION: 0x0042ACA0
void Fesl::AccountService::vf38(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGameSpyPreAuth.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042ACD0
void Fesl::AccountService::vf68(TxnPacket *fields, const char *unused, const char *tosVersion, const char *macAddr)
{
    char *value = const_cast<char *>(g_acctCmdNuXBL360Login.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("macAddr", macAddr);
    fields->SetString("consoleId", "012345678");
    if (tosVersion != 0)
        fields->SetString("tosVersion", tosVersion);
}

// FUNCTION: 0x0042AD40
void Fesl::AccountService::vf6C(TxnPacket *fields, int unused, const char *nuid, const char *password, char globalOptin,
                                char thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuXBL360AddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin != 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
    {
        fields->SetString("parentalEmail", parentalEmail);
    }
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
    {
        fields->SetString("first_Name", firstName);
    }
    if (lastName)
    {
        fields->SetString("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->SetString("gender", "M");
    }
    else if (gender == 2)
    {
        fields->SetString("gender", "F");
    }
    if (street)
    {
        fields->SetString("street", street);
    }
    if (street2)
    {
        fields->SetString("street2", street2);
    }
    if (city)
    {
        fields->SetString("city", city);
    }
    if (state)
    {
        fields->SetString("state", state);
    }
    if (zipCode)
    {
        fields->SetString("zipCode", zipCode);
    }
    if (country)
    {
        fields->SetString("country", country);
    }
    if (language)
    {
        fields->SetString("language", language);
    }
    if (tosVersion)
    {
        fields->SetString("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042AF00
void Fesl::AccountService::vf70(TxnPacket *fields, const unsigned char *a, int b, const char *c, const char *d)
{
    char *value = const_cast<char *>(g_acctCmdNuPS3Login.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetBinary("ticket", a, b);
    fields->SetString("macAddr", d);
    fields->SetString("consoleId", "012345678");
    if (c)
        fields->SetString("tosVersion", c);
}

// FUNCTION: 0x0042AF80
void Fesl::AccountService::vf74(TxnPacket *fields, unsigned char *ticket, int count, const char *nuid,
                                const char *password, char globalOptin, char thirdPartyOptin, const char *parentalEmail,
                                FeslDate *dob, const char *firstName, const char *lastName, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zipCode, const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuPS3AddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetBinary("ticket", ticket, count);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin != 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
        fields->SetString("parentalEmail", parentalEmail);
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
        fields->SetString("first_Name", firstName);
    if (lastName)
        fields->SetString("last_Name", lastName);
    if (gender == 3)
        fields->SetString("gender", "M");
    else if (gender == 2)
        fields->SetString("gender", "F");
    if (street)
        fields->SetString("street", street);
    if (street2)
        fields->SetString("street2", street2);
    if (city)
        fields->SetString("city", city);
    if (state)
        fields->SetString("state", state);
    if (zipCode)
        fields->SetString("zipCode", zipCode);
    if (country)
        fields->SetString("country", country);
    if (language)
        fields->SetString("language", language);
    if (tosVersion)
        fields->SetString("tosVersion", tosVersion);
}

// FUNCTION: 0x0042B160
void Fesl::AccountService::vf78(TxnPacket *fields, const unsigned char *a, int b)
{
    char *value = const_cast<char *>(g_acctCmdNuGetAccountByPS3Ticket.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetBinary("ticket", a, b);
}

// FUNCTION: 0x0042B1B0
void Fesl::AccountService::vf30(TxnPacket *fields, const char *name, int searchType, char retrieve, int chunkSize)
{
    const char *txn = g_acctCmdNuSearchOwners.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("screenName", name);
    fields->SetNumber("searchType", searchType);
    fields->SetNumber("retrieveUserIds", retrieve != 0);
    if (chunkSize > 0)
        fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042B230
void Fesl::AccountService::vf90(TxnPacket *fields, const char *nuid, const char *password, const char *encrypted,
                                const char *key, const char *product)
{
    const char *txn = g_acctCmdNuEntitleGame.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    if (product && *product)
        fields->SetString("productId", product);
    if (encrypted && *encrypted)
    {
        fields->SetString("encryptedInfo", encrypted);
        return;
    }
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
}

// FUNCTION: 0x0042B2D0
void Fesl::AccountService::vf44(TxnPacket *fields, const char *key, const char *productId)
{
    char *txn = const_cast<char *>(g_acctCmdNuEntitleUser.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    if (productId && *productId)
    {
        fields->SetString("productId", productId);
    }
}

// FUNCTION: 0x0042B330
void Fesl::AccountService::vf34(TxnPacket *fields)
{
    char *value = const_cast<char *>(g_acctCmdGetTelemetryToken.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
}

// FUNCTION: 0x0042B360
void Fesl::AccountService::vf2C(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGetLockerURL.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042B390
void Fesl::AccountService::vf8C(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                                __int64 *xuids, unsigned nxuids)
{
    struct Buffer32
    {
        int data[8];
    } value;
    struct Buffer256
    {
        int data[64];
    } key;
    const char *txn = g_acctCmdNuLookupUserInfo.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    if (nids > 0)
    {
        if (nnames > 0 || nxuids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nids);
        for (unsigned i = 0; i < nids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userId", i);
            sprintf((char *)&value, "%I64d", ids[i]);
            fields->SetString((char *)&key, (char *)&value);
        }
    }
    if (nnames > 0)
    {
        if (nids > 0 || nxuids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nnames);
        for (unsigned i = 0; i < nnames; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userName", i);
            fields->SetString((char *)&key, names[i]);
        }
    }
    if (nxuids > 0)
    {
        if (nnames > 0 || nids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nxuids);
        for (unsigned i = 0; i < nxuids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.xuid", i);
            sprintf((char *)&value, "%I64d", xuids[i]);
            fields->SetString((char *)&key, (char *)&value);
        }
    }
    return;
error:
    fields->SetStatus(0x15);
}

// FUNCTION: 0x0042B560
void Fesl::AccountService::vf24(TxnPacket *fields, unsigned *ids, unsigned count, const char **names,
                                unsigned nameCount)
{
    int valueBuffer[8];
    int keyBuffer[64];
    char *value = (char *)valueBuffer;
    char *key = (char *)keyBuffer;
    const char *txn = g_acctCmdNuLookupUserInfo.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    if (count > 0)
    {
        if (nameCount > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->SetNumber("userInfo.[]", count);

        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "userInfo.%i.userId", i);
            sprintf(value, "%I64d", *(__int64 *)(ids + i * 4 + 2));
            fields->SetString(key, value);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->SetString(key, (const char *)ids[i * 4]);
        }
    }
    if (nameCount > 0)
    {
        if (count > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->SetNumber("userInfo.[]", nameCount);
        for (unsigned i = 0; i < nameCount; ++i)
        {
            sprintf(key, "userInfo.%i.userName", i);
            fields->SetString(key, names[i * 2 + 1]);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->SetString(key, names[i * 2]);
        }
    }
}

// Adds entitlement and date fields to the request.
// FUNCTION: 0x0042B6D0
void Fesl::AccountService::FUN_0042B6D0(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                        bool global, const char *status, const char *group, const char *catalog,
                                        const char *product, FeslDate *start, FeslDate *end)
{
    char text[32];
    if (id && *id)
        fields->SetString("entitlementId", id);
    if (tag && *tag)
        fields->SetString("entitlementTag", tag);
    if (userId)
    {
        if (master)
        {
            sprintf(text, "%I64d", userId);
            fields->SetString("masterUserId", text);
        }
        else
        {
            sprintf(text, "%I64d", userId);
            fields->SetString("userId", text);
        }
    }
    fields->SetNumber("global", global != 0);
    if (status && *status)
        fields->SetString("status", status);
    if (group && *group)
        fields->SetString("groupName", group);
    if (catalog && *catalog)
        fields->SetString("productCatalog", catalog);
    if (product && *product)
        fields->SetString("productId", product);
    if (start)
    {
        text[0] = 0;
        start->ToString(text, 25);
        fields->SetString("grantStartDate", text);
    }
    if (end)
    {
        text[0] = 0;
        end->ToString(text, 25);
        fields->SetString("grantEndDate", text);
    }
}

// Creates the account service for the shared hub.
// FUNCTION: 0x0042B840 Fesl::AccountService::`scalar deleting destructor'

__forceinline Fesl::AccountService::AccountService(ServiceHubImpl *hub) : HubService(hub)
{
    FUN_004216B0();
}

// FUNCTION: 0x0042B8B0
Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AccountService), 0)
                                : malloc(sizeof(Fesl::AccountService));
    return memory ? new (memory) Fesl::AccountService(hub) : 0;
}

namespace Fesl
{
// FUNCTION: 0x0042B920
__int64 TagFieldReader::vf38(const char *key, __int64 fallback)
{
    char fullKey[128];
    _snprintf(fullKey, 0x80, "%s%s%s", prefix, key, suffix);
    return owner->GetNumber64(fullKey, fallback);
}

// FUNCTION: 0x0042B980
void AchievementService::FUN_0042B980(TxnPacket *fields, const AchievementService::Owner *owners, unsigned count,
                                      const char *name, const char *metadata)
{
    char value[32];
    char countName[64];
    char itemName[64];
    sprintf(countName, "%s.[]", name);
    fields->SetNumber(countName, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(itemName, "%s.%d", name, i);
        sprintf(value, "%I64d", owners[i].id);
        fields->SetString(itemName, value);
    }
    if (count > 0)
        fields->SetNumber(metadata, owners->type);
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0042BA50_FUN_0042BA50.cpp
// FUNCTION: 0x0042BA50
void Fesl::AchievementService::FUN_0042BA50(TxnPacket *fields, DateRange *range, const char *startKey,
                                            const char *endKey)
{
    char buf[28];
    buf[0] = 0;
    range->start.ToString(buf, 25);
    fields->SetString(startKey, buf);
    buf[0] = 0;
    range->end.ToString(buf, 25);
    fields->SetString(endKey, buf);
}

namespace Fesl
{
// FUNCTION: 0x0042BAC0
void AchievementService::FUN_0042BAC0(TxnPacket *fields, const AchievementService::Owner *owner, const char **names,
                                      unsigned count, const AchievementService::Source *source)
{
    char buffer[32];
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (source)
    {
        fields->SetString("sourceType", source->type);
        sprintf(buffer, "%I64d", source->id);
        fields->SetString("sourceId", buffer);
    }
}

// FUNCTION: 0x0042BB70
void AchievementService::GetOwnerAchievements(TxnPacket *fields, const Owner *owners, unsigned ownerCount,
                                              const char **names, unsigned nameCount, unsigned chunkSize)
{
    const char *txn = g_achiCmdGetOwnerAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BBF0
void AchievementService::GetOwnerAchievementsByGroup(TxnPacket *fields, const Owner *owners, unsigned ownerCount,
                                                     const char **names, unsigned nameCount, unsigned chunkSize)
{
    const char *txn = g_achiCmdGetOwnerAchievementsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BC70
void AchievementService::GetAchievementHistories(TxnPacket *fields, const Owner *owner, const char **names,
                                                 unsigned count, DateRange *range, unsigned chunkSize)
{
    char buffer[32];
    const char *txn = g_achiCmdGetAchievementHistories.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BD30
void AchievementService::GetAchievementHistoriesByGroup(TxnPacket *fields, const Owner *owner, const char **names,
                                                        unsigned count, DateRange *range, unsigned chunkSize)
{
    char buffer[32];
    const char *txn = g_achiCmdGetAchievementHistoriesByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BDF0
void AchievementService::SetAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                         const Source *source)
{
    const char *txn = g_achiCmdSetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE40
void AchievementService::UnsetAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                           const Source *source)
{
    const char *txn = g_achiCmdUnsetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE90
void AchievementService::SynchAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdSynchAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BF20
void AchievementService::EvalAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdEvalAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BFB0
void AchievementService::EvalAchievementsByGroup(TxnPacket *fields, const Owner *owner, const char **names,
                                                 unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdEvalAchievementsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

::TransactorImpl *AchievementService::vf00()
{
    return GetHub()->feslTransactor;
}

} // namespace Fesl

// FUNCTION: 0x0042C040
void FUN_0042C040(Fesl::Allocator::AllocFn allocFn, Fesl::Allocator::FreeFn freeFn)
{
    Fesl::Allocator::Init(allocFn, freeFn);
}

// Folded virtual methods on Fesl::AllocatorImpl.
void Fesl::AllocatorImpl::SetAllocFunction(void *(__cdecl *allocFn)(unsigned size, const char *what, int flags))
{
    pAllocFn = allocFn;
}

void Fesl::AllocatorImpl::SetFreeFunction(void(__cdecl *freeFn)(void *p, int flags))
{
    pFreeFn = freeFn;
}

int Fesl::AllocatorImpl::vf03()
{
    return 0;
}

int Fesl::AllocatorImpl::vf04()
{
    return 0;
}

void Fesl::AllocatorImpl::vf05(int)
{
}

void Fesl::AllocatorImpl::vf06(int)
{
}

// From src/ThirdParty_Fesl/0x0042C050_FUN_0042C050.cpp
// FUNCTION: 0x0042C050
void FeslHandler::HandleHelloResponse(Fesl::TxnPacket *fields)
{
    FeslState *state = (FeslState *)wrapper.f3();
    if (fields->GetStatusValue() == 0)
    {
        Fesl::HelloResponse context(fields);
        DAT_00C1DA20->SetServerTime(&context.currentTime);
        FeslConnection *connection = state->connection;
        connection->f5(context.theaterIp, context.theaterPort);
        connection->f6(context.messengerIp, context.messengerPort);
        Fesl::DomainPartition remap;
        remap.components[0][0] = 0;
        remap.components[1][0] = 0;
        remap.components[2][0] = 0;
        remap.Parse("");
        FUN_00422CF0(&remap, fields);
        state->connection->f10(remap.components[0]);
        state->timer->f6(context.timeout * 1000);
        if (enabled && !initialized)
        {
            FeslRoot *root = f0();
            FeslManager *m = root->manager;
            m->f2(4, 0);
        }
        char local[32] = {0};
        char utc[32] = {0};
        char diff[65] = {0};
        DAT_00C1DA20->GetLocalServerTime()->ToString(local, 32);
        DAT_00C1DA20->GetServerTime()->ToString(utc, 32);
        sprintf(diff, "%I64d", DAT_00C1DA20->vf30());
        DAT_00C1D9E8->Printf(128, "Adjusted Local Time (Local Timezone): %s\n", local);
        DAT_00C1D9E8->Printf(128, "Adjusted Local Time (Server Timezone, UTC): %s\n", utc);
        DAT_00C1D9E8->Printf(128, "Time Difference (Seconds): %s\n", diff);
        initialized = true;
    }
    else
        DAT_00C1DA20->ReportError(fields->GetStatusValue(), 2, 5, "Hello txn is in error.");
}

// From src/ThirdParty_Fesl/0x0042C2B0_FUN_0042C2B0.cpp
// FUNCTION: 0x0042C2B0
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object)
{
    object->HandleHelloResponse(static_cast<Fesl::TxnPacket *>(arg));
}

// From src/ThirdParty_Fesl/0x0042C2C0_FUN_0042C2C0.cpp
// FUNCTION: 0x0042C2C0
void __cdecl FUN_0042C2C0(void *value, void *userData)
{
    static_cast<Fesl::SystemService *>(userData)->HandleMemCheck(static_cast<Fesl::TxnPacket *>(value));
}

// FUNCTION: 0x0042C2D0
void FUN_0042C2D0()
{
    Fesl::Debug::Init();
}

bool Fesl::DebugImpl::HasOutputCallback() const
{
    return outputCallback ? true : false;
}

// The service interface's first slot is shared with the account service's (0x00428460).
TransactorImpl *Fesl::RankingService::vf00()
{
    return GetHub()->feslTransactor;
}

// FUNCTION: 0x0042C2E0
void FUN_0042C2E0(Fesl::TxnPacket *request, const char *prefix, Fesl::StatValue *stats, unsigned count)
{
    int keyStorage[16];
    int valueStorage[16];
    char *key = (char *)keyStorage;
    char *value = (char *)valueStorage;
    sprintf(key, "%ss.[]", prefix);
    request->SetNumber(key, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(key, "%ss.%d.ut", prefix, i);
        request->SetNumber(key, stats[i].type);
        sprintf(key, "%ss.%d.k", prefix, i);
        request->SetString(key, stats[i].name);
        sprintf(key, "%ss.%d.v", prefix, i);
        sprintf(value, "%.4f", (double)stats[i].value);
        request->SetString(key, value);
        sprintf(key, "%ss.%d.t", prefix, i);
        request->SetString(key, stats[i].text);
        sprintf(key, "%ss.%d.pt", prefix, i);
        FUN_004277E0(request, key, stats[i].flags);
    }
}

// Restores the base table and empties the handler map (the scalar deleting destructor expands it inline).
// FUNCTION: 0x0042C420
Fesl::StateMachine::~StateMachine()
{
}

// FUNCTION: 0x0042C430
void Fesl::StateMachine::EnterState(unsigned key, const void *arg)
{
    if (activeHandler)
    {
        unk28 = activeHandler->key;
        activeHandler->OnDeactivate(key);
        activeHandler = 0;
    }
    unsigned saved = key;
    HandlerMap *map = &table;
    HandlerMap::Iterator result = map->Find(saved);
    ConnectionStateHandler *handler =
        result.entry == map->buckets[map->bucketCount] ? 0 : static_cast<ConnectionStateHandler *>(result.entry->value);
    activeHandler = handler;
    if (handler)
        handler->OnActivate(arg);
}

// FUNCTION: 0x0042C4A0
void Fesl::GameSummaryService::AddGameSummary(TxnPacket *fields, const char *sessionId, const GameInfo *game,
                                              const Attributes *attributes)
{
    const char *txn = g_gsumCmdAddGameSummary.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ranked", game->ranked != 0);
    fields->SetNumber("clan", game->clan != 0);
    fields->SetNumber("rounds", 1);
    fields->SetNumber("secondsPerRound", game->secondsPerRound);
    fields->SetNumber("gameDuration", game->gameDuration);
    fields->SetString("venueId", game->venueId);
    fields->SetString("gameMode", game->gameMode);
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, 0, 0);
}

// FUNCTION: 0x0042C580
void Fesl::GameSummaryService::AddTeamInfo(TxnPacket *fields, const char *sessionId, const TeamInfo *team,
                                           const Attributes *attributes)
{
    const char *txn = g_gsumCmdAddTeamInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetString("teamId", team->teamId);
    fields->SetNumber("numPlayers", team->numPlayers);
    fields->SetNumber("score", team->score);
    fields->SetNumber("teamPosition", team->teamPosition);
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, 0, 0);
}

// FUNCTION: 0x0042C620
void Fesl::GameSummaryService::AddPlayerInfo(TxnPacket *fields, const char *sessionId, const PlayerInfo *player,
                                             const Attributes *attributes)
{
    int storage[8];
    int timeStorage[8];
    char *buffer = (char *)storage;
    char *time = (char *)timeStorage;
    GameSummaryField finish;
    const char *txn = g_gsumCmdAddPlayerInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    sprintf(buffer, "%I64d", player->userId);
    fields->SetString("userId", buffer);
    fields->SetString("teamId", player->teamId);
    sprintf(buffer, "%I64d", player->clanId);
    fields->SetString("clanId", buffer);
    fields->SetNumber("host", player->host != 0);
    fields->SetNumber("playNow", player->playNow != 0);
    fields->SetNumber("invite", player->invite != 0);
    fields->SetNumber("playerPosition", player->playerPosition);
    fields->SetNumber("disconnectPoint", 0);
    fields->SetNumber("score", player->score);
    fields->SetNumber("timePlayed", player->finishTime - player->startTime);
    fields->SetString("outcome", player->outcome);
    const char *key = g_gsumFinishTimeKey;
    sprintf(time, "%u", player->finishTime);
    finish.key = key;
    finish.value = time;
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, &finish, 1);
}

// FUNCTION: 0x0042C7B0
void Fesl::GameSummaryService::AddGameEvents(TxnPacket *fields, const char *sessionId, const Event *events,
                                             const Attributes *attributes, unsigned count)
{
    int storage[16], valueStorage[8], attrStorage[8];
    char *buf = (char *)storage;
    char *value = (char *)valueStorage;
    char *attr = (char *)attrStorage;
    const char *txn = g_gsumCmdAddGameEvents.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("events.[]", count);
    unsigned i = 0;
    if (i < count)
    {
        const Event *event = events;
        do
        {
            sprintf(buf, "events.%d.userId", i);
            sprintf(value, "%I64d", event->userId);
            fields->SetString(buf, value);
            sprintf(buf, "events.%d.eventType", i);
            fields->SetString(buf, event->type);
            sprintf(buf, "events.%d.eventTime", i);
            fields->SetNumber(buf, event->time);
            sprintf(attr, "events.%d.attributes", i);
            WriteAttributes(fields, attr, attributes[i].fields, attributes[i].count, 0, 0);
            ++i;
            ++event;
        } while (i < count);
    }
}

// FUNCTION: 0x0042C910
void Fesl::GameSummaryService::AddStats(TxnPacket *fields, const char *sessionId, const StatOwner *owner,
                                        StatValue *stats, unsigned count)
{
    int storage[8];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdAddStats.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ownerType", owner->type);
    sprintf(buffer, "%I64d", owner->persona);
    fields->SetString("ownerId", buffer);
    FUN_0042C2E0(fields, "", stats, count);
}

// FUNCTION: 0x0042C9B0
void Fesl::GameSummaryService::AddAchievements(TxnPacket *fields, const char *sessionId, const StatOwner *owner,
                                               const char **achievements, unsigned count)
{
    int storage[16];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdAddAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ownerType", owner->type);
    sprintf(buffer, "%I64d", owner->persona);
    fields->SetString("ownerId", buffer);
    fields->SetNumber("achievements.[]", count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(buffer, "achievements.%d", i);
        fields->SetString(buffer, achievements[i]);
    }
}

// FUNCTION: 0x0042CA80
void Fesl::GameSummaryService::GetGameHistory(TxnPacket *fields, unsigned maxGames, int ranked, int clan,
                                              const char *venueId, const char *gameMode, const HistoryPlayer *players,
                                              unsigned playerCount, const HistoryTeam *teams, unsigned teamCount,
                                              const GameSummaryField *attributes, unsigned attributeCount)
{
    const char *txn = g_gsumCmdGetGameHistory.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetNumber("maxGames", maxGames);
    const char *values[3] = {"no", "yes", "any"};
    fields->SetString("ranked", values[ranked]);
    fields->SetString("clan", values[clan]);
    fields->SetString("venueId", venueId);
    fields->SetString("gameMode", gameMode);
    fields->SetNumber("players.[]", playerCount);
    int valueStorage[8];
    int keyStorage[16];
    char *value = (char *)valueStorage;
    char *key = (char *)keyStorage;
    for (unsigned i = 0; i < playerCount; ++i, ++players)
    {
        sprintf(key, "players.%d.userId", i);
        sprintf(value, "%I64d", players->userId);
        fields->SetString(key, value);
        sprintf(key, "players.%d.clubId", i);
        sprintf(value, "%I64d", players->clubId);
        fields->SetString(key, value);
    }
    fields->SetNumber("teams.[]", teamCount);
    for (unsigned j = 0; j < teamCount; ++j, ++teams)
    {
        sprintf(key, "teams.%d.teamId", j);
        fields->SetString(key, teams->teamId);
        sprintf(key, "teams.%d.clubId", j);
        sprintf(value, "%I64d", teams->clubId);
        fields->SetString(key, value);
    }
    fields->SetNumber("chunkSize", 20);
    WriteAttributes(fields, "attributes", attributes, attributeCount, 0, 0);
}

// FUNCTION: 0x0042CCB0
void Fesl::GameSummaryService::GetPlayerInfo(TxnPacket *fields, const char *gameId, __int64 userId, bool includeStats)
{
    int storage[8];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdGetPlayerInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("gameId", gameId);
    sprintf(buffer, "%I64d", userId);
    fields->SetString("userId", buffer);
    fields->SetNumber("includeStats", includeStats ? 1 : 0);
}

// FUNCTION: 0x0042CD40
void Fesl::RankingService::UpdateStats(TxnPacket *fields, StatUpdate *updates, unsigned count)
{
    int id[8], key[16], prefix[16];
    const char *value = g_rankCmdUpdateStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", value);
    unsigned i = 0;
    if (count > 0)
    {
        StatUpdate *update = updates;
        do
        {
            StatOwner owner = update->owner;
            if (owner.persona)
            {
                sprintf((char *)key, "u.%d.o", i);
                sprintf((char *)id, "%I64d", owner.persona);
                fields->SetString((char *)key, (char *)id);
                sprintf((char *)key, "u.%d.ot", i);
                fields->SetNumber((char *)key, owner.type);
            }
            sprintf((char *)prefix, "u.%d.", i);
            FUN_0042C2E0(fields, (char *)prefix, update->stats, update->count);
            ++i;
            ++update;
        } while (i < count);
    }
    fields->SetNumber("u.[]", count);
}

// FUNCTION: 0x0042CE70
void Fesl::RankingService::WriteOwners(TxnPacket *fields, const StatOwner *owners, unsigned count)
{
    int keyStorage[8];
    int valueStorage[8];
    char *key = (char *)keyStorage;
    char *value = (char *)valueStorage;
    fields->SetNumber("owners.[]", count);
    if (owners)
    {
        for (unsigned i = 0; i < count; ++i, ++owners)
        {
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners->persona);
            fields->SetString(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            fields->SetNumber(key, owners->type);
        }
    }
}

// FUNCTION: 0x0042CF20
void Fesl::RankingService::WriteOwnerQuery(TxnPacket *fields, const StatOwner *owner, const char **keys,
                                           unsigned keyCount, unsigned periodId, int periodPast)
{
    int storage[8];
    char *buffer = (char *)storage;
    if (owner)
    {
        sprintf(buffer, "%I64d", owner->persona);
        fields->SetString("owner", buffer);
        fields->SetNumber("ownerType", owner->type);
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042CFC0
void Fesl::RankingService::GetStats(TxnPacket *fields, const StatOwner *owner, const char **keys, unsigned keyCount,
                                    unsigned periodId, int periodPast)
{
    const char *txn = g_rankCmdGetStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwnerQuery(fields, owner, keys, keyCount, periodId, periodPast);
}

// FUNCTION: 0x0042D020
void Fesl::RankingService::GetStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                             const char **keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    fields->SetNumber("owners.[]", ownerCount);
    if (owners)
    {
        for (unsigned i = 0; i < ownerCount; ++i)
        {
            int keyStorage[8];
            int valueStorage[8];
            char *key = (char *)keyStorage;
            char *value = (char *)valueStorage;
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners[i].persona);
            fields->SetString(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            fields->SetNumber(key, owners[i].type);
        }
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D110
void Fesl::RankingService::GetRankedStats(TxnPacket *fields, const StatOwner *owner, const RankedKey *keys,
                                          unsigned keyCount, unsigned periodId, int periodPast)
{
    int storage[8];
    const char *txn = g_rankCmdGetRankedStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    if (owner)
    {
        sprintf((char *)storage, "%I64d", owner->persona);
        fields->SetString("owner", (char *)storage);
        fields->SetNumber("ownerType", owner->type);
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    WriteRankedKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D1D0
void Fesl::RankingService::GetRankedStats(TxnPacket *fields, const StatOwner *owner, const char **keys,
                                          unsigned keyCount, unsigned periodId, int periodPast)
{
    const char *txn = g_rankCmdGetRankedStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwnerQuery(fields, owner, keys, keyCount, periodId, periodPast);
}

// FUNCTION: 0x0042D230
void Fesl::RankingService::GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                                   const RankedKey *keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetRankedStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwners(fields, owners, ownerCount);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteRankedKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D2A0
void Fesl::RankingService::GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                                   const char **keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetRankedStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwners(fields, owners, ownerCount);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteKeys(fields, keys, keyCount);
}

// From src/ThirdParty_Fesl/0x0042D310_ServiceHubImpl_Idle.cpp
// FUNCTION: 0x0042D310
void ServiceHubImpl::Idle()
{
    Fesl::CriticalSection &clock = DAT_00BF1DD4;
    clock.Enter();
    unsigned now = clock.GetTickCount();
    unsigned elapsed = now - lastIdleTick;
    if (elapsed > 10000 && lastIdleTick > 0)
        DAT_00C1D9E8->Printf(0, "ServiceHubImpl::Idle starved - %d ms\n", elapsed);
    lastIdleTick = now;
    FUN_00428900();
    Fesl::IdleListener **p = listeners;
    for (int i = 16; i; ++p, --i)
        if (*p)
        {
            unsigned tick = clock.GetTickCount();
            (*p)->Idle(tick);
        }
    clock.Leave();
}

// Asks the account service for a telemetry token (the reply goes to FUN_004236F0).
template <>
inline Fesl::MemberCallback::MemberCallback(Fesl::TelemetryManagerImpl *owner,
                                            void (Fesl::TelemetryManagerImpl::*callback)(Fesl::TxnPacket *, int))
{
    Init(FUN_00431FA0, owner, &callback, sizeof(callback));
}

// FUNCTION: 0x0042D3B0
void Fesl::TelemetryManagerImpl::vf10()
{
    char buffer[0x100];
    TxnPacket request(buffer, 0x100);
    static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf34(&request);
    void (TelemetryManagerImpl::*method)(TxnPacket *, int) = &TelemetryManagerImpl::FUN_004236F0;
    TransactorImpl *transactor = static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
}

// Initializes a Fesl request with game and player filters.
// From src/ThirdParty_Fesl/0x0042D4B0_FUN_0042D4B0.cpp
// FUNCTION: 0x0042D4B0
void Fesl::TheaterService::FUN_0042D4B0(TxnPacket *p, unsigned lid, int type, bool fav, bool full, bool priv,
                                        bool closed, unsigned minsize, void *attrs, const char *player,
                                        const char *game, int gid, unsigned count, const char *playeruid,
                                        const char *gameuid)
{
    p->Clear();
    p->SetMessageType(0x474c5354);
    p->SetUnk28(3);
    p->SetNumber("LID", lid);
    switch (type)
    {
    case 0:
        p->SetString("TYPE", "G");
        break;
    case 1:
        p->SetString("TYPE", "P");
        break;
    }
    p->SetNumber("FILTER-FAV-ONLY", fav != 0);
    p->SetNumber("FILTER-NOT-FULL", full != 0);
    p->SetNumber("FILTER-NOT-PRIVATE", priv != 0);
    p->SetNumber("FILTER-NOT-CLOSED", closed != 0);
    p->SetNumber("FILTER-MIN-SIZE", minsize);
    if (attrs)
        static_cast<TagFieldReader *>(attrs)->vf58(p, "FILTER-ATTR-U-", "");
    p->SetString("FAV-PLAYER", player);
    p->SetString("FAV-GAME", game);
    if (gid > 0)
        p->SetNumber("GID", gid);
    p->SetNumber("COUNT", count);
    p->SetString("FAV-PLAYER-UID", playeruid);
    p->SetString("FAV-GAME-UID", gameuid);
}

// FUNCTION: 0x0042D600
void Fesl::TheaterService::FUN_0042D600(TxnPacket *object, const char *user, int type)
{
    object->Clear();
    object->SetMessageType(0x47444154);
    object->SetUnk28(3);
    object->SetString("USER", user);
    switch (type)
    {
    case 0:
        object->SetString("TYPE", "G");
        break;
    case 1:
        object->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042D670
void Fesl::TheaterService::FUN_0042D670(TxnPacket *msg, __int64 uid, int type)
{
    char buf[32];
    msg->Clear();
    msg->SetMessageType(0x47444154);
    msg->SetUnk28(3);
    sprintf((char *)buf, "%I64d", uid);
    msg->SetString("UID", (char *)buf);
    switch (type)
    {
    case 0:
        msg->SetString("TYPE", "G");
        break;
    case 1:
        msg->SetString("TYPE", "P");
        break;
    }
}

// Builds game session fields in a FESL object.
// From src/ThirdParty_Fesl/0x0042D700_FUN_0042D700.cpp
// FUNCTION: 0x0042D700
void Fesl::TheaterService::FUN_0042D700(TxnPacket *out, const GameRequest *p, unsigned port)
{
    out->Clear();
    out->SetMessageType(0x4347414d);
    out->SetUnk28(3);
    out->SetNumber("LID", p->lid);
    out->SetNumber("RESERVE-HOST", p->reserveHost != 0);
    out->SetString("NAME", p->name);
    out->SetNumber("PORT", port);
    switch (
        static_cast<GameManagerParametersImpl *>(DAT_00C1DA08->GetGameManagerParameters())->GetDedicatedServerType())
    {
    case 2:
        out->SetNumber("SG-PORT", p->sgPort);
        out->SetString("SID", p->sid);
        break;
    case 3:
        out->SetNumber("XLSP-PORT", p->xlspPort);
        out->SetString("XLSP-NAME", p->xlspName);
        break;
    }
    out->SetString("HTTYPE", p->httype == 0 ? "A" : "D");
    switch (p->type)
    {
    case 0:
        out->SetString("TYPE", "G");
        break;
    case 1:
        out->SetString("TYPE", "P");
        break;
    }
    out->SetNumber("QLEN", p->qlen);
    out->SetNumber("DISABLE-AUTO-DEQUEUE", p->disable != 0);
    out->SetNumber("HXFR", p->hxfr != 0);
    unsigned ip = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    int storage[16];
    char *buf = (char *)storage;
    if (ip)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", ip >> 24, (unsigned char)(ip >> 16), (unsigned char)(ip >> 8),
                (unsigned char)ip);
        out->SetNumber("INT-PORT", p->intPort);
        out->SetString("INT-IP", buf);
    }
    out->SetNumber("MAX-PLAYERS", p->maxPlayers);
    out->SetNumber("B-maxObservers", p->maxObservers);
    out->SetNumber("B-numObservers", 0);
    if (p->password)
        out->SetNumber("PASSWORD", 1);
    if (p->ugid)
    {
        out->SetString("UGID", p->ugid);
        out->SetString("SECRET", p->secret);
    }
    p->attrs->vf58(out, "B-U-", "");
    out->SetString("B-version", p->version);
    unsigned count = p->count;
    __int64 *ids = p->ids;
    if (ids && count)
    {
        char *temp = buf;
        unsigned size = count * 35;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        char *result = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        result[0] = 0;
        for (unsigned i = 0; i < count; i++)
        {
            sprintf(temp, "%I64d", ids[i]);
            strcat(result, temp);
            strcat(result, "-");
            sprintf(temp, "%d", i + 1);
            strcat(result, temp);
            if (i < count - 1)
                strcat(result, ";");
        }
        out->SetString("RESERVE-IDS", result);
        out->SetNumber("RESERVE-TIMEOUT", p->timeout);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(result, 0);
    }
    switch (p->join)
    {
    case 0:
        out->SetString("JOIN", "O");
        break;
    case 1:
        out->SetString("JOIN", "W");
        break;
    case 2:
        out->SetString("JOIN", "C");
        break;
    }
    if (p->rt)
        out->SetString("RT", p->rt);
}

// From src/ThirdParty_Fesl/0x0042DB70_FUN_0042DB70.cpp
// Builds a Fesl request with connection and group information.
// FUNCTION: 0x0042DB70
void Fesl::TheaterService::FUN_0042DB70(TxnPacket *obj, unsigned port, unsigned intPort, void *callback,
                                        __int64 *groups, unsigned count, int type, __int64 groupId)
{
    int bufData[16];
    char *buf = (char *)bufData;
    int keyData[64];
    char *key = (char *)keyData;
    obj->Clear();
    obj->SetMessageType(0x4547414d);
    obj->SetUnk28(3);
    if (callback)
        static_cast<TagFieldReader *>(callback)->vf58(obj, "R-U-", "");
    obj->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    if (addr)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8),
                (unsigned char)addr);
        obj->SetNumber("R-INT-PORT", intPort);
        obj->SetString("R-INT-IP", buf);
    }
    if (groups && count > 0)
    {
        obj->SetNumber("GROUP.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "GROUP.%i", i);
            sprintf(buf, "%I64d", groups[i]);
            obj->SetString(key, buf);
        }
    }
    if (groupId)
    {
        sprintf(buf, "%I64d", groupId);
        obj->SetString("R-GROUPID", buf);
    }
    if (type == 0)
        obj->SetString("PTYPE", "P");
    else if (type == 1)
        obj->SetString("PTYPE", "O");
}

// From src/ThirdParty_Fesl/0x0042DD20_FUN_0042DD20.cpp
// FUNCTION: 0x0042DD20
void Fesl::TheaterService::FUN_0042DD20(TxnPacket *fields, const char *user, unsigned port, unsigned intPort, int type,
                                        void *attrs, __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    fields->SetString("USER", user);
    fields->SetString("R-USER", user);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// From src/ThirdParty_Fesl/0x0042DDC0_FUN_0042DDC0.cpp
// Adds UID, R-UID and TYPE fields after forwarding the other arguments.
// FUNCTION: 0x0042DDC0
void Fesl::TheaterService::FUN_0042DDC0(TxnPacket *fields, __int64 userId, unsigned port, unsigned intPort, int type,
                                        void *attrs, __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    int buf[8];
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    sprintf((char *)buf, "%I64d", userId);
    fields->SetString("UID", (char *)buf);
    sprintf((char *)buf, "%I64d", userId);
    fields->SetString("R-UID", (char *)buf);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// From src/ThirdParty_Fesl/0x0042DE80_FUN_0042DE80.cpp
// FUNCTION: 0x0042DE80
void Fesl::TheaterService::FUN_0042DE80(TxnPacket *fields, int, unsigned port, unsigned intPort, int type, void *attrs,
                                        __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    fields->SetStatus(-112);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042DF00
void Fesl::TheaterService::FUN_0042DF00(TxnPacket *object, int type)
{
    object->Clear();
    object->SetMessageType(0x5247414d);
    object->SetUnk28(3);
    switch (type)
    {
    case 0:
        object->SetString("TYPE", "G");
        break;
    case 1:
        object->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042DF60
void Fesl::TheaterService::FUN_0042DF60(TxnPacket *fields, int lobbyId, int gameId, int hostPlayerId)
{
    fields->Clear();
    fields->SetMessageType(0x484c5354);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lobbyId);
    fields->SetNumber("GID", gameId);
    fields->SetNumber("HPID", hostPlayerId);
}

// FUNCTION: 0x0042DFC0
void Fesl::TheaterService::FUN_0042DFC0(TxnPacket *fields, int lobbyId, int gameId)
{
    fields->Clear();
    fields->SetMessageType(0x4841434b);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lobbyId);
    fields->SetNumber("GID", gameId);
}

// FUNCTION: 0x0042E000
void Fesl::TheaterService::FUN_0042E000(TxnPacket *object, int lid, int gid, int pid, char keep)
{
    object->Clear();
    object->SetMessageType(0x48584652);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
    object->SetNumber("PID", pid);
    object->SetNumber("HKEEP", keep != 0);
}

// FUNCTION: 0x0042E070
void Fesl::TheaterService::FUN_0042E070(TxnPacket *object, int lid, int gid, int intPort, int port, int)
{
    char buf[64];
    object->Clear();
    object->SetMessageType(0x48545253);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
    object->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus(0x61646472, 0, 0, 0);
    if (addr != 0)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, static_cast<unsigned char>(addr >> 16),
                static_cast<unsigned char>(addr >> 8), static_cast<unsigned char>(addr));
        object->SetNumber("INT-PORT", intPort);
        object->SetString("INT-IP", buf);
    }
}

// FUNCTION: 0x0042E130
void FUN_0042E130()
{
    if (!DAT_00C1DA08)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TitleParametersImpl), 0);
        else
            memory = malloc(sizeof(Fesl::TitleParametersImpl));
        if (memory)
            DAT_00C1DA08 = new (memory) Fesl::TitleParametersImpl;
        else
            DAT_00C1DA08 = 0;
    }
}

// Initializes the global title parameters through the Fesl allocator.
// FUNCTION: 0x0042E1A0 Fesl::TitleParametersImpl::`scalar deleting destructor'

// Configures the FESL components, resets the receiver's lists and sets the default flags.
// From src/ThirdParty_Fesl/0x0042E1F0_FUN_0042E1F0.cpp
// FUNCTION: 0x0042E1F0
void Fesl::TitleParametersImpl::Init(const char *sku, const char *version, const char *clientString, int port,
                                     int environment)
{
    Fesl::TitleInfoImpl &first = titleInfo;
    first.SetClientVersion(version);
    first.SetSKU(sku);
    first.xb360TitleId = 0;
    first.ps3TitleId[0] = 0;
    first.ps3Spid[0] = 0;
    first.ps3CommunicationId[0] = 0;
    first.ps3ContentMinimumAge = 0;
    first.xb360MultiSessionsCheck = true;
    first.platformOverride = 0;

    Fesl::ServerInfoImpl &second = serverInfo;
    second.feslPort = port;
    second.sslDisabled = false;
    second.SetClientString(clientString);
    second.clientType[0] = 0;
    second.SetEnvironment(environment);
    second.feslHostOverride[0] = 0;
    second.messengerHostOverride[0] = 0;
    second.theaterHostOverride[0] = 0;
    second.messengerPortOverride = 0;
    second.theaterPortOverride = 0;

    FrameworkParamsFields &third = *reinterpret_cast<FrameworkParamsFields *>(&frameworkParameters);
    third.options = 0;
    third.SetPS3SysutilCallback(true, 3);
    third.packetFragmentationSize = 0x1fa0;
    third.maxDefaultSimultaneousTxnCount = 0x80;
    third.maxTelemetryEvents = 0x400;
    third.extra = 0;
    third.maxActiveNpIdLookups = 4;
    third.npIdLookupThreadPriority = 0;

    registrar.Clear();
    registrar.RegisterCoreServices();
    achievementManagerParameters.offlineAwardIds = 0;
    achievementManagerParameters.offlineAwardIdCount = 0;

    volatile unsigned &flagsA = associationManagerParameters.flags04;
    volatile unsigned &flagsB = associationManagerParameters.flags08;
    flagsA = 0;
    flagsA &= ~1u;
    flagsA &= ~2u;
    flagsA |= 4;
    flagsA &= ~8u;

    flagsB = 0;
    _ReadWriteBarrier();
    flagsB |= 1;
    flagsB |= 2;
    flagsB |= 4;
    flagsB |= 8;

    ClubParamsFields &club = *reinterpret_cast<ClubParamsFields *>(&clubManagerParameters);
    club.clubAttributeCount = 0;
    club.clubAttributes = 0;
    club.clubMemberAttributeCount = 0;
    club.clubMemberAttributes = 0;
    club.maxMyClubCount = 1;
    _ReadWriteBarrier();
    gameManagerParameters.Reset();
}

static __forceinline Fesl::PendingTransaction *FindPendingTransaction(TransactorImpl *self, int value)
{
    unsigned count = self->transactions.size();
    unsigned i = 0;
    if (count)
    {
        _ReadBarrier();
        Fesl::PendingTransaction *start = self->transactions.begin();
        do
        {
            Fesl::PendingTransaction *p = start + i;
            if (p->id == value)
                return p;
            ++i;
        } while (i < count);
    }
    return 0;
}

// FUNCTION: 0x0042E340
void TransactorImpl::FUN_0042E340(int value)
{
    FUN_00429F00(FindPendingTransaction(this, value), -0x68);
}

static __forceinline const size_t &maxval(const size_t &a, const size_t &b)
{
    return a < b ? b : a;
}

static __forceinline char *copyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

// FUNCTION: 0x0042E390
void TransactorImpl::CancelByOwner(const void *owner)
{
    int count = transactions.size();
    if (count)
    {
        for (int i = 0; i != count; ++i)
        {
            Fesl::PendingTransaction *transaction = &transactions[i];
            if (transaction->callback.receiver == owner)
            {
                DAT_00C1D9E8->Printf(0x100, "canceling transaction %i due to object deletion.\n", transaction->id);
                FUN_00429F00(transaction, -104);
            }
        }
    }
}

static inline const float &MaxFloat(const float &a, const float &b)
{
    return a < b ? b : a;
}

// FUNCTION: 0x0042E400
void Fesl::HandlerMap::GrowthPolicy::CalculateBucketCount(Result *result, unsigned int count, unsigned int a,
                                                          unsigned int b)
{
    Result *__restrict out = result;
    const unsigned int total = b + a;
    if (total > threshold)
    {
        if (count == 1)
            count = 0;

        float needed = (float)total / const_cast<float &>(loadFactor);

        if (needed > (float)count)
        {
            needed = MaxFloat(needed, (float)count * const_cast<float &>(growthFactor));
            unsigned int selected =
                *LowerBoundU32(const_cast<unsigned int *>(DAT_00AE12A0), const_cast<unsigned int *>(DAT_00AE12A0 + 256),
                               (unsigned int)needed);
            threshold = (unsigned int)(float)ceil((float)selected * const_cast<float &>(loadFactor));
            out->count = selected;
            out->changed = true;
            return;
        }

        threshold = (unsigned int)(float)ceil((float)count * const_cast<float &>(loadFactor));
    }
    out->count = 0;
    out->changed = false;
}

// FUNCTION: 0x0042E5A0
void FeslNodePool::FUN_0042E5A0(FeslPoolNode *node)
{
    while (node)
    {
        FUN_0042E5A0(node->left);
        FeslPoolNode *next = node->right;
        if (node >= unk20 && node < unk24)
        {
            node->left = unk18;
            unk18 = node;
        }
        else
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(node, 0);
            else
                free(node);
        }
        node = next;
    }
}

// FUNCTION: 0x0042E620
Fesl::HandlerMap::InsertResult Fesl::HandlerMap::Insert(const InsertValue &value, InsertHint insertHint)
{
    unsigned key = value.key;
    unsigned bucket = key % bucketCount;
    FeslHandlerNode **slot = &buckets[bucket];
    FeslHandlerNode *node = *slot;
    while (node)
    {
        if (key == node->key)
            return InsertResult(node, slot, false);
        node = node->next;
    }
    GrowthPolicy::Result resize;
    growth.CalculateBucketCount(&resize, bucketCount, count, 1);
    node = FUN_00425990(value);
    if (resize.changed)
    {
        bucket = key % resize.count;
        FUN_004259F0(resize.count);
    }
    node->next = buckets[bucket];
    buckets[bucket] = node;
    ++count;
    return InsertResult(node, &buckets[bucket], true);
}

void Fesl::IntVector::Deallocate(int *storage, int capacity)
{
    if (storage && storage != allocator.mpPoolBegin)
        Fesl::ContainerAllocator::deallocate(storage, capacity * sizeof(int));
}

struct Wrapper
{
    char *begin;
    char *end;
    char *limit;
    char *unkC;
    char *initial;
    Wrapper *AppendRange(const char *first, const char *last);
    void Append(const char *);
};

// FUNCTION: 0x0042E6E0
Wrapper *Wrapper::AppendRange(const char *first, const char *last)
{
    if (first != last)
    {
        size_t count = last - first;
        size_t length = end - begin;
        size_t capacity = limit - begin - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t n = maxval(grown, needed) + 1;
            char *dst = static_cast<char *>(reinterpret_cast<Fesl::CharBuffer *>(this)->Allocate(n));
            char *newEnd = copyRange(begin, end, dst);
            newEnd = copyRange(first, last, newEnd);
            *newEnd = 0;
            int oldcapacity = limit - begin;
            if (oldcapacity > 1)
                reinterpret_cast<Fesl::IntVector *>(this)->Deallocate(reinterpret_cast<int *>(begin), oldcapacity);
            begin = dst;
            end = newEnd;
            limit = dst + n;
        }
        else
        {
            copyRange(first + 1, last, end + 1);
            end[count] = 0;
            *end = *first;
            end += count;
        }
    }
    return this;
}

// FUNCTION: 0x0042E7F0 eastl::vector<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoDestroyValues
template <> void FeslTransactionVector::DoDestroyValues(Fesl::PendingTransaction *first, Fesl::PendingTransaction *last)
{
    for (; first < last; ++first)
    {
        Fesl::TransactionPayload *b = first->block;
        if (b)
        {
            b->~TransactionPayload();
            Fesl::TransactionPayload::operator delete(b);
        }
        first->state = 0;
        first->id = 0;
        first->response = 0;
        first->context = 0;
        first->timeout = 0;
        first->block = 0;
        first->payloadSize = 0;
        first->callback.Clear();
        first->statusCallback.Clear();
        first->debugError = 0;
    }
}

// FUNCTION: 0x0042E8D0
void Fesl::AccountService::vf3C(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = g_acctCmdNuGetEntitlements.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}

// FUNCTION: 0x0042E950
void Fesl::AccountService::vf40(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = g_acctCmdNuGetEntitlementCount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}

TransactorImpl *Fesl::SystemService::vf00()
{
    return GetHub()->feslTransactor;
}

struct FeslHandler;

void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object);

void __cdecl FUN_0042C2C0(void *value, void *userData);

// The platform name Hello reports for the hub's title.
static __forceinline const char *ClientPlatform(::ServiceHubImpl *hub)
{
    const char *platform;
    switch (static_cast<const Fesl::TitleInfoImpl *>(
                static_cast<const Fesl::TitleParametersImpl *>(hub->GetTitleParameters())->GetTitleInfo())
                ->platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
    }
    return platform;
}

// FUNCTION: 0x0042E9D0
void Fesl::SystemService::OnStateChange(int state, TransactorImpl *, int *)
{
    if (state == 3)
    {
        char buffer[256];
        TxnPacket request(buffer, 256);
        ::ServiceHubImpl *hub = GetHub();
        unk10 = false;
        unk11 = false;
        TitleInfoImpl *title = static_cast<TitleInfoImpl *>(DAT_00C1DA08->GetTitleInfo());
        const char *clientString = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetClientString();
        const char *clientType = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetUnk30();
        const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
        const char *platform = ClientPlatform(hub);
        Hello(&request, clientString, title->GetSKU(), locale, title->GetClientVersion(), "4.3.7.1.1", platform,
              clientType);
        vf00()->SendRaw(&request, FUN_0042C2B0, this, 10000);
    }
}

static __forceinline void RegisterSystemCommand(TransactorImpl *p, const Fesl::LegacyCommand *cmd,
                                                void(__cdecl *cb)(void *, void *), void *ctx)
{
    p->RegisterCommandHandler(cmd, cb, ctx);
}

// FUNCTION: 0x0042EB10
void Fesl::SystemService::RegisterHandlers()
{
    TransactorImpl *p = vf00();
    p->stateNotifier->AddListener(this, 0);
    RegisterSystemCommand(p, &g_fsysCmdPing, FUN_00427480, this);
    RegisterSystemCommand(p, &g_fsysCmdGoodbye, FUN_00427490, this);
    RegisterSystemCommand(p, &g_fsysCmdMemCheck, FUN_0042C2C0, this);
}

// Scalar deleting destructor emitted for the callback dispatcher.
// FUNCTION: 0x0042EB70 Fesl::StateMachine::`scalar deleting destructor'

// Runs the service hub and network idle processing.
// FUNCTION: 0x0042EBD0
void FUN_0042EBD0()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    DAT_00C1D9FE = true;
    if (DAT_00C1DA20)
        DAT_00C1DA20->Tick();
    else
    {
        if (!hub)
        {
            DAT_00C1D9FE = false;
            return;
        }
        if (!(static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())->GetOptions() & 2))
            DirtySDK::NetConnIdle();
    }
    if (hub)
        hub->Idle();
    DAT_00C1D9FE = false;
}

// Stops telemetry and cancels this manager's pending transactions.
// FUNCTION: 0x0042EC30
void Fesl::TelemetryManagerImpl::vf18()
{
    DirtySDK::TelemApiStop(telemetry);
    if (DAT_00C1D9E4->GetService0() && static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00())
        static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00()->CancelByOwner(this);
    connectionState = 2;
}

// Forwards five arguments to the lazily initialized Fesl object.
// From src/ThirdParty_Fesl/0x0042ECA0_FUN_0042ECA0.cpp
// FUNCTION: 0x0042ECA0
Fesl::TitleParametersImpl *FUN_0042ECA0(const char *sku, const char *version, const char *clientString, int port,
                                        int environment)
{
    if (DAT_00C1DA08 == 0)
    {
        FUN_0042E130();
    }
    Fesl::TitleParametersImpl *object = DAT_00C1DA08;
    object->Init(sku, version, clientString, port, environment);
    return object;
}

// FUNCTION: 0x0042ECE0
void Wrapper::Append(const char *s)
{
    AppendRange(s, s + strlen(s));
}

template <> void FeslTransactionVectorBase::DoFree(Fesl::PendingTransaction *p, FeslTransactionVectorBase::size_type n)
{
    if (p)
    {
        if (p != mAllocator.mpPoolBegin)
            mAllocator.mOverflowAllocator.deallocate(p, n * sizeof(Fesl::PendingTransaction));
    }
}

template <>
inline eastl::fixed_vector_allocator<sizeof(Fesl::PendingTransaction), 128, 4, 0, true,
                                     Fesl::ContainerAllocator>::fixed_vector_allocator(void *pNodeBuffer)
    : mpPoolBegin(pNodeBuffer)
{
}

template <>
inline FeslTransactionVectorBase::VectorBase(const allocator_type &allocator)
    : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(allocator.mpPoolBegin)
{
}

template <> inline FeslTransactionVectorBase::~VectorBase()
{
    DoFree(mpBegin, (size_type)(mpCapacity - mpBegin));
}

template <>
inline FeslTransactionVectorBase::size_type FeslTransactionVectorBase::GetNewCapacity(size_type currentCapacity)
{
    return (currentCapacity > 0) ? (2 * currentCapacity) : 1;
}

template <> inline FeslTransactionVector::vector(const allocator_type &allocator) : base_type(allocator)
{
}

// FUNCTION: 0x0042ED10 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::~vector
template <> FeslTransactionVector::~vector()
{
    DoDestroyValues(mpBegin, mpEnd);
}

template <>
inline eastl::fixed_vector<Fesl::PendingTransaction, 128, true, Fesl::ContainerAllocator>::fixed_vector()
    : base_type(fixed_allocator_type(mBuffer.buffer))
{
    mpBegin = mpEnd = (value_type *)&mBuffer.buffer[0];
    mpCapacity = mpBegin + 128;
}

template <>
template <>
inline Fesl::PendingTransaction *FeslTransactionVector::DoRealloc(size_type n, Fesl::PendingTransaction *pBegin,
                                                                  Fesl::PendingTransaction *pEnd)
{
    pointer const pNewData = DoAllocate(n);
    eastl::uninitialized_copy_ptr(pBegin, pEnd, pNewData);
    return pNewData;
}

// FUNCTION: 0x0042ED70 eastl::vector<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::reserve
template <> void FeslTransactionVector::reserve(size_type n)
{
    if (n > size_type(mpCapacity - mpBegin))
    {
        pointer const pNewData = DoRealloc(n, mpBegin, mpEnd);
        DoDestroyValues(mpBegin, mpEnd);
        DoFree(mpBegin, (size_type)(mpCapacity - mpBegin));
        const ptrdiff_t nPrevSize = mpEnd - mpBegin;
        mpBegin = pNewData;
        mpEnd = pNewData + nPrevSize;
        mpCapacity = mpBegin + n;
    }
}

// FUNCTION: 0x0042EE30 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoInsertValue
template <> void FeslTransactionVector::DoInsertValue(iterator position, const value_type &value)
{
    if (mpEnd != mpCapacity)
    {
        const Fesl::PendingTransaction *pValue = &value;
        if ((pValue >= position) && (pValue < mpEnd))
            ++pValue;
        new (mpEnd) value_type(*(mpEnd - 1));
        eastl::copy_backward(position, mpEnd - 1, mpEnd);
        *position = *pValue;
        ++mpEnd;
    }
    else
    {
        const size_type nPrevSize = size_type(mpEnd - mpBegin);
        const size_type nNewSize = GetNewCapacity(nPrevSize);
        pointer const pNewData = DoAllocate(nNewSize);
        pointer pNewEnd = eastl::uninitialized_copy_ptr(mpBegin, position, pNewData);
        new (pNewEnd) value_type(value);
        pNewEnd = eastl::uninitialized_copy_ptr(position, mpEnd, ++pNewEnd);
        DoDestroyValues(mpBegin, mpEnd);
        DoFree(mpBegin, (size_type)(mpCapacity - mpBegin));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}

// FUNCTION: 0x0042EF70 Fesl::StateMachine::StateMachine
Fesl::StateMachine::StateMachine()
{
    table.growth.loadFactor = 1.0f;
    table.growth.growthFactor = DAT_00AE1998;
    table.bucketCount = 1;
    table.buckets = DAT_00BF149C;
    table.count = 0;
    table.growth.threshold = 0;
    activeHandler = 0;
    unk28 = -1;
}

// FUNCTION: 0x0042EFB0
void Fesl::StateMachine::RegisterHandler(unsigned key, StateHandler *handler)
{
    HandlerMap::InsertValue value;
    value.key = key;
    value.handler = handler;
    HandlerMap::InsertHint hint;
    hint.enabled = false;
    table.Insert(value, hint);
    handler->key = key;
}

extern const float DAT_00AE1998 = 2.0f;

// Deletes the notifier, clears the list, and destroys the transaction array.
// From src/ThirdParty_Fesl/0x0042EFF0_FUN_0042EFF0.cpp
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl()
{
    delete stateNotifier;
    stateNotifier = 0;
    list.Clear();
}

struct Buffers
{
    int lineData[64];
    int tempData[96];
};

// FUNCTION: 0x0042F070
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *prefix)
{
    if (!DAT_00C1D9E8 || !DAT_00C1D9E8->HasOutputCallback())
        return;
    struct
    {
        Wrapper w;
        Buffers b;
    } local;
    local.w.initial = ((char *)local.b.lineData);
    local.w.end = ((char *)local.b.lineData);
    local.w.begin = ((char *)local.b.lineData);
    local.w.limit = ((char *)local.b.tempData);
    ((char *)local.b.lineData)[0] = 0;
    if (prefix)
    {
        sprintf(((char *)local.b.tempData), "%s ", prefix);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype & 0x80000000)
    {
        if (packet->subtype & 0x40000000)
            local.w.Append("req ");
        else
            local.w.Append("res ");
    }
    char a = (char)((int)packet->type >> 24), c = (char)((int)packet->type >> 16), d = (char)((int)packet->type >> 8),
         e = (char)packet->type;
    if (isprint(a) && isprint(c) && isprint(d) && isprint(e))
    {
        sprintf(((char *)local.b.tempData), "%c%c%c%c ", a, c, d, e);
        local.w.Append(((char *)local.b.tempData));
    }
    else
    {
        sprintf(((char *)local.b.tempData), "0x%02x%02x%02x%02x ", a, c, d, e);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype)
    {
        sprintf(((char *)local.b.tempData), "0x%08x ", packet->subtype);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    local.w.AppendRange("{", "{" + 1);
    unsigned char *p = (unsigned char *)packet->payload;
    unsigned char *value = (unsigned char *)(((char *)local.b.tempData) + 256);
    bool first = true;
    int n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    while (n)
    {
        sprintf(((char *)local.b.tempData), "%s%.127s", first ? "" : ", ", value);
        if ((unsigned)(local.w.end - local.w.begin + strlen(((char *)local.b.tempData))) >=
            (unsigned)(local.w.limit - local.w.begin - 1))
        {
            DAT_00C1D9E8->Write(local.w.begin);
            if (local.w.begin != local.w.end)
            {
                *local.w.begin = 0;
                local.w.end = local.w.begin;
            }
        }
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
        p += n;
        if (*p == '\n')
        {
            ++p;
            first = false;
        }
        else
            first = true;
        n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    }
    local.w.AppendRange("}\n", "}\n" + 2);
    DAT_00C1D9E8->Write(local.w.begin);
    if (local.w.limit - local.w.begin > 1)
    {
        char *allocated = local.w.begin;
        if (allocated && allocated != local.w.initial)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(allocated, 0);
            else
                free(allocated);
        }
    }
}

// Logs and sends one request through the transport, then frees the packet's payload.
// FUNCTION: 0x0042F420
int FUN_0042F420(Fesl::TxnPacket *request, const char *direction, Fesl::AriesConnection *transport)
{
    Fesl::FeslAriesPacket packet;
    unsigned char allocated = Fesl::FUN_004208C0(&packet, request);
    FUN_0042F070(&packet, direction);
    int result = transport->Send(&packet);
    if (allocated)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(const_cast<char *>(packet.payload), 2);
    }
    return result;
}

// Dispatches pending error callbacks, advances the transport, and retries the front queued packet.
// FUNCTION: 0x0042F4C0
void TransactorImpl::Idle(int now)
{
    if (submittedTransactionCount > 0)
        FUN_004250D0();

    ErrorCase rec;
    memset(&rec.statusCallback.prefix.callbackFunction, 0,
           sizeof(FeslCallback) - offsetof(FeslCallback, prefix.callbackFunction));
    memset(&rec.callback.prefix.callbackFunction, 0,
           sizeof(FeslCallback) - offsetof(FeslCallback, prefix.callbackFunction));
    rec.statusCallback.prefix.dispatchThunk = 0;
    rec.statusCallback.prefix.callbackObject = 0;
    rec.callback.prefix.dispatchThunk = 0;
    rec.callback.prefix.callbackObject = 0;
    rec.code = 0;
    rec.payload[0] = 0;
    rec.statusCallbackContext = 0;
    rec.size = 0;
    while (errors.Pop(&rec))
    {
        TxnPacket data;
        data.SetStatus(rec.code);
        if (Valid(rec.callback))
            Dispatch(rec.callback, &data, rec.payload, rec.size);
        else if (Valid(rec.statusCallback))
            Dispatch(rec.statusCallback, &data, rec.statusCallbackContext);
    }

    transport->Update(now);
    if (deadline && static_cast<unsigned>(now) >= deadline)
        FUN_0042A010(now);

    Fesl::IntrusiveList &queue = list;
    if (list.Size())
    {
        TxnPacket *packet = static_cast<TxnPacket *>(queue.Front());
        if (!FUN_0042F420(packet, "->Q", transport))
        {
            queue.PopFront();
            return;
        }
        DAT_00C1D9E8->Write("Queued packet missed from congestion, will try next idle.\n");
    }
}

// FUNCTION: 0x0042F740 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::push_back
template <> void FeslTransactionVector::push_back()
{
    if (mpEnd < mpCapacity)
        new (mpEnd++) value_type();
    else
        DoInsertValue(mpEnd, value_type());
}

// Reports services and managers that were not cleaned up; the members' destructors free the registration tree and
// the vector's overflow storage.
template <>
inline eastl::fixed_vector_allocator<sizeof(ServiceHubImpl::DeferredCall), 8, 4, 0, true,
                                     Fesl::ContainerAllocator>::fixed_vector_allocator(void *pNodeBuffer)
    : mpPoolBegin(pNodeBuffer)
{
}

typedef eastl::VectorBase<
    ServiceHubImpl::DeferredCall,
    eastl::fixed_vector_allocator<sizeof(ServiceHubImpl::DeferredCall), 8, 4, 0, true, Fesl::ContainerAllocator> >
    DeferredCallVectorBase;

template <>
inline DeferredCallVectorBase::VectorBase(const allocator_type &allocator)
    : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(allocator.mpPoolBegin)
{
}

template <> inline DeferredCallVectorBase::~VectorBase()
{
    if (mpBegin && mpBegin != mAllocator.mpPoolBegin)
        mAllocator.mOverflowAllocator.deallocate(mpBegin,
                                                 (mpCapacity - mpBegin) * sizeof(ServiceHubImpl::DeferredCall));
}

template <> inline DeferredCallVector::vector(const allocator_type &allocator) : base_type(allocator)
{
}

template <> inline DeferredCallVector::~vector()
{
}

template <>
inline eastl::fixed_vector<ServiceHubImpl::DeferredCall, 8, true, Fesl::ContainerAllocator>::fixed_vector()
    : base_type(fixed_allocator_type(mBuffer.buffer))
{
    mpBegin = mpEnd = (value_type *)&mBuffer.buffer[0];
    mpCapacity = mpBegin + 8;
}

typedef ServiceHubImpl::Registrations::base_type ServiceRegMapBase;
typedef ServiceRegMapBase::base_type ServiceRegTree;

template <> inline void eastl::fixed_pool_with_overflow<Fesl::ContainerAllocator>::deallocate(void *p)
{
    if ((uintptr_t)p >= (uintptr_t)mpPoolBegin && (uintptr_t)p < (uintptr_t)mpPoolEnd)
    {
        ((Link *)p)->mpNext = mpHead;
        mpHead = ((Link *)p);
    }
    else
        mOverflowAllocator.deallocate(p, (size_t)mnNodeSize);
}

template <> inline void ServiceRegNodePool::deallocate(void *p, size_t)
{
    mPool.deallocate(p);
}

template <> inline void ServiceRegTree::DoFreeNode(node_type *pNode)
{
    mAllocator.deallocate(pNode, sizeof(node_type));
}

template <> void ServiceRegTree::DoNukeSubtree(node_type *pNode)
{
    while (pNode)
    {
        DoNukeSubtree((node_type *)pNode->mpNodeRight);
        node_type *const pNodeLeft = (node_type *)pNode->mpNodeLeft;
        DoFreeNode(pNode);
        pNode = pNodeLeft;
    }
}

template <> inline ServiceRegTree::~rbtree()
{
    DoNukeSubtree((node_type *)mAnchor.mpNodeParent);
}

// FUNCTION: 0x0042F830
ServiceHubImpl::~ServiceHubImpl() throw()
{
    for (int i = 0; i < 19; ++i)
        if (services[i])
            DAT_00C1D9E8->Printf(0x100, "Error: Service #%i not cleaned up properly!!\n", i);
    for (int j = 0; j < 9; ++j)
        if (managers[j])
            DAT_00C1D9E8->Printf(0x100, "Error: Manager #%i not cleaned up properly!!\n", j);
}

// FUNCTION: 0x0042F920
Fesl::TitleParametersImpl *ServiceHubImpl::GetTitleParameters()
{
    return DAT_00C1DA08;
}

typedef ServiceHubImpl::Registrations::fixed_allocator_type RegistrationPool;

// FUNCTION: 0x0042F930
void *ServiceHubImpl::GetService0()
{
    return services[0];
}

// FUNCTION: 0x0042F940
void *ServiceHubImpl::GetService2()
{
    return services[2];
}

// FUNCTION: 0x0042F960
void *ServiceHubImpl::GetService7()
{
    return services[7];
}

// FUNCTION: 0x0042F970
void *ServiceHubImpl::GetService9()
{
    return services[9];
}

// FUNCTION: 0x0042F9A0
void *ServiceHubImpl::GetService14()
{
    return services[14];
}

// FUNCTION: 0x0042F9B0
void *ServiceHubImpl::GetService17()
{
    return services[17];
}

// FUNCTION: 0x0042F9D0
void *ServiceHubImpl::GetManager1()
{
    return managers[1];
}

// FUNCTION: 0x0042F9E0
void *ServiceHubImpl::GetManager3()
{
    return managers[3];
}

// FUNCTION: 0x0042F9F0
void *ServiceHubImpl::GetManager4()
{
    return managers[4];
}

// FUNCTION: 0x0042FA00
void *ServiceHubImpl::GetManager5()
{
    return managers[5];
}

// FUNCTION: 0x0042FA10
void *ServiceHubImpl::GetManager8()
{
    return managers[8];
}

extern Fesl::TheaterTransactionTransport DAT_00BF1DE0;

Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub); // 0x004297C0

// FUNCTION: 0x0042FA20
void *ServiceHubImpl::GetManager6()
{
    return managers[6];
}

// Initializes the transactor's 32 handler slots and fills its transaction array to the configured count.
// FUNCTION: 0x0042FA30
TransactorImpl::TransactorImpl(ServiceHubImpl *hub)
{
    owner = hub;
    lastIdentifier = 0;
    activeTransaction = 0;
    slotCount = 0;
    deadline = 0;
    submittedTransactionCount = 0;
    transport = 0;
    transactionTransport = 0;

    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned count = parameters->GetMaxDefaultSimultaneousTxnCount();
    transactions.reserve(count);
    if (count > 0)
    {
        do
        {
            transactions.push_back();
            --count;
        } while (count);
    }

    stateNotifier = Fesl::FUN_00423620();
    dispatchDepth = 0;
}

// FUNCTION: 0x0042FB40 TransactorImpl::`scalar deleting destructor'

// FUNCTION: 0x0042FB90
int TransactorImpl::FUN_0042FB90(Fesl::TxnPacket *obj, const char *arg)
{
    if (transactionTransport->vf28(obj))
    {
        Fesl::FeslAriesPacket data;
        unsigned char allocated = Fesl::FUN_004208C0(&data, obj);
        FUN_0042F070(&data, arg);
        if (allocated)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(const_cast<char *>(data.payload), 2);
        }
        return FUN_00429C00(obj);
    }
    if (list.Size())
        return FUN_00424F10(*obj);
    if (FUN_0042F420(obj, arg, transport) < 0)
        return FUN_00424F10(*obj);
    return 0;
}

// Reuses or appends an outbound transaction slot and assigns it a new identifier.
// FUNCTION: 0x0042FC80
Fesl::PendingTransaction *TransactorImpl::FUN_0042FC80()
{
    Fesl::PendingTransaction *result = 0;
    TransactorImpl::Transactions *v = &transactions;
    unsigned n = v->mpEnd - v->mpBegin;
    for (unsigned i = 0; i < n; ++i)
    {
        Fesl::PendingTransaction *p = &transactions.mpBegin[i];
        if (!p->id)
        {
            ClearPendingTransaction(p);
            result = p;
            break;
        }
    }
    if (!result)
    {
        v->push_back();
        result = transactions.mpEnd - 1;
        const Fesl::FrameworkParameters *params =
            static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
        Fesl::Debug *log = DAT_00C1D9E8;
        unsigned count = v->mpEnd - v->mpBegin;
        log->Printf(0x100,
                    "Warning: You currently have %d simultaneous outbound transactions, "
                    "but TitleParameters::GetDefaultMaxSimultaneousTransactionCount() is "
                    "only %d.  "
                    "You should bump up the count in TitleParameters.\n\n",
                    count, params->GetMaxDefaultSimultaneousTxnCount());
    }
    unsigned identifier = ++lastIdentifier;
    result->state = 0;
    result->id = identifier;
    return result;
}

// FUNCTION: 0x0042FD90
void Fesl::IntVector::FUN_0042FD90(int *position, const int &value)
{
    if (last != end)
    {
        const int *source = &value;
        if (&value >= position && &value < last)
            source = &value + 1;
        if (last)
            *last = last[-1];

        int *previous = last - 1;
        int count = previous - position;
        memmove(last - count, position, (char *)previous - (char *)position);
        *position = *source;
        ++last;
    }
    else
    {
        int capacity = last - first;
        if (capacity)
            capacity *= 2;
        else
            capacity = 1;

        int *storage = FUN_0042A320(capacity);
        int bytes = (char *)position - (char *)first;
        int *dest = (int *)memmove(storage, first, bytes) + (bytes >> 2);
        if (dest)
            *dest = value;
        bytes = (char *)last - (char *)position;
        dest = (int *)memmove(dest + 1, position, bytes) + (bytes >> 2);

        Deallocate(first, end - first);
        last = dest;
        first = storage;
        end = storage + capacity;
    }
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

typedef void (ServiceHubImpl::*TheaterLookupCallback)(int, void *);

static __forceinline void MakeTheaterLookupCallbacks(Fesl::HostResolver::Callbacks &callbacks, ServiceHubImpl *receiver,
                                                     const void *member, unsigned size)
{
    callbacks.payload.context = receiver;
    callbacks.callback = reinterpret_cast<Fesl::HostResolver::Callback>(&Fesl::FUN_00431FA0);
    memcpy(callbacks.payload.bytes, member, size);
}

template <>
inline eastl::rb_base<int, eastl::pair<const int, ServiceHubImpl::Registration>, eastl::less<int>,
                      eastl::use_first<eastl::pair<const int, ServiceHubImpl::Registration> >, true,
                      ServiceRegTree>::rb_base()
{
}

template <> inline void ServiceRegTree::reset()
{
    mAnchor.mpNodeRight = &mAnchor;
    mAnchor.mpNodeLeft = &mAnchor;
    mAnchor.mpNodeParent = 0;
    mAnchor.mColor = eastl::kRBTreeColorRed;
    mnSize = 0;
}

template <> inline ServiceRegTree::rbtree(const allocator_type &allocator) : mAnchor(), mnSize(0), mAllocator(allocator)
{
    reset();
}

template <> inline ServiceRegMapBase::map(const allocator_type &allocator) : base_type(allocator)
{
}

template <>
inline eastl::fixed_map<int, ServiceHubImpl::Registration, 32, true, eastl::less<int>,
                        Fesl::ContainerAllocator>::fixed_map()
    : base_type(fixed_allocator_type(mBuffer))
{
}

// FUNCTION: 0x0042FE80
ServiceHubImpl::ServiceHubImpl()
{
    memset(listeners, 0, sizeof(listeners));
    memset(services, 0, sizeof(services));
    memset(managers, 0, sizeof(managers));
    macAddress[0] = 0;
    feslTransactor = 0;
    theaterTransactor = 0;
    feslConnection = 0;
    theaterConnection = 0;
    hostResolver = 0;
    lastIdleTick = 0;
    reserved760 = 0;
}

// FUNCTION: 0x0042FFB0 ServiceHubImpl::`scalar deleting destructor'

typedef ServiceHubImpl::Registrations RegistrationMap;

typedef RegistrationMap::iterator RegistrationIterator;

template __forceinline RegistrationIterator::rbtree_iterator(const node_type *pNode);

template __forceinline RegistrationIterator::rbtree_iterator(const iterator &x);

template __forceinline RegistrationIterator &RegistrationIterator::operator++();

template __forceinline RegistrationIterator::pointer RegistrationIterator::operator->() const;

typedef RegistrationMap::base_type::base_type RegistrationTree;

template __forceinline RegistrationIterator RegistrationTree::find(const int &);

// From src/ThirdParty_Fesl/0x00430000_FUN_00430000.cpp
// FUNCTION: 0x00430000
void ServiceHubImpl::InitializeTransport()
{
    if (hostResolver)
        return;
    hostResolver = FUN_00428400(this);
    feslConnection = FUN_00426D60(static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())
                                      ->GetPacketFragmentationSize());
    feslConnection->SetTimeout(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(0x36d0, 0) : malloc(0x36d0);
    TransactorImpl *transactor = mem ? new (mem) TransactorImpl(this) : 0;
    feslTransactor = transactor;
    feslConnection->SetListener(transactor);
    feslTransactor->transport = feslConnection;
    feslTransactor->transactionTransport = &DAT_00BF1DDC;
    AddListener(feslTransactor);
}

// FUNCTION: 0x00430100
void ServiceHubImpl::FUN_00430100()
{
    if (services[18])
        goto done;
    theaterConnection = FUN_00426D60(0x1fa0);
    theaterConnection->SetTimeout(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(0x36d0, 0);
    else
        p = malloc(0x36d0);
    theaterTransactor = p ? new (p) TransactorImpl(this) : 0;
    theaterConnection->SetListener(theaterTransactor);
    theaterTransactor->transport = theaterConnection;
    theaterTransactor->transactionTransport = &DAT_00BF1DE0;
    Fesl::IdleListener *q = theaterTransactor;
    for (int i = 0; i < 16; ++i)
    {
        if (!listeners[i])
        {
            listeners[i] = q;
            void *result = FUN_004297C0(this);
            _ReadWriteBarrier();
            services[18] = result;
        done:
            _ReadWriteBarrier();
            return;
        }
    }
    services[18] = FUN_004297C0(this);
}

typedef ServiceHubImpl::Registrations RegistrationMap;

// Starts the theater lookup at the configured host and port, or through the
// lookup manager's fallback with the session locale.
// FUNCTION: 0x00430210
void ServiceHubImpl::StartTheaterLookup()
{
    FUN_00430100();
    theaterTransactor->stateNotifier->NotifyStateChange(1, 0);

    const Fesl::ServerInfoImpl *source = static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo());
    const char *host = source->GetTheaterHostOverride();
    int port = source->GetTheaterPortOverride();
    if (*host)
    {
        if (port <= 0)
            port = 14300;
        TheaterLookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        Fesl::HostResolver::Callbacks callbacks;
        MakeTheaterLookupCallbacks(callbacks, this, &method, sizeof(method));
        hostResolver->Lookup(host, port, callbacks);
    }
    else
    {
        Fesl::SessionSettings *settings = DAT_00C1DA20->GetSessionSettings();
        TheaterLookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        Fesl::HostResolver::Callbacks callbacks;
        MakeTheaterLookupCallbacks(callbacks, this, &method, sizeof(method));
        Fesl::HostResolverImpl *lookup = hostResolver;
        lookup->vf10((int)source->GetClientString(), (int)settings->locale, port, callbacks);
    }
}

// From src/ThirdParty_Fesl/0x00430320_FUN_00430320.cpp
// Creates the hub's account, system and transport services and the
// achievement manager, then the FESL connection.
// FUNCTION: 0x00430320
void CoreServicesRegistration::Initialize()
{
    ServiceHubImpl *first = DAT_00C1D9E4;
    first->services[6] = FUN_00427400(DAT_00C1D9E4);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(12, 0) : malloc(12);
    DAT_00C1D9E4->services[4] = mem ? new (mem) ChunkService(hub) : 0;
    ServiceHubImpl *second = DAT_00C1D9E4;
    second->services[0] = FUN_0042B8B0(DAT_00C1D9E4);
    ServiceHubImpl *third = DAT_00C1D9E4;
    third->managers[5] = FUN_00443550(DAT_00C1D9E4);
    DAT_00C1D9E4->InitializeTransport();
}

// From src/ThirdParty_Fesl/0x004303C0_FUN_004303C0.cpp
// FUNCTION: 0x004303C0
bool TransactorImpl::FUN_004303C0(TxnPacket *packet, int id)
{
    PendingTransaction *transaction;
    if (id)
        transaction = FUN_00425020(id);
    else if (activeTransaction)
        transaction = FUN_00425020(activeTransaction);
    else
    {
        transaction = FUN_0042FC80();
        if (transaction)
            activeTransaction = transaction->id;
    }
    if (transaction)
    {
        if (FUN_00424CE0(packet, transaction))
            FUN_00425060(transaction);
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00430430_FUN_00430430.cpp
// Starts a transaction and waits for its completion.
// FUNCTION: 0x00430430
void TransactorImpl::FUN_00430430(TxnPacket *request, TxnPacket *response, unsigned timeout)
{
    response->Clear();
    if (request->GetStatusValue())
    {
        response->SetStatus(-103);
        return;
    }
    int kind = request->GetUnk28();
    if (kind != stateNotifier->GetValue())
    {
        response->SetStatus(-105);
        return;
    }
    if (dispatchDepth)
    {
        response->SetStatus(-109);
        return;
    }
    PendingTransaction *entry = FUN_0042FC80();
    entry->response = response;
    FUN_004209F0(entry, timeout);
    transactionTransport->vf04(request, entry->id);
    request->SetUnk24(entry->id);
    response->SetUnk24(entry->id);
    entry->state = 1;
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    NullLogger *log = FUN_00425C00();
    entry->debugError = log->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!entry->debugError)
    {
        if (FUN_0042FB90(request, "->B"))
        {
            response->SetStatus(-111);
            return;
        }
    }
    else
        ++submittedTransactionCount;
    CriticalSection &clock = DAT_00BF1DD4;
    FUN_0042EBD0();
    clock.Sleep(10);
    while (DAT_00C1DA20->GetConnectionState())
    {
        if (entry->state == 2 || entry->state == 0)
        {
            FUN_00425060(entry);
            return;
        }
        FUN_0042EBD0();
        clock.Sleep(10);
    }
}

// Starts an outbound transaction or reports an error.
// From src/ThirdParty_Fesl/0x004305B0_FUN_004305B0.cpp
// FUNCTION: 0x004305B0
void TransactorImpl::SendWithCallback(Fesl::TxnPacket *request, const Fesl::MemberCallback &callback, void *context,
                                      unsigned timeout)
{
    if (!callback.dispatch && !callback.storage.words[0])
    {
        Send(request);
        return;
    }
    QueueCallback queue = reinterpret_cast<QueueCallback>(&ErrorQueue::FUN_00420FF0);
    if (request->GetStatusValue())
    {
        (errors.*queue)(-103, callback, context);
        return;
    }
    int version = request->GetUnk28();
    if (version != stateNotifier->GetValue())
    {
        (errors.*queue)(-105, callback, context);
        return;
    }
    Fesl::PendingTransaction *transaction = FUN_0042FC80();
    FUN_004209F0(transaction, timeout);
    transaction->callback = callback;
    transaction->context = context;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    transaction->debugError = Fesl::FUN_00425C00()->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!transaction->debugError ? FUN_0042FB90(request, "->N") : (++submittedTransactionCount, 0))
        (errors.*queue)(-111, callback, context);
}

// From src/ThirdParty_Fesl/0x00430720_FUN_00430720.cpp
// FUNCTION: 0x00430720
int TransactorImpl::Send(TxnPacket *request)
{
    if (request->GetStatusValue())
        return -103;
    int kind = request->GetUnk28();
    if (kind != stateNotifier->GetValue())
        return -105;
    PendingTransaction *transaction = FUN_0042FC80();
    CriticalSection &clock = DAT_00BF1DD4;
    unsigned timeout = clock.GetTickCount() + 10000;
    transaction->timeout = timeout;
    if (!deadline || timeout < deadline)
        deadline = timeout;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    volatile int result = 0;
    NullLogger *log = NullLogger::GetInstance();
    transaction->debugError = log->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!transaction->debugError)
        return FUN_0042FB90(request, "->O");
    ++submittedTransactionCount;
    return result;
}

// From src/ThirdParty_Fesl/0x00430840_TransactorImpl_Nonblock.cpp
// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(Fesl::TxnPacket *request, const Fesl::MemberCallback *callback, const void *payload,
                              unsigned size, int timeout)
{
    if (!callback->dispatch && !callback->storage.words[0])
    {
        Send(request);
        return;
    }

    volatile unsigned length = size;
    if (size > 16)
    {
        length = 16;
        DAT_00C1D9E8->Printf(0,
                             "TransactorImpl::Nonblock exceeded max payload size, "
                             "payload truncated from %d down to %d bytes\n",
                             size, 16);
    }
    const FeslCallback &queued = *reinterpret_cast<const FeslCallback *>(callback);
    if (request->GetStatusValue())
    {
        errors.AddNewErrorCase(-0x67, queued, payload, length);
        return;
    }

    int owner = request->GetUnk28();
    if (owner != stateNotifier->GetValue())
    {
        errors.AddNewErrorCase(-0x69, queued, payload, length);
    }
    else
    {
        Fesl::PendingTransaction *transaction = FUN_0042FC80();
        FUN_004209F0(transaction, timeout);
        transaction->statusCallback = *callback;
        transaction->payloadSize = length;
        memcpy(transaction->payload, payload, transaction->payloadSize);
        transaction->state = 1;

        transactionTransport->vf04(request, transaction->id);
        request->SetUnk24(transaction->id);
        request->SetFlags(transactionTransport->vf18(request, 1, 0));

        transaction->debugError =
            Fesl::FUN_00425C00()->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
        if (!transaction->debugError)
        {
            if (FUN_0042FB90(request, "->N"))
                errors.AddNewErrorCase(-0x6f, queued, payload, length);
        }
        else
        {
            ++submittedTransactionCount;
            return;
        }
    }
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x00430A30_FUN_00430A30.cpp
// FUNCTION: 0x00430A30
int TransactorImpl::SendResponse(Fesl::TxnPacket *request)
{
    if (request->GetStatusValue())
        return -103;
    Fesl::ConnectionStateNotifier *a = stateNotifier;
    Fesl::TxnPacket *r = request;
    int id = r->GetUnk28();
    int actual = a->GetValue();
    if (id != actual)
        return -105;
    transactionTransport->vf04(request, request->GetUnk24());
    request->SetFlags(transactionTransport->vf18(request, 0, 0));
    _ReadWriteBarrier();
    Fesl::TxnPacket *saved = request;
    (Fesl::TxnPacket *volatile &)request = 0;
    Fesl::NullLogger *logger = Fesl::NullLogger::GetInstance();
    if (!logger->vf24(saved, transactionTransport->vf14(DAT_00C1D9E4, saved)))
        return FUN_0042FB90(saved, "->R");
    ++submittedTransactionCount;
    return (int)request;
}

// FUNCTION: 0x00430B10
ServiceHubImpl *FUN_00430B10()
{
    if (!DAT_00C1D9E4)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(ServiceHubImpl), 0);
        else
            memory = malloc(sizeof(ServiceHubImpl));
        if (memory)
            DAT_00C1D9E4 = new (memory) ServiceHubImpl;
        else
            DAT_00C1D9E4 = 0;
    }
    return DAT_00C1D9E4;
}

// Collect the matching keys before erasing their registrations from the tree.
// FUNCTION: 0x00430B70
void ServiceHubImpl::RemoveRegistrations(int value)
{
    Fesl::IntVector keys;
    for (Registrations::iterator it = registrations.begin(); it != registrations.end(); ++it)
    {
        if (it->second.target->value == value)
            keys.Append(it->first);
    }
    for (int *key = keys.Begin(); key != keys.End(); ++key)
        registrations.erase(*key);
}

// From src/ThirdParty_Fesl/0x00430D70_FUN_00430D70.cpp
// Processes an incoming FESL transaction and its payload.
// FUNCTION: 0x00430D70
void TransactorImpl::OnPacket(FeslAriesPacket *packet)
{
    const char *payload = packet->payload;
    TxnPacket data;
    data.Reset();
    data.data = const_cast<char *>(payload);
    data.chunkCount = 1;
    data.capacity = packet->size;
    data.flags = packet->subtype;
    data.messageType = packet->type;
    data.value.address = packet->fields.address;
    data.value.port = packet->fields.port;
    data.status = transactionTransport->vf0C(&data);
    int key = transactionTransport->vf08(&data);
    data.transactionId = key;
    if (transactionTransport->vf20(&data))
    {
        if (!FUN_004303C0(&data, key))
            FUN_0042F070(packet, "<-[bad]");
    }
    else if (key && !transactionTransport->vf1C(&data))
    {
        PendingTransaction *entry = FUN_00425020(key);
        if (!entry)
        {
            FUN_0042F070(packet, "<-U");
            if (!FUN_00424B90(&data))
                DAT_00C1D9E8->Printf(0, "Error: Unknown inbound txn (tid %d not found).  Dropping txn...\n", key);
        }
        else if (entry->response)
        {
            FUN_0042F070(packet, "<-B");
            entry->response->flags = data.flags;
            entry->response->messageType = data.messageType;
            entry->response->status = data.status;
            TxnPacket *block = entry->response;
            if (!block->chunkCount)
                block->AppendData(packet->payload, packet->size);
            else if (block->capacity < (unsigned)packet->size)
            {
                if (block->first)
                    block->AppendData(packet->payload, packet->size);
                else
                    block->status = -100;
            }
            else
            {
                block->length = packet->size;
                memcpy(entry->response->data, packet->payload, packet->size);
            }
            entry->state = 2;
        }
        else
        {
            FUN_0042F070(packet, entry->HasCallback() ? "<-N" : "<-O");
            if (entry->HasCallback())
            {
                ++dispatchDepth;
                entry->Invoke(&data);
                --dispatchDepth;
            }
            else if (entry->HasStatusCallback())
            {
                ++dispatchDepth;
                entry->InvokeStatusCallback(&data);
                --dispatchDepth;
            }
            FUN_00425060(entry);
        }
    }
    else
    {
        FUN_0042F070(packet, "<-A");
        FUN_00424B90(&data);
    }
}

struct FeslObject;

struct FeslResult;

struct FeslResultVtable
{
    void *pad;
    int(__thiscall *get)(FeslResult *);
};

struct FeslResult
{
    FeslResultVtable *vtable;
};

struct FeslObjectVtable
{
    void *pad[4];
    FeslResult *(__thiscall *get)(FeslObject *);
};

struct FeslObject
{
    FeslObjectVtable *vtable;
};

extern bool DAT_00C1D9FC, DAT_00C1D9FD;

void FUN_00427E20();

ServiceHubImpl *FUN_00430B10();

// Initializes Fesl services and checks the supplied object's configuration.
// FUNCTION: 0x004310B0
int FUN_004310B0(FeslObject *p)
{
    int status;
    if (!p || p != reinterpret_cast<FeslObject *>(DAT_00C1DA08))
        status = -114;
    else
    {
        if (!DAT_00C1D9E0)
        {
            void *mem = malloc(sizeof(Fesl::AllocatorImpl));
            DAT_00C1D9E0 = mem ? ::new (mem) Fesl::AllocatorImpl(FUN_0041CDD0, FUN_0041CDE0) : 0;
            DAT_00C1D9FC = 1;
        }
        if (!DAT_00C1D9E8)
        {
            Fesl::Debug::Init();
            DAT_00C1D9FD = 1;
        }
        FUN_00430B10();
        FeslResult *result = p->vtable->get(p);
        ServiceHubImpl *x = DAT_00C1D9E4;
        status = Fesl::DefaultConnectionManager::FUN_00435AA0(x, result->vtable->get(result));
        if (status)
        {
            FUN_00427E20();
            status = -115;
        }
    }
    return status;
}

namespace Fesl
{
// FUNCTION: 0x00AD5350 `Fesl::NullLogger::GetInstance'::`2'::`dynamic atexit destructor for 'fallback''
}

// FUNCTION: 0x005CF910
Fesl::SystemService *ServiceHubImpl::GetService6()
{
    return static_cast<Fesl::SystemService *>(services[6]);
}

// FUNCTION: 0x00844F90
void *ServiceHubImpl::GetService16()
{
    return services[16];
}

// FUNCTION: 0x00844FA0
void *ServiceHubImpl::GetService13()
{
    return services[13];
}

// FUNCTION: 0x00866CA0
void *ServiceHubImpl::GetService8()
{
    return services[8];
}

// FUNCTION: 0x0086E100
void *ServiceHubImpl::GetService10()
{
    return services[10];
}

namespace Fesl
{
// FUNCTION: 0x009601A0
int TxnPacket::GetStatus() const
{
    return status;
}

} // namespace Fesl

// Folded service/manager getters on ServiceHubImpl (vftable 0x00AE4968).
void *ServiceHubImpl::GetService1()
{
    return services[1];
}

void *ServiceHubImpl::GetService3()
{
    return services[5];
}

void *ServiceHubImpl::GetService4()
{
    return services[4];
}

void *ServiceHubImpl::GetService5()
{
    return services[3];
}

void *ServiceHubImpl::GetService11()
{
    return services[11];
}

void *ServiceHubImpl::GetService12()
{
    return services[12];
}

void *ServiceHubImpl::GetService15()
{
    return services[18];
}

void *ServiceHubImpl::GetService18()
{
    return services[15];
}

void *ServiceHubImpl::GetManager0()
{
    return managers[0];
}

void *ServiceHubImpl::GetManager2()
{
    return managers[2];
}

void *ServiceHubImpl::GetManager7()
{
    return managers[7];
}
