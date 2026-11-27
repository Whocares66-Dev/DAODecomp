#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "LockerDownloadRequest.h"
#include "LockerUploadRequest.h"
#include "Multithreading/Mutex.h"
#include <stddef.h>
class DirectoryEntry;
class LockerRef;
class OnlineDownload;
namespace ECFileAccess {
class FileAccess;
}

class LockerManager {
public:
  bool AcquireLockerUrl();                                  // 0x004914C0
  void ClearQueues();                                       // 0x00494230
  bool Connect();                                           // 0x004970A0
  void DeleteFileById(int id);                              // 0x004916B0
  void Disconnect();                                        // 0x00495A50
  void FinishDownload(void *locker, int result);            // 0x00493850
  DirectoryEntry GetDirectoryEntry(ECBase::ECString *name); // 0x004923A0
  LockerManager();                                          // 0x004940A0
  int QueueCleanup(LockerRef *locker);                      // 0x004954D0
  bool QueueUpload(LockerUploadRequest req);                // 0x00494400
  int ReadChunk(void *transfer, int count);                 // 0x00491960
  void ShowTransferProgress(void *transfer, int unused,
                            unsigned char show); // 0x00491A40
  bool StartDownload();                          // 0x00493280
  bool StartNextDelete();                        // 0x00492700
  static void __cdecl StaticLockerCallback(void *handle, int event,
                                           void *fileName,
                                           void *locker); // 0x00496F90
  void Update();                                          // 0x00495AD0
  void UpdateDirectoryStats(void *event);                 // 0x004917A0
  bool WriteChunk(void *transfer, int count);             // 0x004919D0
  ~LockerManager();                                       // 0x00496FB0
  bool StartUpload();                                     // 0x004945C0
  void FinishUpload(void *locker, int result);            // 0x00495BD0
  void LockerCallback(void *handle, int event, void *fileName,
                      void *locker); // 0x00495F10

  int unk0;                      // +0x0
  ECBase::ECString wname4;       // +0x4
  int unk20;                     // +0x20
  char pad_0024[0x8C0];          // +0x24 nothing proves a field here
  int unk8e4;                    // +0x8E4
  char pad_08E8[0x28CC - 0x8E8]; // +0x8E8 nothing proves a field here
  int unk28cc;                   // +0x28CC
  int unk28d0;                   // +0x28D0
  int unk28d4;                   // +0x28D4
  char pad_28D8[0x28E8 - 0x28D8];
  int unk28e8;                                        // +0x28E8
  int unk28ec;                                        // +0x28EC
  int unk28f0;                                        // +0x28F0
  int unk28f4;                                        // +0x28F4
  ECFileAccess::FileAccess *fileAccess28f8;           // +0x28F8
  int unk28fc;                                        // +0x28FC
  int unk2900;                                        // +0x2900
  ECBase::ECDynArray<LockerUploadRequest> list2904;   // +0x2904
  ECBase::ECDynArray<LockerDownloadRequest> list2914; // +0x2914
  OnlineDownload *download2924;                       // +0x2924
  OnlineDownload *download2928;                       // +0x2928
  int unk292c;                                        // +0x292C
  int unk2930;                                        // +0x2930
  int unk2934;                                        // +0x2934
  int unk2938;                                        // +0x2938
  int unk293c;                                        // +0x293C
  int unk2940;                                        // +0x2940
  int unk2944;                                        // +0x2944
  int unk2948;                                        // +0x2948
  int unk294c;                                        // +0x294C
  int unk2950;                                        // +0x2950
  int unk2954;                                        // +0x2954
  int unk2958;                                        // +0x2958
  int unk295c;                                        // +0x295C
  int unk2960;                                        // +0x2960
  Multithreading::Mutex mutex2964;                    // +0x2964
  Multithreading::Mutex mutex2984;                    // +0x2984
  ECBase::ECDynArray<unsigned int> list29a4;          // +0x29A4
  bool flag29b4;                                      // +0x29B4
  bool flag29b5;                                      // +0x29B5
};
typedef char
    LockerManager_off_unk0[offsetof(LockerManager, unk0) == 0x0 ? 1 : -1];
typedef char
    LockerManager_off_wname4[offsetof(LockerManager, wname4) == 0x4 ? 1 : -1];
typedef char
    LockerManager_off_unk20[offsetof(LockerManager, unk20) == 0x20 ? 1 : -1];
typedef char
    LockerManager_off_unk8e4[offsetof(LockerManager, unk8e4) == 0x8E4 ? 1 : -1];
typedef char
    LockerManager_off_unk28ec[offsetof(LockerManager, unk28ec) == 0x28EC ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk28f0[offsetof(LockerManager, unk28f0) == 0x28F0 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk28f4[offsetof(LockerManager, unk28f4) == 0x28F4 ? 1
                                                                         : -1];
typedef char LockerManager_off_fileAccess28f8
    [offsetof(LockerManager, fileAccess28f8) == 0x28F8 ? 1 : -1];
typedef char
    LockerManager_off_unk28fc[offsetof(LockerManager, unk28fc) == 0x28FC ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2900[offsetof(LockerManager, unk2900) == 0x2900 ? 1
                                                                         : -1];
typedef char LockerManager_off_list2904
    [offsetof(LockerManager, list2904) == 0x2904 ? 1 : -1];
typedef char LockerManager_off_list2914
    [offsetof(LockerManager, list2914) == 0x2914 ? 1 : -1];
typedef char LockerManager_off_download2924
    [offsetof(LockerManager, download2924) == 0x2924 ? 1 : -1];
typedef char LockerManager_off_download2928
    [offsetof(LockerManager, download2928) == 0x2928 ? 1 : -1];
typedef char
    LockerManager_off_unk292c[offsetof(LockerManager, unk292c) == 0x292C ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2930[offsetof(LockerManager, unk2930) == 0x2930 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2934[offsetof(LockerManager, unk2934) == 0x2934 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2938[offsetof(LockerManager, unk2938) == 0x2938 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk293c[offsetof(LockerManager, unk293c) == 0x293C ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2940[offsetof(LockerManager, unk2940) == 0x2940 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2944[offsetof(LockerManager, unk2944) == 0x2944 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2948[offsetof(LockerManager, unk2948) == 0x2948 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk294c[offsetof(LockerManager, unk294c) == 0x294C ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2950[offsetof(LockerManager, unk2950) == 0x2950 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2954[offsetof(LockerManager, unk2954) == 0x2954 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2958[offsetof(LockerManager, unk2958) == 0x2958 ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk295c[offsetof(LockerManager, unk295c) == 0x295C ? 1
                                                                         : -1];
typedef char
    LockerManager_off_unk2960[offsetof(LockerManager, unk2960) == 0x2960 ? 1
                                                                         : -1];
typedef char LockerManager_off_mutex2964
    [offsetof(LockerManager, mutex2964) == 0x2964 ? 1 : -1];
typedef char LockerManager_off_mutex2984
    [offsetof(LockerManager, mutex2984) == 0x2984 ? 1 : -1];
typedef char LockerManager_off_list29a4
    [offsetof(LockerManager, list29a4) == 0x29A4 ? 1 : -1];
typedef char LockerManager_off_flag29b4
    [offsetof(LockerManager, flag29b4) == 0x29B4 ? 1 : -1];
typedef char LockerManager_off_flag29b5
    [offsetof(LockerManager, flag29b5) == 0x29B5 ? 1 : -1];
