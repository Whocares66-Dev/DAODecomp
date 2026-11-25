#pragma once
// Drafted by tools/gen_headers.py for DADM: verify and fix; every line is from what matched files prove.
#include "ECBase/ECDynArray.h"
#include <deque>
#include <string>
#include <vector>
#include <stddef.h>
class ContentEntry; class DADMBlock; class MessageEntry; class OfferEntry;
namespace ECBase { class ECString; class OnlineRec24; }

class DADM {
public:
    void* AddMessageEntry(int requestId, std::wstring* s1, std::wstring* s2, std::wstring* s3, int kind);  // 0x004A78A0
    bool AddOfferRequest(void*s1, void*s2, void*s3, void*s4, bool flag);  // 0x004A83F0
    void AddRequestsForOfferEntries();  // 0x004A8BC0
    void AddRequestsForStoreOffers();  // 0x004A8C30
    void ApplyInstalledContent(bool apply, bool success);  // 0x004A7620
    void BeginContentEvent(bool installed);  // 0x004A5500
    void ClearBusy(int a0);  // 0x004A54F0
    void ClearContentEntries();  // 0x004A6F50
    void ClearMessageEntries();  // 0x004A7020
    void ClearOfferEntries();  // 0x004A7110
    void CloseControlSocket();  // 0x004A4BD0
    void CloseHeartBeatSocket();  // 0x004A4AD0
    bool ConnectControlSocket();  // 0x004A4AF0
    int CountMessagesOfKind(int kind, bool onlyUnknown);  // 0x004A61A0
    DADM(const DADM& other);  // 0x0048E840
    DADM();  // 0x004A69B0
    DADM::MessageEntry* FindMessageByRequestId(int id);  // 0x004A5BA0
    void HandleDisconnect();  // 0x004A6BA0
    void HandleOfferResponses(ECBase::ECDynArray<ECBase::OnlineRec24>* responses);  // 0x004A8F70
    bool Initialize(bool a, bool b, bool c, bool d, bool e);  // 0x004A5790
    bool IsGameModePregame();  // 0x004A52F0
    bool IsIdle();  // 0x004A52E0
    bool IsOfferKnown(const ECBase::ECString& name, const ECBase::ECString& key, const ECBase::ECString&);  // 0x004A5DF0
    bool LastContentOperationSucceeded();  // 0x004A52D0
    bool OpenHeartBeatSocket();  // 0x004A79F0
    void ProcessReceivedData();  // 0x004A8E60
    bool QueueCommand10(int value, int unused);  // 0x004A6EB0
    bool QueueCommand5(int value);  // 0x004A6D60
    bool QueueCommand8(int value, void* unused, bool flag);  // 0x004A6E00
    bool QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag);  // 0x004A6C70
    bool QueueStartServiceTask();  // 0x004A4D00
    void RemoveContentEntry(int requestId, int kind);  // 0x004A63D0
    void RequestDownloadOf(void* message);  // 0x004A7AF0
    void RequestEntitlementRefresh();  // 0x004A52C0
    bool RequestFullStatus();  // 0x004A8360
    void RequestInstall(void* message);  // 0x004A7B20
    void RequestOfferReset();  // 0x004A52B0
    void RequestOfferXml();  // 0x004A8B10
    void RequestStoreOffersIfEnabled();  // 0x004A8F50
    void RestartToInstall();  // 0x004A5C50
    void RetryDownload(int contentId);  // 0x004A8610
    void RetryInstall(int contentId);  // 0x004A8590
    bool SendConfiguration(const std::wstring& idString);  // 0x004A5B00
    bool SendToControlSocket(void* data, unsigned int length);  // 0x004A4CD0
    void SetBusy();  // 0x004A54E0
    void ShowDownloadFailedPopup();  // 0x004B2DF0
    void Shutdown();  // 0x004A7950
    void ShutdownHeartBeat();  // 0x004A4BF0
    void StartQueuedDownloads();  // 0x004A8440
    void StartQueuedInstalls();  // 0x004A84F0
    bool StartService();  // 0x004A4DC0
    void Update();  // 0x004A9060
    void UpdateContentProgress(bool isNew, int index);  // 0x004A5980
    ~DADM();  // 0x00481CF0
    bool IsOfferAvailable(void*offer);  // 0x004A5FF0
    bool ParseOfferXmlQueryResponse(void*xmlText);  // 0x004A71E0
    void ProcessStatusMessage(int requestId, void*s1, void*s2, void*s3, int kind);  // 0x004A7B80
    bool ProcessPacket();  // 0x004A8690

    std::wstring unk0;  // +0x0
    int unk1C;  // +0x1C
    unsigned char unk20;  // +0x20
    unsigned char unk21;  // +0x21
    char pad_0022[0x2];  // +0x22 nothing proves a field here
    int unk24;  // +0x24
    int unk28;  // +0x28
    int unk2C;  // +0x2C
    int unk30;  // +0x30
    int unk34;  // +0x34
    int unk38;  // +0x38
    int unk3C;  // +0x3C
    int unk40;  // +0x40
    unsigned short unk44;  // +0x44
    char pad_0046[0x2];  // +0x46 nothing proves a field here
    unsigned int unk48;  // SOCKET  // +0x48
    char unk4C[256];  // +0x4C, type DADMBlock has no real header yet: bytes
    int unk14C;  // +0x14C
    unsigned char unk150;  // +0x150
    char pad_0151[0x3];  // +0x151 nothing proves a field here
    int unk154;  // +0x154
    unsigned char unk158;  // +0x158
    unsigned char unk159;  // +0x159
    unsigned char unk15A;  // +0x15A
    unsigned char unk15B;  // +0x15B
    unsigned char unk15C;  // +0x15C
    unsigned char unk15D;  // +0x15D
    unsigned char unk15E;  // +0x15E
    unsigned char unk15F;  // +0x15F
    unsigned char unk160;  // +0x160
    unsigned char unk161;  // +0x161
    unsigned char unk162;  // +0x162
    unsigned char unk163;  // +0x163
    unsigned char unk164;  // +0x164
    char pad_0165[0x3];  // +0x165 nothing proves a field here
    std::deque<unsigned int> queue;  // +0x168
    int unk17C;  // +0x17C
    int unk180;  // +0x180
    int unk184;  // +0x184
    int unk188;  // +0x188
    std::vector<void*> listA;  // +0x18C
    ECBase::ECDynArray<MessageEntry*> messages;  // +0x19C
    std::vector<void*> listC;  // +0x1AC
};
typedef char DADM_off_unk0[offsetof(DADM, unk0) == 0x0 ? 1 : -1];
typedef char DADM_off_unk1C[offsetof(DADM, unk1C) == 0x1C ? 1 : -1];
typedef char DADM_off_unk20[offsetof(DADM, unk20) == 0x20 ? 1 : -1];
typedef char DADM_off_unk21[offsetof(DADM, unk21) == 0x21 ? 1 : -1];
typedef char DADM_off_unk24[offsetof(DADM, unk24) == 0x24 ? 1 : -1];
typedef char DADM_off_unk28[offsetof(DADM, unk28) == 0x28 ? 1 : -1];
typedef char DADM_off_unk2C[offsetof(DADM, unk2C) == 0x2C ? 1 : -1];
typedef char DADM_off_unk30[offsetof(DADM, unk30) == 0x30 ? 1 : -1];
typedef char DADM_off_unk34[offsetof(DADM, unk34) == 0x34 ? 1 : -1];
typedef char DADM_off_unk38[offsetof(DADM, unk38) == 0x38 ? 1 : -1];
typedef char DADM_off_unk3C[offsetof(DADM, unk3C) == 0x3C ? 1 : -1];
typedef char DADM_off_unk40[offsetof(DADM, unk40) == 0x40 ? 1 : -1];
typedef char DADM_off_unk44[offsetof(DADM, unk44) == 0x44 ? 1 : -1];
typedef char DADM_off_unk48[offsetof(DADM, unk48) == 0x48 ? 1 : -1];
typedef char DADM_off_unk4C[offsetof(DADM, unk4C) == 0x4C ? 1 : -1];
typedef char DADM_off_unk14C[offsetof(DADM, unk14C) == 0x14C ? 1 : -1];
typedef char DADM_off_unk150[offsetof(DADM, unk150) == 0x150 ? 1 : -1];
typedef char DADM_off_unk154[offsetof(DADM, unk154) == 0x154 ? 1 : -1];
typedef char DADM_off_unk158[offsetof(DADM, unk158) == 0x158 ? 1 : -1];
typedef char DADM_off_unk159[offsetof(DADM, unk159) == 0x159 ? 1 : -1];
typedef char DADM_off_unk15A[offsetof(DADM, unk15A) == 0x15A ? 1 : -1];
typedef char DADM_off_unk15B[offsetof(DADM, unk15B) == 0x15B ? 1 : -1];
typedef char DADM_off_unk15C[offsetof(DADM, unk15C) == 0x15C ? 1 : -1];
typedef char DADM_off_unk15D[offsetof(DADM, unk15D) == 0x15D ? 1 : -1];
typedef char DADM_off_unk15E[offsetof(DADM, unk15E) == 0x15E ? 1 : -1];
typedef char DADM_off_unk15F[offsetof(DADM, unk15F) == 0x15F ? 1 : -1];
typedef char DADM_off_unk160[offsetof(DADM, unk160) == 0x160 ? 1 : -1];
typedef char DADM_off_unk161[offsetof(DADM, unk161) == 0x161 ? 1 : -1];
typedef char DADM_off_unk162[offsetof(DADM, unk162) == 0x162 ? 1 : -1];
typedef char DADM_off_unk163[offsetof(DADM, unk163) == 0x163 ? 1 : -1];
typedef char DADM_off_unk164[offsetof(DADM, unk164) == 0x164 ? 1 : -1];
typedef char DADM_off_queue[offsetof(DADM, queue) == 0x168 ? 1 : -1];
typedef char DADM_off_unk17C[offsetof(DADM, unk17C) == 0x17C ? 1 : -1];
typedef char DADM_off_unk180[offsetof(DADM, unk180) == 0x180 ? 1 : -1];
typedef char DADM_off_unk184[offsetof(DADM, unk184) == 0x184 ? 1 : -1];
typedef char DADM_off_unk188[offsetof(DADM, unk188) == 0x188 ? 1 : -1];
typedef char DADM_off_listA[offsetof(DADM, listA) == 0x18C ? 1 : -1];
typedef char DADM_off_messages[offsetof(DADM, messages) == 0x19C ? 1 : -1];
typedef char DADM_off_listC[offsetof(DADM, listC) == 0x1AC ? 1 : -1];
