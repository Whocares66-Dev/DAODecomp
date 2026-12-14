#pragma once
#include <stddef.h>
// DADM, the downloadable-content service client (the BioWare DAU service): a
// member of OnlineFeatures at +0x6D2C. No RTTI and no virtual function (the
// constructor stores no vftable).
//
// Size 0x1BC: the OnlineFeatures constructor builds it in place (call
// 0x004A69B0 on [esi+0x6D2C], 0x0048F499) and the next member starts at +0x6EE8
// (0x0048F4AA mov [esi+0x6EE8],ebx); the last member, the ECDynArray at +0x1AC
// (0x10 bytes), ends at 0x1BC. Layout and widths come from the copy constructor
// 0x0048E840, which copies every member in order (the string through the pool
// string's copy constructor 0x004C2510, +0x4C..+0x14C as one `rep movsd` of
// 0x40 dwords, +0x168 through the packet deque copy constructor
// 0x0048E6D0, +0x18C/+0x19C/+0x1AC through ECDynArray<unsigned int>'s copy
// constructor 0x0048DE30), and from the constructor 0x004A69B0 and destructor
// 0x00481CF0.
#include <string.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDeque.h"
#include <windows.h> // SOCKET, sockaddr and the socket calls (winsock.h)
#ifndef _WINSOCKAPI_
#include <winsock.h>
#endif
#undef StartService // winsvc.h renames the member StartService to StartServiceA
#include "ECBase/ECDynArray.h"

struct OnlineRec24; // HttpManager.h
class Offer;        // Offer.h
class PRCGUIShared; // PRCGUIShared.h

class DADM
{
  public:
    class PacketBuffer
    {
      public:
        PacketBuffer() throw();
        ~PacketBuffer() throw();
        unsigned int Size() const
        {
            return size - static_cast<unsigned int>(cursor - data);
        }
        void Free();
        unsigned int ReadDword();
        char ReadByte();
        void ReadWChars(wchar_t *dest, unsigned int count);
        void WriteDword(unsigned int value);
        void WriteByte(unsigned char value);
        void WriteBytes(const char *src, unsigned int length);
        void WriteWChars(const wchar_t *src, unsigned int count);
        bool Allocate(unsigned int size);
        PacketBuffer *Append(const char *data, unsigned int length);
        ECBase::ECString ReadWString();
        void WriteWString(const ECBase::PoolString &str);
        char *data;        // +0x00
        char *cursor;      // +0x04
        unsigned int size; // +0x08
        int consumed;      // +0x0C
    };
    // 0x6C bytes: operator new(0x6C) at 0x004A878A before the constructor
    // 0x004A4C70 (its one allocation site), which builds the strings at
    // +8/+0x24/+0x40 (ECString() 0x004C0D90) and writes nothing else; destructor
    // 0x004A5310. RemoveContentEntry 0x004A63D0 matches requestId at +4.
    class ContentEntry
    {
      public:
        ContentEntry();
        ~ContentEntry();
        unsigned char isKnownOffer;
        char pad_0001[3];
        int requestId;
        ECBase::ECString parentContentId;
        ECBase::ECString contentId;
        ECBase::ECString version;
        int downloadStatus; // +0x5C: ProcessPacket 0x004A8690 (0x004A8924)
        int progress;       // +0x60: UpdateContentProgress 0x004A5980
        int transferState;  // +0x64: ProcessPacket 0x004A8690 (0x004A8954)
        int progressTotal;  // +0x68: UpdateContentProgress 0x004A5980
    };
    // 0x5C bytes: ctor 0x004A5530, dtor 0x004A5380; FindMessageByRequestId
    // 0x004A5BA0 reads requestId at +0, StartQueuedDownloads 0x004A8440 the state
    // at +0x58.
    class MessageEntry
    {
      public:
        MessageEntry();
        ~MessageEntry();
        int requestId;
        ECBase::ECString region;
        ECBase::ECString contentId;
        ECBase::ECString version;
        int state;
    };
    // 0x70 bytes: four strings (ctor 0x004A5470, dtor 0x004A53F0);
    // AddRequestsForOfferEntries 0x004A8BC0 passes all four.
    class OfferEntry
    {
      public:
        OfferEntry();
        ~OfferEntry();
        ECBase::ECString parentContentId;
        ECBase::ECString contentId;
        ECBase::ECString version;
        ECBase::ECString dadmp;
    };

    DADM();                  // 0x004A69B0
    DADM(const DADM &other); // 0x0048E840
    // Inline, defined in OnlineFeatures' file after its out-of-line container members:
    // ~OnlineFeatures 0x0048CE60 destroys the members itself; the out-of-line copy
    // 0x00481CF0 is for OnlineFeatures' constructor unwinding.
    ~DADM() throw();

