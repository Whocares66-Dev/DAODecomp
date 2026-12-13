#pragma once
// CNetLayerWindow: one connection window of CNetLayer (windows[4] at CNetLayer
// +0x10, 0x950 bytes each: __ehvec_ctor 0x00A3556A pushes 0x950, the
// constructor 0x00A42060 and destructor 0x00A428F0). Two 960-byte frame buffers
// (+0x1A4, +0x564), four id queues (+0x164..+0x1A4), the compression streams at
// +0x948/+0x94C.
#include "CNetLayerIdQueue.h"
class CNetLayer;
struct z_stream_s;
class CNetLayerWindow
{
  public:
    CNetLayerWindow();                          // 0x00A42060
    int CanSendNow(unsigned int now);           // 0x00A41E60
    int DeliverNextMessage(int channel);        // 0x00A42570
    int FlushQueuedFrames();                    // 0x00A41C90
    void GrowWindow();                          // 0x00A41B70
    int HasQueuedOutgoing();                    // 0x00A41ED0
    int IsAckTimerExpired(unsigned int now);    // 0x00A419A0
    int IsBeforeIdleDeadline(unsigned int now); // 0x00A41950
    int IsInWrappedRange(unsigned int lo, unsigned int x,
                         unsigned int hi);                       // 0x00A418C0
    int IsSlotTimerExpired(unsigned int slot, unsigned int now); // 0x00A41A40
    int QueueFramePrimary(unsigned short frameBufferId);         // 0x00A42A50
    int QueueFrameSecondary(unsigned short frameBufferId);       // 0x00A42AB0
    int ReceiveFrame(void *frame, unsigned int size);            // 0x00A42B10
    void ReleaseAllFrames();                                     // 0x00A42110
    void Reset(CNetLayer *netLayer);                             // 0x00A41B90
    void ResetCompressionStreams();                              // 0x00A417C0
    // 0x00A41D00: the third argument is a 16-bit frame buffer id (SendQueuedFrame
    // pushes its 16-bit argument as it is at 0x00A41F46; SendFrame hands it on to
    // GetData the same way at 0x00A41D3C)
    void SendFrame(unsigned char type, unsigned short sequence, unsigned short frameBufferId);
    void SendPendingFrames();                           // 0x00A422B0
    void SendQueuedFrame(unsigned short frameBufferId); // 0x00A41F30
    int Service(unsigned int code);                     // 0x00A42380
    void ShrinkWindow();                                // 0x00A41A70
    void StartAckTimer();                               // 0x00A41970
    void StartIdleTimer();                              // 0x00A41900
    void StartSendTimer();                              // 0x00A419C0
    void StartSlotTimer(unsigned int slot);             // 0x00A419F0
    ~CNetLayerWindow();                                 // 0x00A428F0
    int unk0;                                           // +0x0
    CNetLayer *layer;                                   // +0x4
    int inUse;                                          // +0x8
    int connectionId;                                   // +0xC
    int endpointId;                                     // +0x10
    int endpointAddress;                                // +0x14
    int averagePingMs;                                  // +0x18
    unsigned int unk1C;                                 // +0x1C
    unsigned int unk20;                                 // +0x20
    int expectedRecvSeq;                                // +0x24
    int unk28;                                          // +0x28
    unsigned int unk2C;                                 // +0x2C
    int unk30;                                          // +0x30
    int resendTimeout;                                  // +0x34
    unsigned int ackInterval;                           // +0x38
    int idleTimeout;                                    // +0x3C
    unsigned int sendInterval;                          // +0x40
    unsigned int ackDeadline;                           // +0x44
    int ackTimerActive;                                 // +0x48
    unsigned int flushCount;                            // +0x4C
    unsigned int sendDeadline;                          // +0x50
    int sendTimerActive;                                // +0x54
    unsigned int idleTimerStart;                        // +0x58
    unsigned int idleDeadline;                          // +0x5C
    int idleTimerActive;                                // +0x60
    unsigned short slotFrameIds[16];                    // +0x64
    unsigned int slotTimerActive[16];                   // +0x84
    unsigned int slotDeadlines[16];                     // +0xC4
    unsigned short d104[16];                            // +0x104
    unsigned int e124[16];                              // +0x124
    CNetLayerIdQueue primaryQueue;                      // +0x164
    CNetLayerIdQueue secondaryQueue;                    // +0x174
    CNetLayerIdQueue unk184;                            // +0x184
    CNetLayerIdQueue unk194;                            // +0x194
    unsigned char frame0[960];                          // +0x1A4
    unsigned char frame1[960];                          // +0x564
    unsigned int frame0Length;                          // +0x924
    unsigned int frame1Length;                          // +0x928
    unsigned int windowSize;                            // +0x92C
    unsigned int recvWindowSize;                        // +0x930
    unsigned int unk934;                                // +0x934
    unsigned int resendCount;                           // +0x938
    unsigned int shrinkPending;                         // +0x93C
    unsigned int hasIncomingFrames;                     // +0x940
    unsigned int ackPending;                            // +0x944
    z_stream_s *deflStream;                             // +0x948
    z_stream_s *inflStream;                             // +0x94C

    struct FrameHeader
    {
        unsigned char marker;
        unsigned char checksum[2];
        unsigned char sequence[2];
        unsigned char acknowledgement[2];
        unsigned char messageFlags : 4;
        unsigned char type : 2;
        unsigned char moreQueued : 1;
        unsigned char extendedLength : 1;
        unsigned char fragmentCount[2]; // +0x8
        unsigned char payloadLength[2]; // +0xA, low word when extendedLength is set
    };

    static FrameHeader *GetFrameHeader(void *payload)
    {
        return static_cast<FrameHeader *>(payload);
    }

    static unsigned short ReadNetworkWord(const unsigned char (&bytes)[2])
    {
        return (bytes[0] << 8) + bytes[1];
    }
};
