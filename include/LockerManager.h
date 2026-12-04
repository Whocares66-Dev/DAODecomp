#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "LockerDownloadRequest.h"
#include "LockerUploadRequest.h"
#include "Multithreading/Mutex.h"
#include <stddef.h>
class DirectoryEntry;
namespace DirtySDK
{
struct LockerApiRef;
struct LockerFile;
} // namespace DirtySDK
namespace Fesl
{
class TxnPacket;
}
namespace ECFileAccess
{
class FileAccess;
}

class LockerManager
{
  public:
    bool AcquireLockerUrl();                                  // 0x004914C0
    void ClearQueues();                                       // 0x00494230
    bool Connect();                                           // 0x004970A0
    void DeleteFileById(int id);                              // 0x004916B0
    void Disconnect();                                        // 0x00495A50
    void FinishDownload(void *locker, int result);            // 0x00493850
    DirectoryEntry GetDirectoryEntry(ECBase::ECString *name); // 0x004923A0
    LockerManager();                                          // 0x004940A0
    int QueueCleanup(DirtySDK::LockerApiRef **locker);        // 0x004954D0
    bool QueueUpload(LockerUploadRequest req);                // 0x00494400
    int ReadChunk(void *transfer, int count);                 // 0x00491960
    void ShowTransferProgress(void *transfer, int unused,
                              unsigned char show); // 0x00491A40
    bool StartDownload();                          // 0x00493280
    bool StartNextDelete();                        // 0x00492700
    static void __cdecl StaticLockerCallback(DirtySDK::LockerApiRef *handle, int event, DirtySDK::LockerFile *fileName,
                                             void *locker); // 0x00496F90
    void Update();                                          // 0x00495AD0
    void UpdateDirectoryStats(void *event);                 // 0x004917A0
    bool WriteChunk(void *transfer, int count);             // 0x004919D0
    ~LockerManager();                                       // 0x00496FB0
    bool StartUpload();                                     // 0x004945C0
    void FinishUpload(void *locker, int result);            // 0x00495BD0
    void LockerCallback(DirtySDK::LockerApiRef *handle, int event, DirtySDK::LockerFile *fileName,
                        void *locker); // 0x00495F10