    // Only methods whose signatures the exe settles with plain types are declared
    // (ret N and the argument reads, see the address library's signature rows);
    // the others take types the exe does not show and stay out.
    bool StartService();                  // 0x004A4DC0 (returns in al: xor al,al at 0x004A4E15,
                                          // plain ret)
    void CloseHeartBeatSocket();          // 0x004A4AD0
    void CloseControlSocket();            // 0x004A4BD0
    void ShutdownHeartBeat();             // 0x004A4BF0
    void RequestOfferReset();             // 0x004A52B0
    void RequestEntitlementRefresh();     // 0x004A52C0
    bool LastContentOperationSucceeded(); // 0x004A52D0
    bool IsGameModePregame();             // 0x004A52F0
    bool IsReady();                       // Inferred name. Update calls the folded return-true member at 0x004A941C.
    void SetBusy();                       // 0x004A54E0
    void ClearBusy(int a0);               // 0x004A54F0
    bool Initialize(bool a, bool b, bool c, bool d, bool e);                     // 0x004A5790
    void UpdateContentProgress(bool isNew, int index);                           // 0x004A5980, ret 8
    void RestartToInstall();                                                     // 0x004A5C50
    bool HasOffer(const ECBase::ECString &region, const ECBase::ECString &name); // 0x004A5F10
    void ApplyPendingInstall();                                                  // 0x004A5FE0
    int CountMessagesOfKind(int kind, bool onlyUnknown);                         // 0x004A61A0, ret 8
    void RemoveContentEntry(int requestId, int kind);                            // 0x004A63D0, ret 8
    void HandleDisconnect();                                                     // 0x004A6BA0
    bool QueueCommand5(int value);                                               // 0x004A6D60, ret 4
    bool QueueCommand8(int value, DADM *, bool flag);                            // 0x004A6E00, ret 0xC
    bool QueueCommand10(int value, DADM *);                                      // 0x004A6EB0, ret 8
    void ClearContentEntries();                                                  // 0x004A6F50
    void ClearMessageEntries();                                                  // 0x004A7020
    void ClearOfferEntries();                                                    // 0x004A7110
    void ApplyInstalledContent(bool apply, bool success);                        // 0x004A7620, ret 8
    bool OpenHeartBeatSocket();                                                  // 0x004A79F0
    bool RequestFullStatus();                                                    // 0x004A8360
    void StartQueuedDownloads();                                                 // 0x004A8440
    void StartQueuedInstalls();                                                  // 0x004A84F0
    bool ProcessPacket();                                                        // 0x004A8690
    void RequestOfferXml();                                                      // 0x004A8B10
    void AddRequestsForOfferEntries();                                           // 0x004A8BC0
    void ProcessReceivedData();                                                  // 0x004A8E60
    void RequestStoreOffersIfEnabled();                                          // 0x004A8F50

    bool SendToControlSocket(const char *data,
                             unsigned int length);              // 0x004A4CD0, ret 8
    bool QueueStartServiceTask();                               // 0x004A4D00
    void BeginContentEvent(bool installed);                     // 0x004A5500, ret 4
    bool SendConfiguration(const ECBase::PoolString &idString); // 0x004A5B00, ret 4
    MessageEntry *FindMessageByRequestId(int id); // 0x004A5BA0, ret 4: the entry whose requestId (+0) matches
    bool QueueDownloadRequest(const ECBase::ECString &region, const ECBase::ECString &contentId,
                              const ECBase::ECString &version, const ECBase::ECString &name,
                              bool flag); // 0x004A6C70, ret 0x14
    // ret 0x14: a new message entry for the request, returned in eax
    // (AddOfferRequest 0x004A8419)
    MessageEntry *AddMessageEntry(int requestId, const ECBase::ECString &region, const ECBase::ECString &contentId,
                                  const ECBase::ECString &version, int kind); // 0x004A78A0
    void ProcessStatusMessage(int requestId, ECBase::ECString *s1, ECBase::ECString *s2, ECBase::ECString *s3,
                              int kind);           // 0x004A7B80
    void Shutdown();                               // 0x004A7950
    void RequestDownloadOf(MessageEntry *message); // 0x004A7AF0, ret 4
    void RequestInstall(MessageEntry *message);    // 0x004A7B20, ret 4
    void RetryInstall(int contentId);              // 0x004A8590, ret 4
    void RetryDownload(int contentId);             // 0x004A8610, ret 4
    bool AddOfferRequest(const ECBase::ECString &region, const ECBase::ECString &contentId,
                         const ECBase::ECString &version, const ECBase::ECString &name,
                         bool flag); // 0x004A83F0, ret 0x14
    bool ConnectControlSocket();     // 0x004A4AF0
    bool IsIdle();                   // 0x004A52E0
    bool IsOfferKnown(const ECBase::ECString &parentContentId, const ECBase::ECString &contentId,
                      const ECBase::ECString &version);                    // 0x004A5DF0
    bool IsOfferAvailable(const Offer &offer);                             // 0x004A5FF0, ret 4
    void AddRequestsForStoreOffers();                                      // 0x004A8C30
    bool ParseOfferXmlQueryResponse(ECBase::ECString *xmlText);            // 0x004A71E0, ret 4
    void HandleOfferResponses(ECBase::ECDynArray<OnlineRec24> *responses); // 0x004A8F70, ret 4
    void Update();                                                         // 0x004A9060
    static void __fastcall ShowDownloadFailedPopup(PRCGUIShared *self);    // 0x004B2DF0

