#include "DADM/PacketBuffer.h"  // verified class header (tools/adopt.py)
extern "C" int __stdcall recvfrom(SOCKET,char*,int,int,sockaddr*,int*);
extern "C" int __stdcall recv(SOCKET,char*,int,int);
extern "C" int __stdcall WSAGetLastError();
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class ECLog { public: static void Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...); };
class EngineServices { public: static int Get(); static void* GetLog(); };
class Stub { public: static bool ReturnFalse(); __declspec(noinline) bool ReturnTrue(); };
class OfferManager { public: bool RequestEntitlements(); };
class OnlineFeatures { public: char pad[0x6d1c]; OfferManager* offerMgr; };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };

#define LOG(line, message) do { if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", line, 14, L##message); } while (0)
bool Stub::ReturnTrue() { return true; }
bool DADM::IsIdle() { return unk21 == 0; }
// FUNCTION: 0x004A9060
void DADM::Update()
{
    if (state != 4 && (unk184 > 20 || unk188 > 20)) {
        if (!unk164) {
            HandleDisconnect();
            unk164 = 1;
        }
        return;
    }
    if (state == 1) return;
    if (state == 0) return;

    if (state == 3) {
        LOG(0x285,"Attempting to connect to DADM Control Server!");
        if (ConnectControlSocket()) {
            LOG(0x288,"Connected to DADM Control Server!");
            state = 4;
            unk161 = 0;
            if (SendConfiguration(*reinterpret_cast<const ECBase::PoolString*>(this))) {
                LOG(0x28f,"Successfully configured DADM!");
            } else {
                LOG(0x293,"Failed to configure DADM!");
            }
        } else {
            if (OpenHeartBeatSocket()) {
                LOG(0x298,"Could not connect to DADM Control Server!");
                LOG(0x299,"Restarting DADM HeartBeat!");
                state = 2;
                ++unk188;
            } else {
                LOG(0x2a0,"Could not connect to DADM Control Server or HeartBeat!");
                LOG(0x2a1,"Going into offline mode!");
                state = 0;
                ++unk188;
            }
        }
    }

    if (state == 2) {
        int n = recvfrom(heartBeatSocket, heartbeat, 10, 0, &address, &addressLen);
        if (n < 0) {
            if (WSAGetLastError() != 0x2733) {
                CloseHeartBeatSocket();
                state = 0;
            }
        } else if (n > 0) {
            if (n != 10) {
                LOG(0x2b8,"bytesReceived is not 10! This should not happen!");
            }
            heartbeat[9] = 0;
            if (strcmp(heartbeat,"DADMALIVE") == 0) ShutdownHeartBeat();
        }
    } else if (state == 4) {
        int n = recv(controlSocket, recvBuffer, 256, 0);
        if (n < 0) {
            if (WSAGetLastError() != 0x2733) HandleDisconnect();
        } else if (!n) {
            HandleDisconnect();
        } else {
            PacketBuffer* old = packet;
            if (!old) {
                packet = new PacketBuffer();
                packet->Allocate(n);
                memcpy(packet->data,recvBuffer,n);
            } else {
                PacketBuffer* next = old->Append(recvBuffer,n);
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

    if (state == 4) {
        if (((Stub*)this)->ReturnTrue()) {
            if (unk158) {
                unk158 = 0;
                RequestOfferXml();
            }
            if (unk159 && EclipseGame::Get()) {
                OnlineFeatures* __restrict online = EclipseGame::Get()->GetOnlineFeatures();
                OfferManager* mgr = online->offerMgr;
                if (mgr) {
                    unk159 = 0;
                    mgr->RequestEntitlements();
                    
                }
            }
            if (unk160) {
                RequestStoreOffersIfEnabled();
                unk160 = 0;
            }
        }
        if (state == 4) {
            if (IsIdle()) StartQueuedDownloads();
            if (state == 4) {
                if (IsGameModePregame()) StartQueuedInstalls();
                if (state == 4 && unk161 && queue.size > 0 && unk15f) {
                    PacketBuffer* p = (PacketBuffer*)queue.pop_front_value();
                    SendToControlSocket(p->data,p->size);
                    delete p;
                }
            }
        }
    }
}
