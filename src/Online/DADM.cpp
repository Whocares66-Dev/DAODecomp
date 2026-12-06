// The original translation unit of the object 0x004A49B0..0x004A9550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#define DAO_DEFINE_ACHIEVEMENT_DEFAULT
#include <limits>
#include "DADM/PacketBuffer.h"
#include "ECBase/ECString.h"
#include <new>
#include <stddef.h>

extern "C" void *__cdecl memcpy(void *dst, const void *src, size_t count);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

namespace
{
typedef DADM::PacketBuffer StdLayoutClass0;

typedef char StdOffset0_data[offsetof(StdLayoutClass0, data) == 0x0 ? 1 : -1];

typedef char StdOffset0_cursor[offsetof(StdLayoutClass0, cursor) == 0x4 ? 1 : -1];

typedef char StdOffset0_size[offsetof(StdLayoutClass0, size) == 0x8 ? 1 : -1];

typedef char StdOffset0_consumed[offsetof(StdLayoutClass0, consumed) == 0xC ? 1 : -1];

} // namespace
#include "DADM.h"
#include "OnlineFeatures.h"
#include "StartDADMServiceTask.h"
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "VC8VectorAccess.h"
#include "HttpManager.h"
#include "OfferManager.h"
#include "Offer.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PRCDownloadingContent.h"
#include "ECResMan/ResMan.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Online/HttpRequest.h"
#include "GameModeController.h"
#include <windows.h>
#include <shlobj.h>
#include <stdlib.h>
#include <string.h>
#include "dao_vc8_intrin.h"

bool IsLogSuppressed();

#include <string>
#include <vector>
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#include <tinyxml.h>
#include "ECBase/ECDynArrayOps.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);

} // namespace ECResMan
#define LOG(line, ...)                                                                                                 \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", line, 14, __VA_ARGS__)

inline StartDADMServiceTask::StartDADMServiceTask(DADM *service) : Multithreading::Task(4)
{
    dadm = service;
    started = 0;
}

__forceinline DWORD ClampPort(DWORD x, DWORD lo, DWORD hi)
{
    return (((x) > (lo) ? (x) : (lo)) < (hi) ? ((x) > (lo) ? (x) : (lo)) : (hi));
}

extern CClientExoApp *g_clientExoApp;

#include "IGUISystem.h"
#include "CCParty.h"
#include "Notifications.h"
#include <intrin.h>
#include "MD5.h"
#include "CClientOptions.h"
#include "CTlkTable.h"
#include "ECFileAccess/Aliases.h"
#include "OfferTag.h"
#include "AddInItemPriorityLess.h"
#include "DateTimeLocalization.h"
#include <algorithm>
#include <stdio.h>

extern AddInsManager g_addInsManager;

extern CClientOptions *g_ClientOptions;

extern CTlkTable *g_tlkTable;

// From src/Online/0x0049B310_OfferManager_Update.cpp

extern "C" void _ReadBarrier();

#pragma intrinsic(_ReadBarrier)

__forceinline AddInItem &PickElem(ECBase::ECDynArray<AddInItem> *a, AddInItem *first, unsigned int i)
{
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first)))
    {
        _ReadBarrier();
        return first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

__forceinline AddInItem &PickValue(ECBase::ECDynArray<AddInItem> *a, AddInItem *first, unsigned int i)
{
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first)))
    {
        _ReadBarrier();
        return a->RawFirst()[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// From src/Online/0x00497A30_OfferManager_ReleaseOfferSource.cpp

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

// out of line in the exe (0x004C3F90)
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// Defined in src/Core/ECDynArray.cpp (0x00498490).
template <> void *ECBase::ECDynArray<Offer>::At(unsigned int);

// the character's address, clamped to the terminator past the end
// (std::wstring's checked element access)
static __forceinline wchar_t *ClampedCharAt(ECBase::ECString *s, unsigned int i)
{
    if (i <= s->size())
    {
        return const_cast<wchar_t *>(s->c_str()) + i;
    }
    _ReadWriteBarrier();
    unsigned int n = s->size();
    return const_cast<wchar_t *>(s->c_str()) + n;
}

#include "ECBase/ECDynArray.h"

namespace ECResMan
{
class ErfSource;

} // namespace ECResMan
#include "LockerManager.h"
#include "LockerUploadRequest.h"
#include "GUI/GUICommunityFeatures.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIScene.h"
#include "ModuleResourceManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "SoundManager.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDate.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/NameRequest.h"
#include "Fesl/IntrusiveList.h"
#include "Fesl/AchievementDefinition.h"
#include "Fesl/GameRecord.h"
#include "Fesl/StatsReader.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "BuildVersion.h"
#include "ECFileAccess/FileAccess.h"
#include "ECResMan/ErfSource.h"
#include "LocString.h"

void OnlineDebugOutput(int, const char *);

#include "ReConnectMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <psapi.h>
#include <time.h>
#include <wininet.h>
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

extern const char *g_localeCodes[24];

extern const unsigned int DAT_00AF0440;

extern const int DAT_00AF0454;

ServiceHubImpl *FUN_0041E250();

#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TextList.h"
#include "Fesl/FeslStatService.h"
#include "ATL/CW2AEX.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/AchievementManager.h"
#include "Fesl/TxnService.h"
#include "Fesl/LegacyCommand.h"
#include "PRCGUIShared.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "IniFile.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleParametersImpl.h"

void FUN_00427E20();

void FUN_0042EBD0();

namespace DirtySDK
{
struct LockerApiRef;

void LockerApiAbort(LockerApiRef *p);

} // namespace DirtySDK

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned __int64 time, void *outString);

} // namespace DateTimeLocalization
template <> inline ECBase::ECDynArray<Online::DatedRecord>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<OnlineFeatures::Achievement>::~ECDynArray()
{
}

// From src/Online/0x004A49B0_DADM_PacketBuffer_PacketBuffer.cpp
// FUNCTION: 0x004A49B0
DADM::PacketBuffer::PacketBuffer() throw()
{
    data = 0;
    size = 0;
    consumed = 0;
    cursor = 0;
}

// From src/Online/0x004A49C0_DADM_PacketBuffer_Free.cpp
// FUNCTION: 0x004A49C0
void DADM::PacketBuffer::Free()
{
    if (data != 0)
    {
        ::operator delete(data);
    }
    data = 0;
}

// From src/Online/0x004A49E0_DADM_PacketBuffer_ReadDword.cpp
// FUNCTION: 0x004A49E0
unsigned int DADM::PacketBuffer::ReadDword()
{
    unsigned int v = *dwordCursor;
    consumed += 4;
    dwordCursor += 1;
    return v;
}

// From src/Online/0x004A49F0_DADM_PacketBuffer_ReadByte.cpp
// FUNCTION: 0x004A49F0
unsigned char DADM::PacketBuffer::ReadByte()
{
    unsigned char b = *this->cursor;
    this->count = this->count + 1;
    this->cursor = this->cursor + 1;
    return b;
}

// From src/Online/0x004A4A00_DADM_PacketBuffer_ReadWChars.cpp
// FUNCTION: 0x004A4A00
void DADM::PacketBuffer::ReadWChars(void *dest, unsigned int count)
{
    unsigned int bytes = count * 2;
    memcpy(dest, cursor, bytes);
    cursor += bytes;
    consumed += bytes;
}

// FUNCTION: 0x004A4A30
__declspec(noinline) void DADM::PacketBuffer::WriteDword(unsigned int value)
{
    *dwordCursor = value;
    dwordCursor += 1;
    consumed += 4;
}

// FUNCTION: 0x004A4A50
__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

// From src/Online/0x004A4A70_DADM_PacketBuffer_WriteBytes.cpp
// FUNCTION: 0x004A4A70
void DADM::PacketBuffer::WriteBytes(void *src, unsigned int length)
{
    memcpy(cursor, src, length);
    cursor += length;
    consumed += length;
}

// From src/Online/0x004A4AA0_DADM_PacketBuffer_WriteWChars.cpp
// FUNCTION: 0x004A4AA0
void DADM::PacketBuffer::WriteWChars(void *src, unsigned int count)
{
    unsigned int n = count * 2;
    memcpy(cursor, src, n);
    cursor += n;
    consumed += n;
}