    ECBase::ECString documentsPath;    // +0x00: constructed by 0x004C0D90, copied by
                                       // 0x004C2510, destroyed by 0x004C0DB0 (tail jump)
    int state;                         // +0x1C: 1 in the constructor; OpenHeartBeatSocket 0x004A79F0
                                       // compares it with 2
    unsigned char offerResetRequested; // +0x20: copied as a byte (0x0048E87B)
    unsigned char isBusy;              // +0x21: 0 in the constructor
    char pad_0022[2];                  // +0x22: copied by nothing, written by nothing
    SOCKET
    heartBeatSocket;                    // +0x24: -1 (INVALID_SOCKET) in the constructor;
                                        // bind(heartBeatSocket, ..., 16) in OpenHeartBeatSocket
    sockaddr address;                   // +0x28: four dwords copied (0x0048E88F..0x0048E8A4); the
                                        // 16 bytes bind() takes
    int addressLen;                     // +0x38: 0x10 in the constructor (0x004A6ADA)
    char heartbeat[10];                 // +0x3C: the "DADMALIVE" datagram recvfrom reads (10 bytes); copied
                                        // as two dwords and a word (0x0048E8AD..0x0048E8BD)
    SOCKET controlSocket;               // +0x48: one dword copied
    char recvBuffer[256];               // +0x4C: `rep movsd` of 0x40 dwords (0x0048E8CD)
    unsigned int pendingPacketSize;     // +0x14C: 0 in the constructor; ProcessReceivedData
                                        // compares it with 0 (0x004A8E73)
    unsigned char hasPendingPacketSize; // +0x150: 0 in the constructor
    char pad_0151[3];                   // +0x151
    PacketBuffer *packet;               // +0x154: copied as a dword; ProcessReceivedData reads
                                        // it (0x004A8E7B), PacketBuffer members called on it
    // +0x158..+0x164: bytes (constructor 0x004A69FB..0x004A6A46, copied
    // 0x0048E8F9..0x0048E99C)
    unsigned char offerXmlRequestPending;      // +0x158
    unsigned char entitlementRefreshPending;   // +0x159
    unsigned char autoDownloadOffers;          // +0x15A
    unsigned char autoDownloadNewEntitlements; // +0x15B
    unsigned char autoDownloadOldEntitlements; // +0x15C
    unsigned char autoInstall;                 // +0x15D
    unsigned char installPromptInGame;         // +0x15E
    unsigned char offersXmlLoaded;             // +0x15F
    unsigned char optionsChanged;              // +0x160
    unsigned char isConfigured;                // +0x161
    unsigned char contentOperationFailed;      // +0x162
    unsigned char addInWarningShown;           // +0x163
    unsigned char failureLimitReached;         // +0x164
    char pad_0165[3];                          // +0x165
    ECBase::ECDeque<PacketBuffer *> queue;     // +0x168: pushed by QueueCommand5 and consumed by Update
    // The ports: the constructor reads DAUGameTCPPort / DAUGameUDPPort from
    // HKLM\SOFTWARE\BioWare\Dragon Age (0x004A6AE1 RegOpenKeyExA; 0x00AED194,
    // 0x00AED174), clamping them to at most 0xFFFF; the defaults are 0x1F40 and
    // 0x1F41.
    unsigned int tcpPort;                              // +0x17C
    unsigned int udpPort;                              // +0x180
    int disconnectCount;                               // +0x184: 0 in the constructor
    int connectFailureCount;                           // +0x188: 0 in the constructor
    ECBase::ECDynArray<ContentEntry *> contentEntries; // +0x18C: ECDynArray<unsigned int> copy constructor
                                                       // 0x0048DE30; RemoveContentEntry 0x004A63D0
    ECBase::ECDynArray<MessageEntry *> messages;       // +0x19C: same; FindMessageByRequestId 0x004A5BA0
    ECBase::ECDynArray<OfferEntry *> offers;           // +0x1AC: same; AddRequestsForOfferEntries 0x004A8BC0
};

namespace ECBase
{
template <> void ECDynArray<DADM::MessageEntry *>::Clear(bool release);
} // namespace ECBase
