#include "DADM.h"
#include "DADM/PacketBuffer.h"
#define StartService                                                                                                   \
    StartService();                                                                                                    \
    bool QueueStartServiceTask
#include "StartDADMServiceTask.h"
#undef StartService
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "DADM/PacketBuffer.h" // verified class header (tools/adopt.py)
#include "VC8VectorAccess.h"
#include "HttpManager.h"
#include "GameModeController.h"
#include <windows.h>
#include "Stub.h"
#define LOG(line, ...)                                                                                                 \
    if (!Stub::ReturnFalse() && EngineServices::Get())                                                                 \
    ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", line, 14, __VA_ARGS__)

inline StartDADMServiceTask::StartDADMServiceTask(DADM* service)
    : Multithreading::Task(4)
{
    dadm = service;
    started = 0;
}

class OnlineFeatures
{
public:
    char pad[0x6d2c];
};

__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

__declspec(noinline) void DADM::PacketBuffer::WriteDword(unsigned int value)
{
    *dwordCursor = value;
    dwordCursor += 1;
    consumed += 4;
}

namespace ECResMan
{
int* Manager();
}

namespace EngineServices
{
int Get();
}

namespace EngineServices
{
void* GetLog();
}

namespace ECLog
{
void Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...);
}

// From src/Online/DADM.cpp
// FUNCTION: 0x004A4AF0
bool DADM::ConnectControlSocket()
{
    if (state == 4) {
        return true;
    }
    controlSocket = socket(2, 1, 0);
    unsigned long ip = inet_addr("127.0.0.1");
    sockaddr sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_family = 2;
    unsigned short port = htons((unsigned short)tcpPort);
    *(unsigned short*)sa.sa_data = port;
    *(unsigned long*)&sa.sa_data[2] = ip;
    int r = connect(controlSocket, &sa, 16);
    if (r != 0) {
        if (controlSocket != INVALID_SOCKET) {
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
    if (state == 4 && controlSocket != 1) {
        closesocket(controlSocket);
    }
}

// From src/Online/0x004A4CD0_DADM_SendToControlSocket.cpp
// FUNCTION: 0x004A4CD0
bool DADM::SendToControlSocket(void* data, unsigned int length)
{
    bool result = false;
    if (state == 4 && controlSocket != INVALID_SOCKET) {
        int n = send(controlSocket, (const char*)data, (int)length, 0);
        if (n != -1) {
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
    Multithreading::Task* task = 0;
    if (EclipseGame::Get() != 0) {
        EclipseGame* g = EclipseGame::Get();
        OnlineFeatures* f = g->GetOnlineFeatures();
        DADM* edi = (DADM*)((char*)f + 0x6d2c);
        if (edi != 0) {
            StartDADMServiceTask* t = new StartDADMServiceTask(edi);
            reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(t, task);
            ok = true;
        }
    }
    return ok;
}

// From src/Online/0x004A52C0_DADM_RequestEntitlementRefresh.cpp
// FUNCTION: 0x004A52C0
void DADM::RequestEntitlementRefresh()
{
    unk159 = 1;
}

// From src/Online/0x004A52F0_DADM_IsGameModePregame.cpp
// FUNCTION: 0x004A52F0
bool DADM::IsGameModePregame()
{
    bool result = false;
    if (g_clientExoApp != 0) {
        GameModeController* gm = g_clientExoApp->gameModeController;
        if (gm != 0) {
            result = (gm->currentMode == 8);
        }
    }
    return result;
}

// From src/Online/0x004A54E0_DADM_SetBusy.cpp
// FUNCTION: 0x004A54E0
void DADM::SetBusy()
{
    unk21 = true;
}

// From src/Online/0x004A5B00_DADM_SendConfiguration.cpp
// FUNCTION: 0x004A5B00
bool DADM::SendConfiguration(const ECBase::PoolString& idString)
{
    PacketBuffer* a = new PacketBuffer();
    unsigned int len = idString.size() * 2 + 5;
    a->Allocate(len);
    a->WriteByte(0x0c);
    a->WriteWString(idString);
    PacketBuffer* b = new PacketBuffer();
    b->Allocate(len + 4);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    unsigned int n = b->unk8;
    void* data = (void*)b->unk0;
    return SendToControlSocket(data, n);
}

// From src/Online/0x004A5BA0_DADM_FindMessageByRequestId.cpp
// FUNCTION: 0x004A5BA0
DADM::MessageEntry* DADM::FindMessageByRequestId(int id)
{
    MessageEntry* result = 0;
    unsigned count = messages.size();
    for (unsigned i = 0; i < count; ++i) {
        if (messages[i]->requestId == id) {
            result = messages[i];
            break;
        }
    }
    return result;
}

// From src/Online/0x004A6C70_DADM_QueueDownloadRequest.cpp
// FUNCTION: 0x004A6C70
bool DADM::QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag)
{
    PacketBuffer* a = new PacketBuffer();
    unsigned int total = *(unsigned int*)((char*)s1 + 0x14) + *(unsigned int*)((char*)s2 + 0x14)
        + *(unsigned int*)((char*)s3 + 0x14) + *(unsigned int*)((char*)s4 + 0x14);
    unsigned int size = total * 2 + 0x12;
    a->Allocate(size);
    a->WriteByte(1);
    a->WriteWString(*(const ECBase::PoolString*)s1);
    a->WriteWString(*(const ECBase::PoolString*)s2);
    a->WriteWString(*(const ECBase::PoolString*)s3);
    a->WriteWString(*(const ECBase::PoolString*)s4);
    a->WriteByte(flag);
    PacketBuffer* b = new PacketBuffer();
    s3 = b;
    b->Allocate(size + 4);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    queue.push_back((unsigned int&)s3);
    return true;
}

// From src/Online/0x004A6D60_DADM_QueueCommand5.cpp
// FUNCTION: 0x004A6D60
bool DADM::QueueCommand5(int value)
{
    PacketBuffer* a = new PacketBuffer();
    a->Allocate(5);
    a->WriteByte(5);
    a->WriteDword(value);
    PacketBuffer* b = new PacketBuffer();
    value = (int)b;
    b->Allocate(9);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int*)&value);
    return true;
}

// From src/Online/0x004A6E00_DADM_QueueCommand8.cpp
// FUNCTION: 0x004A6E00
bool DADM::QueueCommand8(int value, int unused, bool flag)
{
    PacketBuffer* a = new PacketBuffer();
    a->Allocate(6);
    a->WriteByte(0x08);
    a->WriteDword(value);
    a->WriteByte(flag);
    PacketBuffer* b = new PacketBuffer();
    value = (int)b;
    b->Allocate(10);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int*)&value);
    return true;
}