// FUNCTION: 0x004A4AD0
void DADM::CloseHeartBeatSocket()
{
    if (state == 2 && heartBeatSocket != INVALID_SOCKET)
    {
        closesocket(heartBeatSocket);
    }
}

// From src/Online/DADM.cpp
// FUNCTION: 0x004A4AF0
bool DADM::ConnectControlSocket()
{
    if (state == 4)
    {
        return true;
    }
    controlSocket = socket(2, 1, 0);
    unsigned long ip = inet_addr("127.0.0.1");
    sockaddr sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_family = 2;
    unsigned short port = htons((unsigned short)tcpPort);
    *(unsigned short *)sa.sa_data = port;
    *(unsigned long *)&sa.sa_data[2] = ip;
    int r = connect(controlSocket, &sa, 16);
    if (r != 0)
    {
        if (controlSocket != INVALID_SOCKET)
        {
            closesocket(controlSocket);
            controlSocket = INVALID_SOCKET;
        }
        return false;
    }
    u_long mode = 1;
    int r2 = ioctlsocket(controlSocket, 0x8004667E, &mode);
    bool ok = r2 == 0;
    return ok;
}

// From src/Online/0x004A4BD0_DADM_CloseControlSocket.cpp
// FUNCTION: 0x004A4BD0
void DADM::CloseControlSocket()
{
    if (state == 4 && controlSocket != 1)
    {
        closesocket(controlSocket);
    }
}

// From src/Online/0x004A4BF0_DADM_ShutdownHeartBeat.cpp
// FUNCTION: 0x004A4BF0
void DADM::ShutdownHeartBeat()
{
    if (state == 2)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x35e, 0xe, L"Received DADM HeartBeat!");
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x35f, 0xe, L"Shutting Down DADM HeartBeat!");
        CloseHeartBeatSocket();
        state = 3;
    }
}

// From src/Online/0x004A4C70_DADM_ContentEntry_ContentEntry.cpp
// FUNCTION: 0x004A4C70
DADM::ContentEntry::ContentEntry()
{
}

// From src/Online/0x004A4CD0_DADM_SendToControlSocket.cpp
// FUNCTION: 0x004A4CD0
bool DADM::SendToControlSocket(void *data, unsigned int length)
{
    bool result = false;
    if (state == 4 && controlSocket != INVALID_SOCKET)
    {
        int n = send(controlSocket, (const char *)data, (int)length, 0);
        if (n != -1)
        {
            result = true;
        }
    }
    return result;
}

// From src/Online/0x004A4D00_DADM_QueueStartServiceTask.cpp
// FUNCTION: 0x004A4D00
bool DADM::QueueStartServiceTask()
{
    bool ok = false;
    Multithreading::Task *task = 0;
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *g = EclipseGame::Get();
        OnlineFeatures *f = g->GetOnlineFeatures();
        DADM *edi = (DADM *)((char *)f + 0x6d2c);
        if (edi != 0)
        {
            StartDADMServiceTask *t = new StartDADMServiceTask(edi);
            Multithreading::ThreadManager::Get()->QueueTask(t, task);
            ok = true;
        }
    }
    return ok;
}

// From src/Online/0x004A4DC0_DADM_StartService.cpp
// FUNCTION: 0x004A4DC0
bool DADM::StartService()
{
    SC_HANDLE manager = OpenSCManagerW(0, 0, 0x20015);
    if (!manager)
    {
        LOG(0x6c4, L"OpenSCManager failed (%d)", GetLastError());
        return false;
    }
    SC_HANDLE service = OpenServiceW(manager, L"DAUpdaterSvc", 0x20015);
    if (!service)
    {
        LOG(0x6ce, L"OpenService failed (%d)", GetLastError());
        CloseServiceHandle(manager);
        return false;
    }
    SERVICE_STATUS_PROCESS status;
    DWORD needed;
    if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &needed))
    {
        LOG(0x6dc, L"QueryServiceStatusEx failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    if (status.dwCurrentState != SERVICE_STOPPED)
    {
        if (status.dwCurrentState != SERVICE_STOP_PENDING)
        {
            LOG(0x6e5, L"Cannot start the service because it is already running");
            CloseServiceHandle(service);
            CloseServiceHandle(manager);
            return true;
        }
        do
        {
            DWORD start = GetTickCount();
            DWORD checkpoint = status.dwCheckPoint;
            DWORD wait = status.dwWaitHint / 10;
            if (wait < 1000)
                wait = 1000;
            else if (wait > 10000)
                wait = 10000;
            Sleep(wait);
            if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &needed))
            {
                LOG(0x70d, L"QueryServiceStatusEx failed (%d)", GetLastError());
                CloseServiceHandle(service);
                CloseServiceHandle(manager);
                return false;
            }
            if (status.dwCheckPoint > checkpoint)
            {
                start = GetTickCount();
                checkpoint = status.dwCheckPoint;
            }
            else if (GetTickCount() - start > status.dwWaitHint)
            {
                LOG(0x71d, L"Timeout waiting for service to stop");
                CloseServiceHandle(service);
                CloseServiceHandle(manager);
                return false;
            }
        } while (status.dwCurrentState == SERVICE_STOP_PENDING);
    }
    if (!StartServiceW(service, 0, 0))
    {
        LOG(0x72a, L"StartService failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    LOG(0x731, L"Service start pending...");
    if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &needed))
    {
        LOG(0x73b, L"QueryServiceStatusEx failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    DWORD start = GetTickCount();
    DWORD checkpoint = status.dwCheckPoint;
    while (status.dwCurrentState == SERVICE_START_PENDING)
    {
        DWORD wait = status.dwWaitHint / 10;
        if (wait < 1000)
            wait = 1000;
        else if (wait > 10000)
            wait = 10000;
        Sleep(wait);
        if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &needed))
        {
            LOG(0x75e, L"QueryServiceStatusEx failed (%d)", GetLastError());
            break;
        }
        if (status.dwCheckPoint > checkpoint)
        {
            start = GetTickCount();
            checkpoint = status.dwCheckPoint;
        }
        else if (GetTickCount() - start > status.dwWaitHint)
            break;
    }
    bool result = false;
    if (status.dwCurrentState == SERVICE_RUNNING)
    {
        LOG(0x777, L"Service started successfully.");
        result = true;
    }
    else
    {
        LOG(0x780,
            L"Service not started. Current State: %d - Exit Code: %d - Check "
            L"Point: %d - Wait Hint: %d",
            status.dwCurrentState, status.dwWin32ExitCode, status.dwCheckPoint, status.dwWaitHint);
    }
    CloseServiceHandle(service);
    CloseServiceHandle(manager);
    return result;
}

// FUNCTION: 0x004A52B0
void DADM::RequestOfferReset()
{
    offerXmlRequestPending = 1;
    offersXmlLoaded = 0;
}

// From src/Online/0x004A52C0_DADM_RequestEntitlementRefresh.cpp
// FUNCTION: 0x004A52C0
void DADM::RequestEntitlementRefresh()
{
    entitlementRefreshPending = 1;
}

// FUNCTION: 0x004A52D0
bool DADM::LastContentOperationSucceeded()
{
    return contentOperationFailed == 0;
}

// From src/Online/0x004A52E0_DADM_IsIdle.cpp
// FUNCTION: 0x004A52E0
bool DADM::IsIdle()
{
    return isBusy == 0;
}

// From src/Online/0x004A52F0_DADM_IsGameModePregame.cpp
// FUNCTION: 0x004A52F0
bool DADM::IsGameModePregame()
{
    bool result = false;
    if (g_clientExoApp != 0)
    {
        GameModeController *gm = g_clientExoApp->gameModeController;
        if (gm != 0)
        {
            result = (gm->currentMode == 8);
        }
    }
    return result;
}

// From src/Online/0x004A5310_DADM_ContentEntry_ContentEntry.cpp
// FUNCTION: 0x004A5310
DADM::ContentEntry::~ContentEntry()
{
}

// From src/Online/0x004A5380_DADM_MessageEntry_MessageEntry.cpp
// FUNCTION: 0x004A5380
DADM::MessageEntry::~MessageEntry()
{
}

// From src/Online/0x004A53F0_DADM_OfferEntry_OfferEntry.cpp
// FUNCTION: 0x004A53F0
DADM::OfferEntry::~OfferEntry()
{
}