    int currentOperation;              // +0x0
    ECBase::ECString wname4;           // +0x4
    DirtySDK::LockerApiRef *lockerApi; // +0x20
    union {
        char pad_0024[0x8C0]; // +0x24 nothing else proves a field here
        struct
        {
            char name24[0x40]; // +0x24 (Connect 0x004970A0)
            char host64[0x80]; // +0x64
        };
    };
    int unk8e4;                    // +0x8E4
    char pad_08E8[0x28CC - 0x8E8]; // +0x8E8 nothing proves a field here
    int transferBytesReceived;     // +0x28CC
    int transferBytesTotal;        // +0x28D0
    int transferResult;            // +0x28D4
    char pad_28D8[0x28E8 - 0x28D8];
    int unk28e8;                                             // +0x28E8
    int bytesTransferred;                                    // +0x28EC
    int transferSize;                                        // +0x28F0
    int transferStartTime;                                   // +0x28F4
    ECFileAccess::FileAccess *transferFile;                  // +0x28F8
    int uploadBuffer;                                        // +0x28FC
    int maxBufferedUploads;                                  // +0x2900
    ECBase::ECDynArray<LockerUploadRequest> uploadQueue;     // +0x2904
    ECBase::ECDynArray<LockerDownloadRequest> downloadQueue; // +0x2914
    Fesl::TxnPacket *download2924;                           // +0x2924
    Fesl::TxnPacket *download2928;                           // +0x2928
    int transferDelay;                                       // +0x292C
    int transferDelayCounter;                                // +0x2930
    int unk2934;                                             // +0x2934
    int unk2938;                                             // +0x2938
    int maxLockerFiles;                                      // +0x293C
    int lockerFileCount;                                     // +0x2940
    int unk2944;                                             // +0x2944
    int unk2948;                                             // +0x2948
    int unk294c;                                             // +0x294C
    int unk2950;                                             // +0x2950
    int unk2954;                                             // +0x2954
    int unk2958;                                             // +0x2958
    int unk295c;                                             // +0x295C
    int unk2960;                                             // +0x2960
    Multithreading::Mutex uploadQueueMutex;                  // +0x2964
    Multithreading::Mutex deleteQueueMutex;                  // +0x2984
    ECBase::ECDynArray<unsigned int> deleteQueue;            // +0x29A4
    bool directoryReceived;                                  // +0x29B4
    bool cleanupQueued;                                      // +0x29B5
};
typedef char LockerManager_off_currentOperation[offsetof(LockerManager, currentOperation) == 0x0 ? 1 : -1];
typedef char LockerManager_off_wname4[offsetof(LockerManager, wname4) == 0x4 ? 1 : -1];
typedef char LockerManager_off_lockerApi[offsetof(LockerManager, lockerApi) == 0x20 ? 1 : -1];
typedef char LockerManager_off_unk8e4[offsetof(LockerManager, unk8e4) == 0x8E4 ? 1 : -1];
typedef char LockerManager_off_bytesTransferred[offsetof(LockerManager, bytesTransferred) == 0x28EC ? 1 : -1];
typedef char LockerManager_off_transferSize[offsetof(LockerManager, transferSize) == 0x28F0 ? 1 : -1];
typedef char LockerManager_off_transferStartTime[offsetof(LockerManager, transferStartTime) == 0x28F4 ? 1 : -1];
typedef char LockerManager_off_transferFile[offsetof(LockerManager, transferFile) == 0x28F8 ? 1 : -1];
typedef char LockerManager_off_uploadBuffer[offsetof(LockerManager, uploadBuffer) == 0x28FC ? 1 : -1];
typedef char LockerManager_off_maxBufferedUploads[offsetof(LockerManager, maxBufferedUploads) == 0x2900 ? 1 : -1];
typedef char LockerManager_off_uploadQueue[offsetof(LockerManager, uploadQueue) == 0x2904 ? 1 : -1];
typedef char LockerManager_off_downloadQueue[offsetof(LockerManager, downloadQueue) == 0x2914 ? 1 : -1];
typedef char LockerManager_off_download2924[offsetof(LockerManager, download2924) == 0x2924 ? 1 : -1];
typedef char LockerManager_off_download2928[offsetof(LockerManager, download2928) == 0x2928 ? 1 : -1];
typedef char LockerManager_off_transferDelay[offsetof(LockerManager, transferDelay) == 0x292C ? 1 : -1];
typedef char LockerManager_off_transferDelayCounter[offsetof(LockerManager, transferDelayCounter) == 0x2930 ? 1 : -1];
typedef char LockerManager_off_unk2934[offsetof(LockerManager, unk2934) == 0x2934 ? 1 : -1];
typedef char LockerManager_off_unk2938[offsetof(LockerManager, unk2938) == 0x2938 ? 1 : -1];
typedef char LockerManager_off_maxLockerFiles[offsetof(LockerManager, maxLockerFiles) == 0x293C ? 1 : -1];
typedef char LockerManager_off_lockerFileCount[offsetof(LockerManager, lockerFileCount) == 0x2940 ? 1 : -1];
typedef char LockerManager_off_unk2944[offsetof(LockerManager, unk2944) == 0x2944 ? 1 : -1];
typedef char LockerManager_off_unk2948[offsetof(LockerManager, unk2948) == 0x2948 ? 1 : -1];
typedef char LockerManager_off_unk294c[offsetof(LockerManager, unk294c) == 0x294C ? 1 : -1];
typedef char LockerManager_off_unk2950[offsetof(LockerManager, unk2950) == 0x2950 ? 1 : -1];
typedef char LockerManager_off_unk2954[offsetof(LockerManager, unk2954) == 0x2954 ? 1 : -1];
typedef char LockerManager_off_unk2958[offsetof(LockerManager, unk2958) == 0x2958 ? 1 : -1];
typedef char LockerManager_off_unk295c[offsetof(LockerManager, unk295c) == 0x295C ? 1 : -1];
typedef char LockerManager_off_unk2960[offsetof(LockerManager, unk2960) == 0x2960 ? 1 : -1];
typedef char LockerManager_off_uploadQueueMutex[offsetof(LockerManager, uploadQueueMutex) == 0x2964 ? 1 : -1];
typedef char LockerManager_off_deleteQueueMutex[offsetof(LockerManager, deleteQueueMutex) == 0x2984 ? 1 : -1];
typedef char LockerManager_off_deleteQueue[offsetof(LockerManager, deleteQueue) == 0x29A4 ? 1 : -1];
typedef char LockerManager_off_directoryReceived[offsetof(LockerManager, directoryReceived) == 0x29B4 ? 1 : -1];
typedef char LockerManager_off_cleanupQueued[offsetof(LockerManager, cleanupQueued) == 0x29B5 ? 1 : -1];