// From src/Online/0x004A6EB0_DADM_QueueCommand10.cpp
// FUNCTION: 0x004A6EB0
bool DADM::QueueCommand10(int value, int unused)
{
    PacketBuffer* a = new PacketBuffer();
    a->Allocate(5);
    a->WriteByte(0x0a);
    a->WriteDword(value);
    PacketBuffer* b = new PacketBuffer();
    value = (int)b;
    b->Allocate(9);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int*)&value);
    return true;
}

// From src/Online/0x004A8360_DADM_RequestFullStatus.cpp
// FUNCTION: 0x004A8360
bool DADM::RequestFullStatus()
{
    ClearMessageEntries();
    PacketBuffer* first;
    void* p = ::operator new(0x10);
    if (p != 0) {
        first = new (p) PacketBuffer();
    } else {
        first = 0;
    }
    first->Allocate(5);
    first->WriteByte(9);
    PacketBuffer* second;
    void* q = ::operator new(0x10);
    if (q != 0) {
        second = new (q) PacketBuffer();
    } else {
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
bool DADM::AddOfferRequest(void* s1, void* s2, void* s3, void* s4, bool flag)
{
    AddMessageEntry(-1, s1, s2, s3, flag ? 3 : 1);
    return QueueDownloadRequest(s1, s2, s3, s4, flag);
}

// From src/Online/0x004A8440_DADM_StartQueuedDownloads.cpp
// FUNCTION: 0x004A8440
void DADM::StartQueuedDownloads()
{
    for (unsigned int i = 0; i < messages.size(); ++i) {
        if (!IsIdle())
            return;
        if (messages[i]->state == 4)
            RequestDownloadOf(messages[i]);
    }
}

// From src/Online/0x004A8BC0_DADM_AddRequestsForOfferEntries.cpp
// FUNCTION: 0x004A8BC0
void DADM::AddRequestsForOfferEntries()
{
    for (unsigned int i = 0; i < offers.size(); ++i) {
        OfferEntry* e = offers[i];
        if (e != 0)
            AddOfferRequest(&e->first, &e->second, &e->third, &e->fourth, true);
    }
}

// From src/Online/0x004A8E60_DADM_ProcessReceivedData.cpp
// FUNCTION: 0x004A8E60
void DADM::ProcessReceivedData()
{
    while (packet != 0) {
        if (unk14c == 0 && packet->Size() >= 4) {
            unk14c = packet->ReadDword();
            unk150 = true;
        } else if (!unk150) {
            return;
        }
        if (packet->Size() < unk14c)
            return;
        if (unk14c == packet->Size()) {
            ProcessPacket();
            packet->Free();
            PacketBuffer* q = packet;
            if (q != 0) {
                q->~PacketBuffer();
                ::operator delete(q);
            }
            packet = 0;
        } else {
            if (unk14c >= packet->Size())
                return;
            if (!ProcessPacket()) {
                unsigned int n = unk14c;
                PacketBuffer* b = packet;
                b->cursor += n;
                b->consumed += n;
            }
        }
        unk150 = false;
        unk14c = 0;
    }
}

// From src/Online/0x004A8F50_DADM_RequestStoreOffersIfEnabled.cpp
// FUNCTION: 0x004A8F50
void DADM::RequestStoreOffersIfEnabled()
{
    if (unk15b || unk15c) {
        AddRequestsForStoreOffers();
    }
}

// From src/Online/0x004A8F70_DADM_HandleOfferResponses.cpp
// FUNCTION: 0x004A8F70
void DADM::HandleOfferResponses(ECBase::ECDynArray<OnlineRec24>* responses)
{
    if (responses != 0) {
        int count;
        if (VC8VectorFirst(*(responses)) == 0) {
            count = 0;
        } else {
            count = VC8VectorLast(*(responses)) - VC8VectorFirst(*(responses));
        }
        for (int i = count - 1; i >= 0; i--) {
            if (responses->GetOrDefault(i)->id == 0xb) {
                if (ParseOfferXmlQueryResponse(&responses->GetOrDefault(i)->payload) && unk15a != 0) {
                    AddRequestsForOfferEntries();
                }
                responses->RemoveAt(i);
            }
        }
    }
}

// From src/Online/0x004A5500_DADM_BeginContentEvent.cpp
// FUNCTION: 0x004A5500
void DADM::BeginContentEvent(bool installed)
{
    if (ECResMan::Manager() != 0) {
        int* p = ECResMan::Manager();
        *p = *p + 1;
    }
    if (!installed) {
        unk162 = true;
    }
}

// From src/Online/0x004A4DC0_DADM_StartService.cpp
// FUNCTION: 0x004A4DC0
bool DADM::StartService()
{
    SC_HANDLE manager = OpenSCManagerW(0, 0, 0x20015);
    if (!manager) {
        LOG(0x6c4, L"OpenSCManager failed (%d)", GetLastError());
        return false;
    }
    SC_HANDLE service = OpenServiceW(manager, L"DAUpdaterSvc", 0x20015);
    if (!service) {
        LOG(0x6ce, L"OpenService failed (%d)", GetLastError());
        CloseServiceHandle(manager);
        return false;
    }
    SERVICE_STATUS_PROCESS status;
    DWORD needed;
    if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) {
        LOG(0x6dc, L"QueryServiceStatusEx failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    if (status.dwCurrentState != SERVICE_STOPPED) {
        if (status.dwCurrentState != SERVICE_STOP_PENDING) {
            LOG(0x6e5, L"Cannot start the service because it is already running");
            CloseServiceHandle(service);
            CloseServiceHandle(manager);
            return true;
        }
        do {
            DWORD start = GetTickCount();
            DWORD checkpoint = status.dwCheckPoint;
            DWORD wait = status.dwWaitHint / 10;
            if (wait < 1000)
                wait = 1000;
            else if (wait > 10000)
                wait = 10000;
            Sleep(wait);
            if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) {
                LOG(0x70d, L"QueryServiceStatusEx failed (%d)", GetLastError());
                CloseServiceHandle(service);
                CloseServiceHandle(manager);
                return false;
            }
            if (status.dwCheckPoint > checkpoint) {
                start = GetTickCount();
                checkpoint = status.dwCheckPoint;
            } else if (GetTickCount() - start > status.dwWaitHint) {
                LOG(0x71d, L"Timeout waiting for service to stop");
                CloseServiceHandle(service);
                CloseServiceHandle(manager);
                return false;
            }
        } while (status.dwCurrentState == SERVICE_STOP_PENDING);
    }
    if (!StartServiceW(service, 0, 0)) {
        LOG(0x72a, L"StartService failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    LOG(0x731, L"Service start pending...");
    if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) {
        LOG(0x73b, L"QueryServiceStatusEx failed (%d)", GetLastError());
        CloseServiceHandle(service);
        CloseServiceHandle(manager);
        return false;
    }
    DWORD start = GetTickCount();
    DWORD checkpoint = status.dwCheckPoint;
    while (status.dwCurrentState == SERVICE_START_PENDING) {
        DWORD wait = status.dwWaitHint / 10;
        if (wait < 1000)
            wait = 1000;
        else if (wait > 10000)
            wait = 10000;
        Sleep(wait);
        if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) {
            LOG(0x75e, L"QueryServiceStatusEx failed (%d)", GetLastError());
            break;
        }
        if (status.dwCheckPoint > checkpoint) {
            start = GetTickCount();
            checkpoint = status.dwCheckPoint;
        } else if (GetTickCount() - start > status.dwWaitHint)
            break;
    }
    bool result = false;
    if (status.dwCurrentState == SERVICE_RUNNING) {
        LOG(0x777, L"Service started successfully.");
        result = true;
    } else {
        LOG(0x780, L"Service not started. Current State: %d - Exit Code: %d - Check Point: %d - Wait Hint: %d",
            status.dwCurrentState, status.dwWin32ExitCode, status.dwCheckPoint, status.dwWaitHint);
    }
    CloseServiceHandle(service);
    CloseServiceHandle(manager);
    return result;
}

// From src/Online/0x004A52E0_DADM_IsIdle.cpp
// FUNCTION: 0x004A52E0
bool DADM::IsIdle()
{
    return unk21 == 0;
}