// From src/Online/0x004A5470_DADM_OfferEntry_OfferEntry.cpp
// FUNCTION: 0x004A5470
DADM::OfferEntry::OfferEntry()
{
}

// From src/Online/0x004A54E0_DADM_SetBusy.cpp
// FUNCTION: 0x004A54E0
void DADM::SetBusy()
{
    isBusy = true;
}

// FUNCTION: 0x004A54F0
void DADM::ClearBusy(int a0)
{
    isBusy = false;
}

// From src/Online/0x004A5500_DADM_BeginContentEvent.cpp
// FUNCTION: 0x004A5500
void DADM::BeginContentEvent(bool installed)
{
    if (ECResMan::Manager() != 0)
    {
        ECResMan::ResMan *p = ECResMan::Manager();
        p->sweepSuspendCount = p->sweepSuspendCount + 1;
    }
    if (!installed)
    {
        contentOperationFailed = true;
    }
}

// From src/Online/0x004A5530_DADM_MessageEntry_MessageEntry.cpp
// FUNCTION: 0x004A5530
DADM::MessageEntry::MessageEntry()
{
}

// FUNCTION: 0x004A5590
DADM::PacketBuffer::~PacketBuffer() throw()
{
    Free();
}

// From src/Online/0x004A55A0_DADM_PacketBuffer_Allocate.cpp
// FUNCTION: 0x004A55A0
bool DADM::PacketBuffer::Allocate(unsigned int size)
{
    Free();
    void *dst = ::operator new(size);
    data = dst;
    this->size = size;
    cursor = static_cast<unsigned char *>(dst);
    consumed = 0;
    if (dst == 0)
    {
        return false;
    }
    memset(dst, 0, size);
    return true;
}

// From src/Online/0x004A55F0_DADM_PacketBuffer_Append.cpp
// FUNCTION: 0x004A55F0
DADM::PacketBuffer *DADM::PacketBuffer::Append(void *appendData, unsigned int length)
{
    PacketBuffer *r = new PacketBuffer();
    if (data != 0)
    {
        r->Allocate(size + length);
        memcpy(r->data, data, size);
        memcpy(static_cast<char *>(r->data) + size, appendData, length);
    }
    return r;
}

// From src/Online/0x004A5660_DADM_PacketBuffer_ReadWString.cpp
// FUNCTION: 0x004A5660
ECBase::ECString DADM::PacketBuffer::ReadWString()
{
    unsigned int bytes = ReadDword();
    unsigned int count = bytes >> 1;
    __assume(count <= 0x7fffffffu);
    wchar_t *buffer = new wchar_t[count + 1];
    ReadWChars(buffer, count);
    ECBase::ECString result(buffer, count);
    delete[] buffer;
    return result;
}

// From src/Online/0x004A56C0_StartDADMServiceTask_Execute.cpp
// FUNCTION: 0x004A56C0
int StartDADMServiceTask::Execute(float arg)
{
    if (this->dadm != 0)
    {
        this->started = this->dadm->StartService();
    }
    delete this;
    return 3;
}

// FUNCTION: 0x004A56F0 ECBase::ECDynArray<DADM::ContentEntry*>::At

// FUNCTION: 0x004A5720 ECBase::ECDynArray<DADM::MessageEntry*>::At

// FUNCTION: 0x004A5750
void DADM::PacketBuffer::WriteWString(const ECBase::PoolString &str)
{
    unsigned int count = str.size();
    WriteDword(count * 2);
    WriteWChars((void *)str.c_str(), count);
}

// From src/Online/0x004A5790_DADM_Initialize.cpp
// FUNCTION: 0x004A5790
bool DADM::Initialize(bool a, bool b, bool c, bool d, bool e)
{
    WSADATA wsa;
    wchar_t path[260];
    autoDownloadOffers = a;
    autoDownloadNewEntitlements = b;
    autoDownloadOldEntitlements = c;
    autoInstall = d;
    installPromptInGame = e;
    offersXmlLoaded = 0;
    if (state == 1)
    {
        if (QueueStartServiceTask())
        {
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get())
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x168, 0xe, L"Service was started!");
            }
        }
        else
        {
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get())
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x16c, 0xe,
                               L"Service was not started!");
            }
            connectFailureCount++;
        }
        if (WSAStartup(0x202, &wsa) != 0)
        {
            state = 1;
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get())
                {
                    int err = WSAGetLastError();
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x176, 0xe, L"WSAStarup failed! [%d]",
                               err);
                }
            }
            return false;
        }
        state = 3;
    }
    if (SHGetFolderPathW(0, 5, 0, 0, path) == 0)
    {
        documentsPath.Assign(path);
        unsigned int len = documentsPath.length();
        unsigned int idx = len - 1;
        const wchar_t *ps = (idx <= len) ? (documentsPath.c_str() + idx) : (documentsPath.c_str() + len);
        if (*ps != L'\\')
            documentsPath.append(L"\\");
        documentsPath.append(L"BioWare\\Dragon Age");
    }
    return true;
}

// From src/Online/0x004A5980_DADM_UpdateContentProgress.cpp
// FUNCTION: 0x004A5980
void DADM::UpdateContentProgress(bool isNew, int index)
{
    if (*contentEntries.GetOrDefault(index) != 0)
    {
        if ((*contentEntries.GetOrDefault(index))->isKnownOffer != 0)
            return;
    }
    if (EclipseGame::Get() != 0)
    {
        ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (cm != 0)
        {
            int status = 3;
            float ratio = (float)(*contentEntries.GetOrDefault(index))->progress /
                          (float)(*contentEntries.GetOrDefault(index))->progressTotal;
            int percent = (int)(ratio * 100.0);
            if (percent >= 100)
                status = 2;
            cm->UpdateDownloadProgress(&(*contentEntries.GetOrDefault(index))->name24, status, percent,
                                       (*contentEntries.GetOrDefault(index))->requestId, true, true);
        }
    }
}

// From src/Online/0x004A5B00_DADM_SendConfiguration.cpp
// FUNCTION: 0x004A5B00
bool DADM::SendConfiguration(const ECBase::PoolString &idString)
{
    PacketBuffer *a = new PacketBuffer();
    unsigned int len = idString.size() * 2 + 5;
    a->Allocate(len);
    a->WriteByte(0x0c);
    a->WriteWString(idString);
    PacketBuffer *b = new PacketBuffer();
    b->Allocate(len + 4);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    unsigned int n = b->size;
    void *data = b->data;
    return SendToControlSocket(data, n);
}

// From src/Online/0x004A5BA0_DADM_FindMessageByRequestId.cpp
// FUNCTION: 0x004A5BA0
DADM::MessageEntry *DADM::FindMessageByRequestId(int id)
{
    MessageEntry *result = 0;
    unsigned count = messages.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (messages[i]->requestId == id)
        {
            result = messages[i];
            break;
        }
    }
    return result;
}

// FUNCTION: 0x004A5C50
void DADM::RestartToInstall()
{
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetSaveLoginOptionAndSave();
    }
    if (EclipseGame::Get() != 0)
    {
        ECBase::ECString restartArgs(L"-auto -restartgame -rqst");
        EclipseGame::Get()->hasPendingUpdate = 1;
        for (unsigned int i = 0; i < messages.InlineSize(); ++i)
        {
            if (*messages.GetOrDefault(i) != 0 && (*messages.GetOrDefault(i))->state == 0xc)
            {
                ECBase::ECString::Format(&restartArgs, L"%s %d", restartArgs.c_str(),
                                         (*messages.GetOrDefault(i))->requestId);
            }
        }
        EclipseGame *game = EclipseGame::Get();
        game->str1C4 = restartArgs;
        EclipseGame::Get()->Restart(true);
    }
}

// From src/Online/0x004A5DF0_DADM_IsOfferKnown.cpp
// FUNCTION: 0x004A5DF0
bool DADM::IsOfferKnown(const ECBase::ECString &name, const ECBase::ECString &key, const ECBase::ECString &)
{
    bool known = false;
    for (unsigned int i = 0; i < offers.InlineSize(); ++i)
    {
        OfferEntry *entry = offers[i];
        if (entry && entry->first == name && entry->second == key)
        {
            known = true;
            break;
        }
    }
    if (!known && EclipseGame::Get() != 0)
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr != 0)
        {
            ECBase::ECDynArray<AddInItem> *items = features->offerMgr->GetAddInItems();
            if (items)
            {
                for (unsigned int i = 0; i < items->GetCount(); ++i)
                {
                    if ((*items)[i].w38 == key)
                    {
                        known = true;
                        break;
                    }
                }
            }
        }
    }
    return known;
}

// FUNCTION: 0x004A5F10
bool __fastcall OfferManager::HasOffer(DADM *, OfferStringArg, OfferStringArg name)
{
    bool result = false;
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr != 0)
        {
            ECBase::ECDynArray<Offer> *list = features->offerMgr->GetOfferList();
            if (list != 0)
            {
                for (unsigned int i = 0; i < list->size(); ++i)
                {
                    if ((*list)[i].contentId == *name.value)
                    {
                        result = true;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

__declspec(noinline) ECBase::ECDynArray<AddInItem> *OfferManager::GetAddInItems()
{
    return &addIns0;
}

// FUNCTION: 0x004A5FE0
void DADM::ApplyPendingInstall()
{
    RestartToInstall();
}

// FUNCTION: 0x004A5FF0
bool DADM::IsOfferAvailable(Offer *offer)
{
    bool available = true;

    for (unsigned int i = 0; i < messages.InlineSize(); ++i)
    {
        if (messages[i]->name4 == L"dragonage_na" && messages[i]->name20 == offer->contentId &&
            messages[i]->name3c == offer->version)
        {
            available = false;
            break;
        }
    }

    if (available)
    {
        AddInsManager *addIns = EclipseGame::Get()->GetAddInManager();
        for (unsigned int i = 0; i < addIns->GetCount(); ++i)
        {
            if ((*addIns)[i].w1c == offer->contentId && (*addIns)[i].wfc == offer->version)
            {
                available = false;
                break;
            }
        }
    }

    return available;
}

// From src/Online/0x004A61A0_DADM_CountMessagesOfKind.cpp
// FUNCTION: 0x004A61A0
int DADM::CountMessagesOfKind(int kind, bool onlyUnknown)
{
    int count = 0;
    for (unsigned i = 0; i < messages.InlineSize(); ++i)
    {
        if (messages[i] && messages[i]->state == kind)
        {
            if (!onlyUnknown || !IsOfferKnown(messages[i]->name4, messages[i]->name20, messages[i]->name3c))
                ++count;
        }
    }
    return count;
}

// FUNCTION: 0x004A62E0 ECBase::ECDynArray<unsigned int>::RemoveAt

// From src/Online/0x004A63D0_DADM_RemoveContentEntry.cpp
// FUNCTION: 0x004A63D0
void DADM::RemoveContentEntry(int requestId, int kind)
{
    if (kind != 1 && kind != 4 && kind != 6)
    {
        unsigned i = 0;
        while (i < contentEntries.size())
        {
            if ((*contentEntries.GetOrDefault(i))->requestId == requestId)
            {
                ((ECBase::ECDynArray<unsigned int> *)&contentEntries)->RemoveAt(i);
                break;
            }
            ++i;
        }
        if (EclipseGame::Get())
        {
            ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
            if (cm)
            {
                AttrDownloading *field = &cm->field_0xA4;
                ECBase::ECDynArray<PRCDownloadingContent *> *arr = field->GetValueAddress();
                unsigned j = 0;
                if (((std::vector<unsigned int> *)arr)->size() > 0)
                {
                    do
                    {
                        if ((*arr->GetOrDefault(j))->a0d0.Get() == requestId)
                        {
                            ((ECBase::ECDynArray<unsigned int> *)arr)->RemoveAt(j);
                            break;
                        }
                        ++j;
                    } while (j < ((std::vector<unsigned int> *)arr)->size());
                }
                field->NotifyObservers();
            }
        }
    }
}

// FUNCTION: 0x004A69B0
DADM::DADM()
    : state(1), isBusy(0), heartBeatSocket(-1), pendingPacketSize(0), hasPendingPacketSize(0),
      offerXmlRequestPending(0), entitlementRefreshPending(0), autoDownloadOffers(1), autoDownloadNewEntitlements(1),
      autoDownloadOldEntitlements(0), autoInstall(1), installPromptInGame(0), optionsChanged(0), isConfigured(0),
      contentOperationFailed(0), addInWarningShown(0), failureLimitReached(0), tcpPort(8000), udpPort(8001),
      disconnectCount(0), connectFailureCount(0)
{
    DWORD size;
    DWORD type;
    HKEY key;
    DWORD tcp;
    DWORD udp;
    addressLen = 0x10;
    type = 4;
    size = 4;
    LONG r1;
    LONG r2;
    if (RegOpenKeyExW((HKEY)0x80000002, L"SOFTWARE\\BioWare\\Dragon Age", 0, 1, &key) == 0)
    {
        r1 = RegQueryValueExW(key, L"DAUGameTCPPort", 0, &type, (LPBYTE)&tcp, &size);
        r2 = RegQueryValueExW(key, L"DAUGameUDPPort", 0, &type, (LPBYTE)&udp, &size);
        RegCloseKey(key);
        if (r1 == 0)
        {
            tcpPort = ClampPort(tcp, 1, 65535);
        }
        if (r2 == 0)
        {
            udpPort = ClampPort(udp, 1, 65535);
        }
    }
}

// From src/Online/0x004A6BA0_DADM_HandleDisconnect.cpp
// FUNCTION: 0x004A6BA0
void DADM::HandleDisconnect()
{
    disconnectCount = disconnectCount + 1;
    if (!IsLogSuppressed() && EngineServices::Get() != 0)
    {
        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x241, 0xe,
                   L"Disconnected from DADM Control Server!");
    }
    CloseControlSocket();
    state = 3;
    messages.Clear(false);
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = f->contentManager;
        if (cm != 0)
        {
            AttrDownloading *s = &cm->field_0xA4;
            s->GetValueAddress()->DeleteAll(false);
            s->NotifyObservers();
            cm->MarkProgressDirty();
        }
    }
    if (ECResMan::Manager() != 0)
    {
        int n = ECResMan::Manager()->sweepSuspendCount;
        while (0 < n)
        {
            ECResMan::Manager()->sweepSuspendCount += -1;
            n = ECResMan::Manager()->sweepSuspendCount;
        }
    }
    isBusy = 0;
}

// From src/Online/0x004A6C70_DADM_QueueDownloadRequest.cpp
// FUNCTION: 0x004A6C70
bool DADM::QueueDownloadRequest(void *s1, void *s2, void *s3, void *s4, bool flag)
{
    PacketBuffer *a = new PacketBuffer();
    unsigned int total = (unsigned int)static_cast<ECBase::ECString *>(s1)->size() +
                         (unsigned int)static_cast<ECBase::ECString *>(s2)->size() +
                         (unsigned int)static_cast<ECBase::ECString *>(s3)->size() +
                         (unsigned int)static_cast<ECBase::ECString *>(s4)->size();
    unsigned int size = total * 2 + 0x12;
    a->Allocate(size);
    a->WriteByte(1);
    a->WriteWString(*(const ECBase::PoolString *)s1);
    a->WriteWString(*(const ECBase::PoolString *)s2);
    a->WriteWString(*(const ECBase::PoolString *)s3);
    a->WriteWString(*(const ECBase::PoolString *)s4);
    a->WriteByte(flag);
    PacketBuffer *b = new PacketBuffer();
    s3 = b;
    b->Allocate(size + 4);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back((unsigned int &)s3);
    return true;
}

// From src/Online/0x004A6D60_DADM_QueueCommand5.cpp
// FUNCTION: 0x004A6D60
bool DADM::QueueCommand5(int value)
{
    PacketBuffer *a = new PacketBuffer();
    a->Allocate(5);
    a->WriteByte(5);
    a->WriteDword(value);
    PacketBuffer *b = new PacketBuffer();
    value = (int)b;
    b->Allocate(9);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int *)&value);
    return true;
}

// From src/Online/0x004A6E00_DADM_QueueCommand8.cpp
// FUNCTION: 0x004A6E00
bool DADM::QueueCommand8(int value, int unused, bool flag)
{
    PacketBuffer *a = new PacketBuffer();
    a->Allocate(6);
    a->WriteByte(0x08);
    a->WriteDword(value);
    a->WriteByte(flag);
    PacketBuffer *b = new PacketBuffer();
    value = (int)b;
    b->Allocate(10);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int *)&value);
    return true;
}

// From src/Online/0x004A6EB0_DADM_QueueCommand10.cpp
// FUNCTION: 0x004A6EB0
bool DADM::QueueCommand10(int value, int unused)
{
    PacketBuffer *a = new PacketBuffer();
    a->Allocate(5);
    a->WriteByte(0x0a);
    a->WriteDword(value);
    PacketBuffer *b = new PacketBuffer();
    value = (int)b;
    b->Allocate(9);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int *)&value);
    return true;
}

// From src/Online/0x004A6F50_DADM_ClearContentEntries.cpp
// FUNCTION: 0x004A6F50
void DADM::ClearContentEntries()
{
    for (unsigned i = 0; i < contentEntries.InlineSize(); ++i)
    {
        if (contentEntries[i] != 0)
        {
            delete contentEntries[i];
            contentEntries[i] = 0;
        }
    }
    contentEntries.Clear(false);
}

// From src/Online/0x004A7020_DADM_ClearMessageEntries.cpp
// FUNCTION: 0x004A7020
void DADM::ClearMessageEntries()
{
    for (unsigned i = 0; i < messages.InlineSize(); ++i)
    {
        if (messages[i] != 0)
        {
            delete messages[i];
            messages[i] = 0;
        }
    }
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&messages)->Clear(false);
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->contentManager != 0)
        {
            f->contentManager->MarkProgressDirty();
        }
    }
}

// From src/Online/0x004A7110_DADM_ClearOfferEntries.cpp
// FUNCTION: 0x004A7110
void DADM::ClearOfferEntries()
{
    for (unsigned i = 0; i < offers.InlineSize(); ++i)
    {
        if (offers[i] != 0)
        {
            delete offers[i];
            offers[i] = 0;
        }
    }
    offers.Clear(false);
}

static __forceinline void ReadOfferField(TiXmlElement *offer, const char *key, DADM::OfferEntry *entry,
                                         ECBase::ECString DADM::OfferEntry::*field)
{
    const TiXmlNode *node = offer->FirstChild(key);
    if (node && node->ToElement())
        entry->*field = node->ToElement()->GetText();
}

static __forceinline void ReadOffer(DADM &service, DADM::OfferEntry *entry, TiXmlElement *offer)
{
    ReadOfferField(offer, "ParentContentID", entry, &DADM::OfferEntry::first);
    ReadOfferField(offer, "ContentID", entry, &DADM::OfferEntry::second);
    ReadOfferField(offer, "Version", entry, &DADM::OfferEntry::third);
    ReadOfferField(offer, "DADMP", entry, &DADM::OfferEntry::fourth);

    if (EclipseGame::Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr)
        {
            ECBase::ECDynArray<AddInItem> *items = features->offerMgr->GetAddInItems();
            if (items)
            {
                for (unsigned i = 0; i < items->GetCount(); ++i)
                {
                    if (static_cast<AddInItem *>(items->At(i))->w38 == entry->second)
                        return;
                }
            }
        }
    }

    service.offers.push_back(entry);
}

// FUNCTION: 0x004A71E0
bool DADM::ParseOfferXmlQueryResponse(ECBase::ECString *xmlText)
{
    TiXmlDocument doc("DADMOfferXml");
    doc.Parse(xmlText->ToNarrow().c_str(), 0, TIXML_ENCODING_UNKNOWN);
    TiXmlElement *root = doc.FirstChildElement();
    if (root && root->FirstChild())
    {
        if (strcmp(root->Value(), "DADMOffers") != 0)
        {
            ECBase::ECString error(
                L"ParseOfferXmlQueryResponse() is not parsing a valid offer xml query. Must contain DADMOffers.");
            return false;
        }
        for (TiXmlElement *offer = root->FirstChildElement("DADMOffer"); offer;
             offer = offer->NextSiblingElement("DADMOffer"))
            ReadOffer(*this, new OfferEntry, offer);
        offersXmlLoaded = true;
        return true;
    }
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", 0x957, 0,
                   L"ParseOfferXmlQueryResponse() : No Offers XML, maybe no internet connection?");
    return false;
}

static __forceinline DADM::MessageEntry *NewMessageEntry()
{
    return new DADM::MessageEntry();
}

// FUNCTION: 0x004A7620
void DADM::ApplyInstalledContent(bool apply, bool success)
{
    if (ECResMan::Manager() != 0 && ECResMan::Manager()->sweepSuspendCount > 0)
    {
        ECResMan::Manager()->sweepSuspendCount--;
    }
    if (apply && EclipseGame::Get() != 0 && ECResMan::Manager() != 0)
    {
        OnlineFeatures *of = EclipseGame::Get()->GetOnlineFeatures();
        OfferManager *om = of->offerMgr;
        if (om != 0)
        {
            om->SnapshotAddInItems();
        }
        if (EclipseGame::Get() != 0 && EclipseGame::Get()->restartRequested == 0 &&
            EclipseGame::Get()->autosavingForRestart == 0)
        {
            ECBase::ECDynArray<ECBase::ECString> names(0);
            names.push_back(L"WRITE_OVERRIDE:");
            names.push_back(L"WRITE_DATA:");
            ECResMan::Manager()->RescanDirectorySources(&names);
            ECResMan::ReloadChangedResources(1);
        }
        if (success)
        {
            if (om != 0)
            {
                om->addInTelemetryPending = true;
            }
        }
        else
        {
            if (!addInWarningShown && EclipseGame::Get() != 0 && EclipseGame::Get() != 0)
            {
                AddInsManager *arr = EclipseGame::Get()->GetAddInManager();
                unsigned int index = 0;
                unsigned int count = arr->GetCount();
                if (count > 0)
                {
                    do
                    {
                        AddInRecord *rec = static_cast<AddInRecord *>(arr->At(index));
                        if (rec->b177 == 0)
                        {
                            OnlineFeatures *of2 = EclipseGame::Get()->GetOnlineFeatures();
                            PRCGUIShared *t = of2->contentManager2;
                            _ReadWriteBarrier();
                            if (t != 0)
                            {
                                t->ShowDialogBoxOk(0x63591);
                                addInWarningShown = true;
                            }
                            break;
                        }
                        index++;
                        count = arr->GetCount();
                    } while (index < count);
                }
            }
            OnlineFeatures *of3 = EclipseGame::Get()->GetOnlineFeatures();
            if (of3->contentManager != 0)
            {
                of3->contentManager->Refresh(1, 1);
                if (g_clientExoApp != 0)
                {
                    GameModeController *gmc = g_clientExoApp->gameModeController;
                    if (gmc != 0 && gmc->currentMode == 8)
                    {
                        g_clientExoApp->moduleInfos.GetValueAddress()->DeleteAll(false);
                        CClientExoApp *app = g_clientExoApp;
                        app->RefreshModuleInfoList(app->moduleInfos.GetValueAddress());
                        g_clientExoApp->moduleInfos.NotifyObservers();
                    }
                }
            }
        }
    }
    contentOperationFailed = false;
}

// From src/Online/0x004A78A0_DADM_AddMessageEntry.cpp
// FUNCTION: 0x004A78A0
DADM::MessageEntry *DADM::AddMessageEntry(int requestId, void *s1, void *s2, void *s3, int kind)
{
    DADM::MessageEntry *entry;
    {
        entry = NewMessageEntry();
    }
    {
        entry->requestId = requestId;
        entry->name4 = *(const ECBase::ECString *)s1;
        entry->name20 = *(const ECBase::ECString *)s2;
        entry->name3c = *(const ECBase::ECString *)s3;
        entry->state = kind;
        messages.push_back(entry);
    }
    return entry;
}

// From src/Online/0x004A7950_DADM_Shutdown.cpp
// FUNCTION: 0x004A7950
void DADM::Shutdown()
{
    if (state == 2)
    {
        CloseHeartBeatSocket();
    }
    else if (state == 4)
    {
        CloseControlSocket();
    }
    if (state != 1)
    {
        WSACleanup();
    }
    ClearContentEntries();
    ClearMessageEntries();
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = f->contentManager;
        if (cm != 0)
        {
            AttrDownloading *arr = &cm->field_0xA4;
            arr->GetValueAddress()->DeleteAll(false);
            arr->NotifyObservers();
            cm->MarkProgressDirty();
        }
    }
    state = 1;
}

// From src/Online/0x004A79F0_DADM_OpenHeartBeatSocket.cpp
// FUNCTION: 0x004A79F0
bool DADM::OpenHeartBeatSocket()
{
    if (state == 2)
    {
        return true;
    }
    ClearContentEntries();
    ClearMessageEntries();
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = of->contentManager;
        if (cm != 0)
        {
            cm->field_0xA4.GetValueAddress()->DeleteAll(false);
            cm->field_0xA4.NotifyObservers();
            cm->MarkProgressDirty();
        }
    }
    heartBeatSocket = socket(2, 2, 0);
    unsigned *p = (unsigned *)malloc(16);
    memset(p, 0, 16);
    *(unsigned short *)p = 2;
    ((unsigned short *)p)[1] = htons((unsigned short)udpPort);
    if (bind(heartBeatSocket, (sockaddr *)p, 16) == -1)
    {
        free(p);
        return false;
    }
    free(p);
    unsigned long mode = 1;
    if (ioctlsocket(heartBeatSocket, 0x8004667e, &mode) == 0)
    {
        QueueStartServiceTask();
        return true;
    }
    return false;
}

// From src/Online/0x004A7AF0_DADM_RequestDownloadOf.cpp
// FUNCTION: 0x004A7AF0
void DADM::RequestDownloadOf(void *message)
{
    if (message)
    {
        SetBusy();
        bool ok = QueueCommand10(*(int *)message, (int)this);
        if (!ok)
        {
            ClearBusy(0);
        }
    }
}

struct OfferInstallMessage
{
    int unk0;
    ECBase::ECString first;
    ECBase::ECString second;
    ECBase::ECString third;
};

// From src/Online/0x004A7B20_DADM_RequestInstall.cpp
// FUNCTION: 0x004A7B20
void DADM::RequestInstall(void *message)
{
    if (message != 0)
    {
        OfferInstallMessage *request = static_cast<OfferInstallMessage *>(message);
        bool installed = IsOfferKnown(request->first, request->second, request->third);
        BeginContentEvent(installed);
        bool ok = QueueCommand8(*(int *)message, (int)this, false);
        if (!ok)
        {
            ApplyInstalledContent(false, installed);
        }
    }
}

// FUNCTION: 0x004A7B80
void DADM::ProcessStatusMessage(int requestId, ECBase::ECString *s1, ECBase::ECString *s2, ECBase::ECString *s3,
                                int kind)
{
    bool dirty = true, checkPrompt = false;
    int contentIndex = -1, messageIndex = -1, downloadIndex = -1;
    ContentManager *cm = 0;
    PRCGUIShared *popup = 0;
    if (EclipseGame::Get())
    {
        cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        popup = EclipseGame::Get()->GetOnlineFeatures()->contentManager2;
    }
    unsigned i;
    for (i = 0; i < contentEntries.size(); ++i)
    {
        if (contentEntries[i] && contentEntries[i]->requestId == requestId)
        {
            contentIndex = i;
            break;
        }
    }
    for (i = 0; i < messages.size(); ++i)
    {
        if (messages[i] && messages[i]->name4 == *s1 && messages[i]->name20 == *s2 && messages[i]->name3c == *s3)
        {
            if (messages[i]->requestId == -1)
                messages[i]->requestId = requestId;
            messageIndex = i;
            break;
        }
    }
    if (cm)
    {
        AttrDownloading *field = &cm->field_0xA4;
        ECBase::ECDynArray<PRCDownloadingContent *> *arr = field->GetValueAddress();
        for (unsigned j = 0; j < arr->size(); ++j)
        {
            if ((*arr)[j]->a0d0.Get() == requestId)
            {
                downloadIndex = j;
                break;
            }
        }
        field->NotifyObservers();
    }
    if (kind == 8)
    {
        if (contentIndex >= 0 && contentIndex < (int)contentEntries.size())
            contentEntries.RemoveAt(contentIndex);
        if (messageIndex >= 0 && messageIndex < (int)messages.size())
            messages.RemoveAt(messageIndex);
        if (cm)
        {
            AttrDownloading *field = &cm->field_0xA4;
            ECBase::ECDynArray<PRCDownloadingContent *> *arr = field->GetValueAddress();
            if (downloadIndex >= 0 && downloadIndex < (int)arr->InlineSize())
                arr->RemoveAt(downloadIndex);
            field->NotifyObservers();
        }
    }
    else
    {
        MessageEntry *message = 0;
        bool same = false;
        if (messageIndex >= 0 && messageIndex < (int)messages.size())
        {
            message = messages[messageIndex];
            same = messages[messageIndex]->state == kind;
        }
        if (!same && messageIndex != -1 && message)
        {
            if (kind == 5)
            {
                if (EclipseGame::Get())
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50434943, s2, 0);
                ApplyInstalledContent(true, IsOfferKnown(message->name4, message->name20, message->name3c));
            }
            else if (kind == 6)
            {
                if (cm)
                {
                    int failures = cm->IncrementInstallFailCount(s2);
                    if (popup && failures >= 2)
                        popup->ShowDownloadFailedPopup();
                }
                ApplyInstalledContent(false, IsOfferKnown(message->name4, message->name20, message->name3c));
            }
            else if (kind == 7)
            {
                ApplyInstalledContent(false, IsOfferKnown(message->name4, message->name20, message->name3c));
            }
            else if (kind == 10)
            {
                if (cm)
                {
                    int failures = cm->IncrementDownloadFailCount(s2);
                    if (popup && failures >= 2)
                        popup->ShowDownloadFailedPopup();
                }
                checkPrompt = true;
            }
            else if (kind == 4)
            {
                if (EclipseGame::Get())
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50434443, s2, 0);
            }
            else if (kind == 12)
            {
                ClearBusy(1);
                checkPrompt = true;
            }
            else if (kind == 13)
            {
                if (cm)
                {
                    int failures = cm->IncrementInstallFailCount(s2);
                    if (popup && failures >= 2)
                        popup->ShowDownloadFailedPopup();
                }
                ClearBusy(0);
                checkPrompt = true;
            }
        }
        if (kind == 4 || kind == 11 || kind == 12 || kind == 13 || kind == 9 || kind == 5 || kind == 6 || kind == 7)
        {
            if (contentIndex >= 0 && contentIndex < (int)contentEntries.size())
                contentEntries.RemoveAt(contentIndex);
        }
        if (message)
            message->state = kind;
        else
            AddMessageEntry(requestId, s1, s2, s3, kind);
        if (checkPrompt && !IsGameModePregame() && !IsOfferKnown(*s1, *s2, *s3) && installPromptInGame)
        {
            int waiting = CountMessagesOfKind(12, true);
            int active = CountMessagesOfKind(11, true) + CountMessagesOfKind(4, true) + CountMessagesOfKind(3, true) +
                         CountMessagesOfKind(2, true);
            if (waiting > 0 && active == 0 && cm)
                cm->field_0x1EC = 1;
        }
        if (cm)
        {
            if (downloadIndex == -1)
            {
                if (!IsOfferKnown(*s1, *s2, *s3) && offersXmlLoaded == 1)
                {
                    int percent = 0;
                    switch (kind)
                    {
                    case 2:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 9:
                    case 11:
                    case 12:
                    case 13:
                        percent = 100;
                    }
                    cm->UpdateDownloadProgress(s2, kind, percent, requestId, true, true);
                }
            }
            else if (!same)
            {
                int percent = 0;
                switch (kind)
                {
                case 2:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 11:
                case 12:
                case 13:
                    percent = 100;
                }
                AttrDownloading *field = &cm->field_0xA4;
                ECBase::ECDynArray<PRCDownloadingContent *> *arr = field->GetValueAddress();
                (*arr)[downloadIndex]->a108.Set(kind);
                (*arr)[downloadIndex]->a118.Set(percent);
                field->NotifyObservers();
            }
            else
                dirty = false;
            if (kind == 5)
                cm->RemoveDownloadingContent(s2);
        }
    }
    if (cm && dirty)
        cm->MarkProgressDirty();
}

// From src/Online/0x004A8360_DADM_RequestFullStatus.cpp
// FUNCTION: 0x004A8360
bool DADM::RequestFullStatus()
{
    ClearMessageEntries();
    PacketBuffer *first;
    void *p = ::operator new(0x10);
    if (p != 0)
    {
        first = new (p) PacketBuffer();
    }
    else
    {
        first = 0;
    }
    first->Allocate(5);
    first->WriteByte(9);
    PacketBuffer *second;
    void *q = ::operator new(0x10);
    if (q != 0)
    {
        second = new (q) PacketBuffer();
    }
    else
    {
        second = 0;
    }
    unsigned int local = (unsigned int)second;
    second->Allocate(9);
    second->WriteDword(first->size);
    second->WriteBytes(first->data, first->size);
    queue.push_back(local);
    return true;
}

// From src/Online/0x004A83F0_DADM_AddOfferRequest.cpp
// FUNCTION: 0x004A83F0
bool DADM::AddOfferRequest(void *s1, void *s2, void *s3, void *s4, bool flag)
{
    AddMessageEntry(-1, s1, s2, s3, flag ? 3 : 1);
    return QueueDownloadRequest(s1, s2, s3, s4, flag);
}

// From src/Online/0x004A8440_DADM_StartQueuedDownloads.cpp
// FUNCTION: 0x004A8440
void DADM::StartQueuedDownloads()
{
    for (unsigned int i = 0; i < messages.size(); ++i)
    {
        if (!IsIdle())
            return;
        if (messages[i]->state == 4)
            RequestDownloadOf(messages[i]);
    }
}

// From src/Online/0x004A84F0_DADM_StartQueuedInstalls.cpp
// FUNCTION: 0x004A84F0
void DADM::StartQueuedInstalls()
{
    if (autoInstall == 0)
        return;
    if (ECResMan::Manager() == 0)
        return;
    if (ECResMan::Manager()->sweepSuspendCount > 0)
        return;
    for (unsigned int index = 0; index < messages.size(); ++index)
    {
        if (messages[index]->state == 0xc)
        {
            if (ECResMan::Manager() == 0)
                return;
            if (ECResMan::Manager()->sweepSuspendCount > 0)
                return;
            RequestInstall(*(void **)messages.At(index));
        }
    }
}

// From src/Online/0x004A8590_DADM_RetryInstall.cpp
// FUNCTION: 0x004A8590
void DADM::RetryInstall(int contentId)
{
    if (state == 4)
    {
        MessageEntry *entry = FindMessageByRequestId(contentId);
        if (entry && (entry->state == 6 || entry->state == 13))
        {
            ProcessStatusMessage(contentId, &entry->name4, &entry->name20, &entry->name3c, 3);
            QueueCommand5(contentId);
        }
    }
    else if (EclipseGame::Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        PRCGUIShared *context = features->contentManager2;
        if (context)
        {
            context->ShowDialogBoxOk(0x61daf);
        }
    }
}

// From src/Online/0x004A8610_DADM_RetryDownload.cpp
// FUNCTION: 0x004A8610
void DADM::RetryDownload(int contentId)
{
    if (state == 4)
    {
        MessageEntry *msg = FindMessageByRequestId(contentId);
        if (msg && (msg->state == 1 || msg->state == 10))
        {
            ProcessStatusMessage(contentId, &msg->name4, &msg->name20, &msg->name3c, 3);
            QueueCommand5(contentId);
        }
    }
    else if (EclipseGame::Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->contentManager2)
        {
            features->contentManager2->ShowDialogBoxOk(0x61daf);
        }
    }
}

// FUNCTION: 0x004A8690
bool DADM::ProcessPacket()
{
    bool result = false;
    if (packet)
    {
        switch (static_cast<signed char>(packet->ReadByte()))
        {
        case 11:
            isConfigured = 1;
            RequestFullStatus();
            result = true;
            break;
        case 2: {
            int requestId = packet->ReadDword();
            unsigned int index = ~0u;
            unsigned int i = 0;
            while (i < contentEntries.InlineSize())
            {
                if (contentEntries[i] && (*static_cast<ContentEntry **>(contentEntries.At(i)))->requestId == requestId)
                {
                    index = i;
                    break;
                }
                ++i;
            }
            bool isNew = false;
            if (index == ~0u)
            {
                ContentEntry *entry = new ContentEntry;
                entry->requestId = requestId;
                entry->name08 = packet->ReadWString();
                entry->name24 = packet->ReadWString();
                entry->name40 = packet->ReadWString();
                entry->isKnownOffer = IsOfferKnown(entry->name08, entry->name24, entry->name40);
                contentEntries.push_back(entry);
                index = contentEntries.InlineSize() - 1;
                isNew = true;
            }
            else
            {
                {
                    unsigned int bytes = packet->ReadDword();
                    PacketBuffer *buffer = packet;
                    buffer->cursor += bytes;
                    buffer->consumed += bytes;
                }
                {
                    unsigned int bytes = packet->ReadDword();
                    PacketBuffer *buffer = packet;
                    buffer->cursor += bytes;
                    buffer->consumed += bytes;
                }
                {
                    unsigned int bytes = packet->ReadDword();
                    PacketBuffer *buffer = packet;
                    buffer->cursor += bytes;
                    buffer->consumed += bytes;
                }
            }
            contentEntries[index]->downloadStatus = packet->ReadDword();
            contentEntries[index]->transferState = packet->ReadDword();
            contentEntries[index]->progress = packet->ReadDword();
            contentEntries[index]->progressTotal = packet->ReadDword();
            UpdateContentProgress(isNew, index);
            result = true;
            break;
        }
        case 6: {
            int id = packet->ReadDword();
            int kind = static_cast<signed char>(packet->ReadByte());
            RemoveContentEntry(id, kind);
            result = true;
            break;
        }
        case 7: {
            int id = packet->ReadDword();
            ECBase::ECString first = packet->ReadWString();
            ECBase::ECString second = packet->ReadWString();
            ECBase::ECString third = packet->ReadWString();
            int kind = static_cast<signed char>(packet->ReadByte());
            ProcessStatusMessage(id, &first, &second, &third, kind);
            result = true;
            break;
        }
        }
    }
    return result;
}

// From src/Online/0x004A8B10_DADM_RequestOfferXml.cpp
// FUNCTION: 0x004A8B10
void DADM::RequestOfferXml()
{
    ClearOfferEntries();
    EclipseGame *game = EclipseGame::Get();
    OnlineFeatures *features = game->GetOnlineFeatures();
    HttpManager *mgr = features->httpManager;
    Online::HttpRequest req(0xb, true);
    if (mgr != 0)
    {
        mgr->QueueRequest(&req);
    }
}

// From src/Online/0x004A8BC0_DADM_AddRequestsForOfferEntries.cpp
// FUNCTION: 0x004A8BC0
void DADM::AddRequestsForOfferEntries()
{
    for (unsigned int i = 0; i < offers.size(); ++i)
    {
        OfferEntry *e = offers[i];
        if (e != 0)
            AddOfferRequest(&e->first, &e->second, &e->third, &e->fourth, true);
    }
}

// A by-value inline parameter gives the region string its own temporary
// lifetime.
static __forceinline void QueueStoreOffer(DADM *manager, ECBase::ECString region,
                                          const ECBase::ECDynArray<Offer> *offers, unsigned index,
                                          ECBase::ECString &name, bool flag)
{
    manager->AddOfferRequest(
        &region, const_cast<ECBase::ECString *>(&static_cast<const Offer *>(offers->At(index))->contentId),
        const_cast<ECBase::ECString *>(&static_cast<const Offer *>(offers->At(index))->version), &name, flag);
}

// From src/Online/0x004A8C30_DADM_AddRequestsForStoreOffers.cpp
// FUNCTION: 0x004A8C30
void DADM::AddRequestsForStoreOffers()
{
    if (!EclipseGame::Get() || !EclipseGame::Get())
        return;
    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
    if (!features->offerMgr)
        return;
    const ECBase::ECDynArray<Offer> *offersList = (const ECBase::ECDynArray<Offer> *)features->offerMgr->GetOfferList();
    if (!offersList)
        return;

    for (unsigned int index = 0; index < offersList->size(); ++index)
    {
        bool flag = true;
        unsigned char available = static_cast<const Offer *>(offersList->At(index))->isOlderThanADay;
        bool notAvailable = available == 0;
        if ((available && !autoDownloadOldEntitlements) || (notAvailable && !autoDownloadNewEntitlements))
            flag = false;

        if (IsOfferAvailable(const_cast<Offer *>(static_cast<const Offer *>(offersList->At(index)))))
        {
            ECBase::ECDynArray<ECBase::ECString> parts(0);
            const_cast<Offer *>(static_cast<const Offer *>(offersList->At(index)))
                ->downloadUrl.Split((void *)L"##", &parts);
            if (parts.RawFirst())
            {
                int count = parts.RawLast() - parts.RawFirst();
                if ((unsigned int)count >= 1)
                {
                    ECBase::ECString name(*static_cast<ECBase::ECString *>(parts.At(count - 1)));
                    parts.Clear(false);
                    name.Split((void *)L"?", &parts);
                    name = *static_cast<ECBase::ECString *>(parts.At(0));
                    QueueStoreOffer(this, L"dragonage_na", offersList, index, name, flag);
                }
            }
        }
    }
}

// From src/Online/0x004A8E60_DADM_ProcessReceivedData.cpp
// FUNCTION: 0x004A8E60
void DADM::ProcessReceivedData()
{
    while (packet != 0)
    {
        if (pendingPacketSize == 0 && packet->Size() >= 4)
        {
            pendingPacketSize = packet->ReadDword();
            hasPendingPacketSize = true;
        }
        else if (!hasPendingPacketSize)
        {
            return;
        }
        if (packet->Size() < pendingPacketSize)
            return;
        if (pendingPacketSize == packet->Size())
        {
            ProcessPacket();
            packet->Free();
            PacketBuffer *q = packet;
            if (q != 0)
            {
                q->~PacketBuffer();
                ::operator delete(q);
            }
            packet = 0;
        }
        else
        {
            if (pendingPacketSize >= packet->Size())
                return;
            if (!ProcessPacket())
            {
                unsigned int n = pendingPacketSize;
                PacketBuffer *b = packet;
                b->cursor += n;
                b->consumed += n;
            }
        }
        hasPendingPacketSize = false;
        pendingPacketSize = 0;
    }
}

// From src/Online/0x004A8F50_DADM_RequestStoreOffersIfEnabled.cpp
// FUNCTION: 0x004A8F50
void DADM::RequestStoreOffersIfEnabled()
{
    if (autoDownloadNewEntitlements || autoDownloadOldEntitlements)
    {
        AddRequestsForStoreOffers();
    }
}

// From src/Online/0x004A8F70_DADM_HandleOfferResponses.cpp
// FUNCTION: 0x004A8F70
void DADM::HandleOfferResponses(ECBase::ECDynArray<OnlineRec24> *responses)
{
    if (responses != 0)
    {
        int count;
        if (VC8VectorFirst(*(responses)) == 0)
        {
            count = 0;
        }
        else
        {
            count = VC8VectorLast(*(responses)) - VC8VectorFirst(*(responses));
        }
        for (int i = count - 1; i >= 0; i--)
        {
            if (responses->GetOrDefault(i)->id == 0xb)
            {
                if (ParseOfferXmlQueryResponse(&responses->GetOrDefault(i)->payload) && autoDownloadOffers != 0)
                {
                    AddRequestsForOfferEntries();
                }
                responses->RemoveAt(i);
            }
        }
    }
}

bool __fastcall IsDadmReady(void *)
{
    return true;
}

// From src/Online/0x004A9060_DADM_Update.cpp
// FUNCTION: 0x004A9060
void DADM::Update()
{
    if (state != 4 && (disconnectCount > 20 || connectFailureCount > 20))
    {
        if (!failureLimitReached)
        {
            HandleDisconnect();
            failureLimitReached = 1;
        }
        return;
    }
    if (state == 1)
        return;
    if (state == 0)
        return;

    if (state == 3)
    {
        LOG(0x285, L"Attempting to connect to DADM Control Server!");
        if (ConnectControlSocket())
        {
            LOG(0x288, L"Connected to DADM Control Server!");
            state = 4;
            isConfigured = 0;
            if (SendConfiguration(documentsPath))
            {
                LOG(0x28f, L"Successfully configured DADM!");
            }
            else
            {
                LOG(0x293, L"Failed to configure DADM!");
            }
        }
        else
        {
            if (OpenHeartBeatSocket())
            {
                LOG(0x298, L"Could not connect to DADM Control Server!");
                LOG(0x299, L"Restarting DADM HeartBeat!");
                state = 2;
                ++connectFailureCount;
            }
            else
            {
                LOG(0x2a0, L"Could not connect to DADM Control Server or HeartBeat!");
                LOG(0x2a1, L"Going into offline mode!");
                state = 0;
                ++connectFailureCount;
            }
        }
    }

    if (state == 2)
    {
        int n = recvfrom(heartBeatSocket, heartbeat, 10, 0, (sockaddr *)(&address), &addressLen);
        if (n < 0)
        {
            if (WSAGetLastError() != 0x2733)
            {
                CloseHeartBeatSocket();
                state = 0;
            }
        }
        else if (n > 0)
        {
            if (n != 10)
            {
                LOG(0x2b8, L"bytesReceived is not 10! This should not happen!");
            }
            heartbeat[9] = 0;
            if (strcmp(heartbeat, "DADMALIVE") == 0)
                ShutdownHeartBeat();
        }
    }
    else if (state == 4)
    {
        int n = recv(controlSocket, recvBuffer, 256, 0);
        if (n < 0)
        {
            if (WSAGetLastError() != 0x2733)
                HandleDisconnect();
        }
        else if (!n)
        {
            HandleDisconnect();
        }
        else
        {
            PacketBuffer *old = packet;
            if (!old)
            {
                packet = new PacketBuffer();
                packet->Allocate(n);
                memcpy(packet->data, recvBuffer, n);
            }
            else
            {
                PacketBuffer *next = old->Append(recvBuffer, n);
                packet = next;
                int consumed = old->consumed;
                next->cursor += consumed;
                next->consumed += consumed;
                old->Free();
                delete old;
            }
            ProcessReceivedData();
        }
    }

    if (state == 4)
    {
        if (IsDadmReady(this))
        {
            if (offerXmlRequestPending)
            {
                offerXmlRequestPending = 0;
                RequestOfferXml();
            }
            if (entitlementRefreshPending && EclipseGame::Get())
            {
                OnlineFeatures *__restrict online = EclipseGame::Get()->GetOnlineFeatures();
                OfferManager *mgr = online->offerMgr;
                if (mgr)
                {
                    entitlementRefreshPending = 0;
                    mgr->RequestEntitlements();
                }
            }
            if (optionsChanged)
            {
                RequestStoreOffersIfEnabled();
                optionsChanged = 0;
            }
        }
        if (state == 4)
        {
            if (IsIdle())
                StartQueuedDownloads();
            if (state == 4)
            {
                if (IsGameModePregame())
                    StartQueuedInstalls();
                if (state == 4 && isConfigured && queue.size() > 0 && offersXmlLoaded)
                {
                    PacketBuffer *p = (PacketBuffer *)queue.PopFront();
                    SendToControlSocket(p->data, p->size);
                    delete p;
                }
            }
        }
    }
}

// FUNCTION: 0x004A9510
void __fastcall OnlineFeatures::RequestWalletBalance(ContentManager *)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerMgr != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->RequestWalletBalance();
            return;
        }
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// Kept in DADM.cpp until DAOAddressLibrary renames 0x004B2DF0 from DADM::ShowDownloadFailedPopup
// to PRCGUIShared::ShowDownloadFailedPopup (DADM::ProcessStatusMessage calls it on PRCGUIShared *).
// FUNCTION: 0x004B2DF0
void PRCGUIShared::ShowDownloadFailedPopup()
{
    PopupData popup;

    popup.first.SetStringId(0x61484);
    *(volatile char *)&popup.showInputBox = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString &)popup.slots[0]).Assign(L"PRCGUIShared.OpenTechnicalHelp");
    popup.locs28[1].SetStringId(0x4f76c);
    ((ECBase::ECString &)popup.slots[1]).Assign(L"GUI.DialogBoxClosed");
    if (g_clientExoApp != 0)
    {
        GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
        if (gui != 0)
        {
            gui->ShowPopup(&popup);
        }
    }
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c2b2d8 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c2b2d0 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACEAF0 `dynamic initializer for 'DAT_00c2b2d8''
// FUNCTION: 0x00ACEB00 `dynamic initializer for 'DAT_00c2b2d0''
