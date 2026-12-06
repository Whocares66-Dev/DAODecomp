// The original translation unit of the object 0x004911E0..0x00497360 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py). Includes LockerUploadRequest and LockerDownloadRequest ctors/dtors (0x004911E0..0x00491460),
// proven part of this TU by GOG .CRT$XCU (no infinity pair between HttpManager 0x00ACE8A0 and LockerManager
// 0x00ACE920).

#include "PCH/OnlinePCH.h"
#include <limits>

// File-scope math constants in .rdata (0x00AEBE68..0x00AEBE73) preceding ATL statreg pointers.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kLockerManagerEpsilon = 0.000001f; // 0x00AEBE68
extern const float kLockerManagerPi = 3.1415927f;     // 0x00AEBE6C
extern const float kLockerManagerZero = 0.0f;         // 0x00AEBE70

#include "ATL/statreg.h"
#include "LockerUploadRequest.h"
#include "LockerDownloadRequest.h"
#include "Fesl/TxnPacket.h"
#include "LockerManager.h"
#include "ECBase/ECString.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00421E00.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "DirectoryEntry.h"
#include "LockerEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECMemory/ECMemory.h"
#include "DirtySDK/LockerApi.h"
#include "GUI/DragonAgeGUISystem.h"
#include "PopupData.h"
#include "GUI/GUICommunityFeatures.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "Gff4/FlatFile.h"
#include "ECFileAccess/FileAccess.h"

void OnlineDebugOutput(int, const char *);

#include <string.h>
#include "IGUISystem.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "Multithreading/ScopedLock.h"
#include "LocString.h"

namespace DirtySDK
{
struct LockerApiRef;

void FUN_00A1DD60(LockerApiRef *p, int id);

void FUN_00A1D850(LockerApiRef *ref);

int FUN_00A1DF70(LockerApiRef *ref);

} // namespace DirtySDK
extern LockerManager *g_lockerManager;

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0440;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0450;

extern const int DAT_00AF0454;

extern const unsigned int DAT_00AF0458;

static __forceinline LockerUploadRequest &AtIndex(ECBase::ECDynArray<LockerUploadRequest> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<LockerUploadRequest>::s_default;
}

static __forceinline void SetInfoEntry(ECFileAccess::ImageTextInfo &info, const ECBase::ECString &key, LocString &val)
{
    ECBase::ECString &slot = info.map[key];
    slot = *val.GetText();
}

static __forceinline void ReplaceAllStrings(ECBase::ECString &s, const ECBase::ECString &from,
                                            const ECBase::ECString &to)
{
    s.ReplaceAll((ECBase::ECString *)&from, (ECBase::ECString *)&to);
}

static __forceinline bool NotEqualString(ECBase::ECString &lhs, const ECBase::ECString &rhs)
{
    return lhs != (ECBase::ECString *)&rhs;
}

struct LockerDirectoryEntry
{
    DirectoryEntry entry;
    char rest[8];
};

struct LockerDirectory
{
    char name[0x60];
    int numFiles;
    int maxFiles;
    int numBytes;
    int maxBytes;
    LockerDirectoryEntry files[1];
};

#include <stddef.h>

namespace
{
typedef LockerUploadRequest StdLayoutClass0;

typedef char StdOffset0_buffer[offsetof(StdLayoutClass0, buffer) == 0x0 ? 1 : -1];

typedef char StdOffset0_bufferSize[offsetof(StdLayoutClass0, bufferSize) == 0x4 ? 1 : -1];

typedef char StdOffset0_fileName[offsetof(StdLayoutClass0, fileName) == 0x8 ? 1 : -1];

typedef char StdOffset0_directory[offsetof(StdLayoutClass0, directory) == 0x24 ? 1 : -1];

typedef char StdOffset0_description[offsetof(StdLayoutClass0, description) == 0x40 ? 1 : -1];

typedef char StdOffset0_resourceType[offsetof(StdLayoutClass0, resourceType) == 0x5C ? 1 : -1];

typedef char StdOffset0_category[offsetof(StdLayoutClass0, category) == 0x60 ? 1 : -1];

typedef char StdOffset0_overwrite[offsetof(StdLayoutClass0, overwrite) == 0x64 ? 1 : -1];

typedef char StdOffset0_isPublic[offsetof(StdLayoutClass0, isPublic) == 0x65 ? 1 : -1];

typedef char StdOffset0_silent[offsetof(StdLayoutClass0, silent) == 0x66 ? 1 : -1];

} // namespace
#include <windows.h>
#include "ECBase/ECDynArray.h"

extern const unsigned char DAT_00AF0460;

#include "ATL/CW2AEX.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/DomainPartition.h"
#include <stdlib.h>
#include <string>

// Natural COMDAT instantiated by LockerManager::Connect (true GOG winner is OnlineFeatures.cpp at 0x00479760;
// kept annotated here until tools/daodb.py allows CW2AEX vs DAOAddressLibrary typo CA2WEX at 0x00479760).
// FUNCTION: 0x00479760 ATL::CW2AEX<128>::CW2AEX

class IC
{
  public:
    virtual void vf00();
    virtual void vf04(Fesl::TxnPacket *a, Fesl::TxnPacket *b, int c);
};

class IB
{
  public:
    virtual IC *vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(Fesl::TxnPacket *d);
};

ServiceHubImpl *FUN_0041E250();

// FUNCTION: 0x004911E0
LockerUploadRequest::LockerUploadRequest(const LockerUploadRequest &other)
    : buffer(other.buffer), bufferSize(other.bufferSize), fileName(other.fileName), directory(other.directory),
      description(other.description)
{
    resourceType = other.resourceType;
    category = other.category;
    overwrite = other.overwrite;
    isPublic = other.isPublic;
    silent = other.silent;
}

// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest &other)
    : state(other.state), first(other.first), second(other.second)
{
    resourceType = other.resourceType;
    category = other.category;
    flag44 = other.flag44;
}

// FUNCTION: 0x00491300
LockerUploadRequest::LockerUploadRequest()
{
    buffer = 0;
    bufferSize = 0;
    resourceType = -1;
    category = 0;
    overwrite = 1;
    isPublic = 1;
    silent = 0;
}

// FUNCTION: 0x00491380
LockerUploadRequest::~LockerUploadRequest()
{
    if (buffer != 0)
    {
        ::operator delete((void *)buffer);
        buffer = 0;
    }
}

// FUNCTION: 0x00491400
LockerDownloadRequest::LockerDownloadRequest()
{
    state = -1;
    flag44 = true;
}

// FUNCTION: 0x00491460
LockerDownloadRequest::~LockerDownloadRequest()
{
}

// FUNCTION: 0x004914C0
bool LockerManager::AcquireLockerUrl()
{
    if (FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetService0() != 0)
        {
            if (static_cast<IB *>(FUN_0041E250()->GetService0())->vf00() != 0)
            {
                static_cast<IB *>(FUN_0041E250()->GetService0())->vf2C(download2924);
                IC *u = static_cast<IB *>(FUN_0041E250()->GetService0())->vf00();
                u->vf04(download2924, download2928, 10000);
                if (download2928->HasError() == 1 || download2928->GetStatus() != 0)
                {
                    ECBase::ECString w130;
                    w130 = EclipseGame::Get()->GetOnlineFeatures()->GetFeslErrorText(download2928->GetStatus(), 0, 0);
                    OnlineDebugOutput(0, "GetStats() Failed to obtain Locker URL!\n");
                }
                else
                {
                    Fesl::TagBufferReader buf;
                    buf.ReadUrl(download2928);
                    wname4 = buf.GetValue();
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x004916B0
void LockerManager::DeleteFileById(int id)
{
    if (lockerApi != 0)
    {
        LockerDirectory *obj = static_cast<LockerDirectory *>(DirtySDK::LockerApiGetDirectory(lockerApi));
        if (obj != 0 && obj->numFiles > 0)
        {
            for (int i = 0; i < obj->numFiles; ++i)
            {
                ECBase::ECString s(obj->files[i].entry.identifier);
                if (s.WideToLongSigned() == id)
                {
                    DirtySDK::FUN_00A1DD60(lockerApi, i);
                    break;
                }
            }
        }
    }
}

// FUNCTION: 0x004917A0
void LockerManager::UpdateDirectoryStats(void *event)
{
    LockerDirectory *obj =
        static_cast<LockerDirectory *>(DirtySDK::LockerApiGetDirectory(*static_cast<DirtySDK::LockerApiRef **>(event)));
    int i = 0;
    if (obj != 0)
    {
        lockerFileCount = obj->numFiles;
        maxLockerFiles = obj->maxFiles;
        unk2934 = obj->maxBytes;
        unk2938 = obj->numBytes;
        if (obj->numFiles > 0)
        {
            unk2944 = 0;
            unk294c = 0;
            unk2954 = 0;
            unk295c = 0;
            if (obj->numFiles > 0)
            {
                LockerDirectoryEntry *entryPtr = obj->files;
                do
                {
                    {
                        ECBase::ECString s(entryPtr->entry.fileType);
                        switch (s.WideToLongSigned())
                        {
                        case 1:
                        case 2:
                            unk294c = unk294c + 1;
                            break;
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                            unk2944 = unk2944 + 1;
                            break;
                        default:
                            unk295c = unk295c + 1;
                        }
                    }
                    i = i + 1;
                    ++entryPtr;
                } while (i < obj->numFiles);
            }
        }
        CClientExoApp *app = g_clientExoApp;
        IGUISystem *gs = app->guiSystem;
        if (gs != 0)
        {
            GUI::GUICommunityFeatures *f = static_cast<GUI::GUICommunityFeatures *>(gs->Scene(0x38));
            if (f != 0)
            {
                f->UpdateAchievementText();
            }
        }
    }
}

// From src/Online/0x00491900_LockerUploadRequest_operator.cpp
// FUNCTION: 0x00491900
inline LockerUploadRequest &LockerUploadRequest::operator=(const LockerUploadRequest &other)
{
    buffer = other.buffer;
    bufferSize = other.bufferSize;
    fileName = other.fileName;
    directory = other.directory;
    description = other.description;
    resourceType = other.resourceType;
    category = other.category;
    overwrite = other.overwrite;
    isPublic = other.isPublic;
    silent = other.silent;
    return *this;
}

// FUNCTION: 0x00491960
int LockerManager::ReadChunk(void *transfer, int count)
{
    char *t = (char *)transfer;
    *(int *)(t + 0x28cc) += count;
    int pos = *(int *)(t + 0x28cc);
    int n = 0x1000;
    int end = *(int *)(t + 0x28d0);
    if (!(pos + 0x1000 <= end))
    {
        n = end - pos;
        if (n < 0)
        {
            return n;
        }
    }
    if (uploadBuffer == 0)
    {
        return n;
    }
    if (n == 0)
    {
        return 0;
    }
    memcpy(t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8, (char *)uploadBuffer + pos, n);
    return n;
}

// FUNCTION: 0x004919D0
bool LockerManager::WriteChunk(void *transfer, int count)
{
    ECFileAccess::FileAccess *fa = transferFile;
    if (fa != 0 && fa->handle != (void *)-1)
    {
        char *t = (char *)transfer;
        unsigned int n = fa->Write(t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8, count, 1);
        if (n != (unsigned int)count)
        {
            OnlineDebugOutput(0, "WriteChunk FAILED! Failed to write data.\n");
            return false;
        }
        *(int *)(t + 0x28cc) += count;
        return true;
    }
    OnlineDebugOutput(0, "WriteChunk FAILED! Invalid file handle.\n");
    return false;
}

struct LockerTransferCounters
{
    char pad0[0x28cc];
    int received;
    int total;
};

// FUNCTION: 0x00491A40
void LockerManager::ShowTransferProgress(void *transfer, int unused, unsigned char show)
{
    if (show == 1)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            GUI::GUICommunityFeatures *obj = static_cast<GUI::GUICommunityFeatures *>(gui->Scene(0x38));
            if (obj != 0)
            {
                float v = (float)static_cast<LockerTransferCounters *>(transfer)->received /
                          (float)static_cast<LockerTransferCounters *>(transfer)->total;
                obj->attr144.Set(v);
            }
        }
    }
}

// FUNCTION: 0x00491A90 std::vector<LockerUploadRequest>::size

#pragma strict_gs_check(push, on)

// FUNCTION: 0x00491DA0 ECBase::ECDynArray<LockerUploadRequest>::At

// FUNCTION: 0x00491DE0 ECBase::ECDynArray<LockerDownloadRequest>::At

// FUNCTION: 0x004923A0
DirectoryEntry LockerManager::GetDirectoryEntry(ECBase::ECString *name)
{
    LockerDirectory *obj = static_cast<LockerDirectory *>(DirtySDK::LockerApiGetDirectory(lockerApi));
    if (obj != 0 && obj->numFiles > 0)
    {
        LockerDirectoryEntry *entryPtr = obj->files;
        for (int i = 0; i < obj->numFiles; ++i)
        {
            {
                const DirectoryEntry *entry = &entryPtr->entry;
                ECBase::ECString s(entry->identifier);
                ECBase::ECString cmp;
                cmp.AssignUtf8(entry->fileName);
                if (cmp.EqualsNoCase(*name))
                {
                    return obj->files[i].entry;
                }
            }
            ++entryPtr;
        }
    }

    ECBase::ECString empty("");
    DirectoryEntry result;
    result.attributes = 0;
    result.localSize = 0;
    result.fileSize = 0;
    result.permissions = 0;
    result.version = 0;
    strncpy(result.description, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.metadata, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.gameName, empty.ToNarrow().c_str(), 0x40);
    strncpy(result.identifier, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.fileName, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.fileType, empty.ToNarrow().c_str(), 0x10);
    return result;
}

#pragma strict_gs_check(pop)

static __forceinline const int *FirstDeleteId(ECBase::ECDynArray<int> &requests)
{
    unsigned int count;
    if (requests.RawFirst() != 0 && (count = requests.RawLast() - requests.RawFirst()) != 0)
    {
        if (!(0 < count))
        {
            _invalid_parameter_noinfo();
        }
        return requests.RawFirst();
    }
    return &ECBase::ECDynArray<int>::s_default;
}

// FUNCTION: 0x00492700
bool LockerManager::StartNextDelete()
{
    int id;
    {
        Multithreading::ScopedLock lock(&deleteQueueMutex, true);
        if (deleteQueue.empty())
        {
            currentOperation = 0;
            return false;
        }
        id = *FirstDeleteId(deleteQueue);
        deleteQueue.RemoveAt(0);
    }
    if (id != 0 && directoryReceived)
    {
        currentOperation = 5;
        DeleteFileById(id);
        return true;
    }
    return false;
}

// FUNCTION: 0x00492AC0 ECBase::ECDynArray<LockerUploadRequest>::RemoveAt

// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt

// FUNCTION: 0x00493280
bool LockerManager::StartDownload()
{
    if ((unsigned int)++transferDelayCounter < (unsigned int)transferDelay)
    {
        return false;
    }
    transferDelayCounter = 0;
    if (downloadQueue.InlineSize() == 0)
    {
        currentOperation = 0;
        return false;
    }

    LockerDownloadRequest request(*static_cast<LockerDownloadRequest *>(downloadQueue.At(0)));
    LockerDirectory *directory = static_cast<LockerDirectory *>(DirtySDK::LockerApiGetDirectory(lockerApi));
    if (directory == 0)
    {
        OnlineDebugOutput(0, "StartDownload() failed! No Directory");
        return false;
    }
    if (request.state >= directory->numFiles)
    {
        downloadQueue.RemoveAt(0);
        currentOperation = 0;
        return false;
    }

    ECBase::ECString first(request.first);
    ECBase::ECString second(request.second);
    int type = request.resourceType;
    ECBase::ECString extension = ECFileAccess::Aliases::Get()->GetExtensionForType(&type);
    ECBase::ECString path = second + "\\" + first + L"." + extension;
    unsigned int disposition = DAT_00AF0450;
    if (request.flag44)
    {
        disposition = DAT_00AF0454;
    }

    transferFile = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(path), DAT_00AF0440, disposition, 2);
    if (transferFile == 0 || transferFile->handle == (void *)-1)
    {
        ECBase::ECString error(*LocString(0x5b699).GetText());
        OnlineDebugOutput(0, error.ToNarrow().c_str());
        if (transferFile != 0)
        {
            delete transferFile;
            transferFile = 0;
        }
        downloadQueue.RemoveAt(0);
        currentOperation = 0;
        return false;
    }

    currentOperation = 3;
    transferSize = directory->files[request.state].entry.fileSize;
    transferStartTime = GetTickCount();
    DirtySDK::LockerApiStartDownload(lockerApi, request.state);
    ECBase::ECString message, name;
    name.AssignUtf8(directory->files[request.state].entry.fileName);
    ECBase::ECString::Format(&message, L"Downloading file: %s : %d/%d", name.c_str(), bytesTransferred, transferSize);
    OnlineDebugOutput(0, message.ToNarrow().c_str());
    return true;
}

// From src/Online/0x004940A0_LockerManager_LockerManager.cpp
LockerManager *g_lockerManager;

// FUNCTION: 0x00493850
void LockerManager::FinishDownload(void *locker, int result)
{
    if (transferFile != 0)
    {
        delete transferFile;
        transferFile = 0;
    }
    downloadQueue.RemoveAt(0);
    LockerManager *lm = static_cast<LockerManager *>(locker);
    lm->transferBytesReceived = 0;
    lm->transferBytesTotal = 0;
    lm->transferResult = 0;
    currentOperation = 0;
}

static __forceinline LockerUploadRequest &FirstUpload(ECBase::ECDynArray<LockerUploadRequest> &requests)
{
    if (requests.InlineSize() != 0)
    {
        return requests.CheckedAt(0);
    }
    return ECBase::ECDynArray<LockerUploadRequest>::s_default;
}

// FUNCTION: 0x00493F20 std::vector<LockerUploadRequest>::push_back

static __forceinline LockerUploadRequest &QueuedUploadAt(ECBase::ECDynArray<LockerUploadRequest> &requests,
                                                         unsigned int i)
{
    if (i < requests.InlineSize())
    {
        _ReadWriteBarrier();
        return requests.RawFirst()[i];
    }
    return ECBase::ECDynArray<LockerUploadRequest>::s_default;
}

// FUNCTION: 0x004940A0
LockerManager::LockerManager()
    : uploadQueue(0), downloadQueue(0), unk2934(-1), unk2938(-1), maxLockerFiles(-1), lockerFileCount(-1), unk2944(-1),
      unk2948(0x15e), unk294c(-1), unk2950(10), unk2954(-1), unk2958(10), unk295c(-1), unk2960(100),
      uploadQueueMutex(true, 0), deleteQueueMutex(true, 0), deleteQueue(0)
{
    download2924 = new Fesl::TxnPacket();
    download2928 = new Fesl::TxnPacket();
    lockerApi = 0;
    transferFile = 0;
    uploadBuffer = 0;
    maxBufferedUploads = 2;
    g_lockerManager = this;
    transferDelay = 0;
    transferDelayCounter = 0;
    currentOperation = 0;
    directoryReceived = false;
    cleanupQueued = false;
}

// FUNCTION: 0x00494230
void LockerManager::ClearQueues()
{
    {
        Multithreading::ScopedLock lock(&uploadQueueMutex, true);
        while (uploadQueue.InlineSize())
        {
            if (FirstUpload(uploadQueue).buffer)
            {
                ECMemory::Free((void *)FirstUpload(uploadQueue).buffer);
                FirstUpload(uploadQueue).buffer = 0;
            }
            uploadQueue.RemoveAt(0);
        }
    }
    {
        Multithreading::ScopedLock lock(&deleteQueueMutex, true);
        deleteQueue.Clear(true);
    }
    while (downloadQueue.size())
        downloadQueue.RemoveAt(0);
}

// FUNCTION: 0x00494400
bool LockerManager::QueueUpload(LockerUploadRequest req)
{
    unsigned count = 0;
    if (EclipseGame::Get() != 0 && EclipseGame::Get()->IsConsoleEnabled())
        return true;

    {
        Multithreading::ScopedLock lock(&uploadQueueMutex, true);
        for (unsigned i = 0; i < uploadQueue.InlineSize(); ++i)
        {
            if (QueuedUploadAt(uploadQueue, i).fileName == req.fileName)
                return false;
        }
    }

    {
        Multithreading::ScopedLock lock2(&uploadQueueMutex, true);
        count = uploadQueue.InlineSize();
    }

    if (count >= (unsigned)maxBufferedUploads)
    {
        if (req.buffer != 0)
        {
            ::operator delete((void *)req.buffer);
            req.buffer = 0;
        }
        req.bufferSize = 0;
    }

    {
        Multithreading::ScopedLock lock3(&uploadQueueMutex, true);
        uploadQueue.push_back(req);
    }

    return true;
}

// FUNCTION: 0x004945C0
bool LockerManager::StartUpload()
{
    if ((unsigned int)++transferDelayCounter < (unsigned int)transferDelay)
    {
        return false;
    }
    transferDelayCounter = 0;

    LockerUploadRequest req;
    {
        Multithreading::ScopedLock lock(&uploadQueueMutex, true);
        if (uploadQueue.InlineSize() == 0)
        {
            currentOperation = 0;
            return false;
        }
        req = *(LockerUploadRequest *)uploadQueue.At(0);
    }

    if (currentOperation != 0 || !directoryReceived || transferFile != 0)
    {
        return false;
    }

    if (lockerApi == 0)
    {
        if (req.silent == 0)
        {
            GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                ECBase::ECString msg(*LocString(0x5fe91).GetText());
                PopupData popup;
                popup.first.AssignText(msg);
                *(unsigned char *)&popup.showInputBox = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&popup);
            }
        }
        {
            Multithreading::ScopedLock lock(&uploadQueueMutex, true);
            uploadQueue.RemoveAt(0);
        }
        currentOperation = 0;
        return false;
    }

    currentOperation = 4;
    if (uploadBuffer != 0)
    {
        ::operator delete((void *)uploadBuffer);
        uploadBuffer = 0;
    }

    ECBase::ECString game(L"Dragonage: Origins");
    ECBase::ECString fileName(req.fileName);
    ECBase::ECString dirPath(req.directory);
    ECBase::ECString category((long)req.category, (const wchar_t *)0);
    ECBase::ECString ext;
    int overwrite = req.overwrite;
    bytesTransferred = 0;
    transferStartTime = 0;
    unk28e8 = 0;

    DirectoryEntry entry;
    strncpy(entry.gameName, game.ToNarrow().c_str(), 0x40);
    ReplaceAllStrings(fileName, L"/", L"\\");

    if (dirPath.size() == 0)
    {
        if (fileName.size() != 0)
        {
            int pos = (int)fileName.find_last_of(L"\\", (unsigned int)-1);
            if (pos >= 0)
            {
                dirPath = fileName.Left(pos);
                fileName = fileName.Right(fileName.size() - pos - 1);
            }
        }
    }
    else if (fileName.size() == 0)
    {
        int pos = (int)dirPath.find_last_of(L"\\", (unsigned int)-1);
        if (pos >= 0)
        {
            fileName = dirPath.Right(dirPath.size() - pos - 1);
            dirPath = dirPath.Left(pos);
        }
    }

    if (overwrite != 0)
    {
        DirectoryEntry existing = GetDirectoryEntry(&fileName);
        ECBase::ECString existingId(existing.identifier);
        if (existingId.size() != 0)
        {
            strncpy(entry.identifier, existing.identifier, 0x14);
            strncpy(entry.gameName, existing.gameName, 0x40);
            strncpy(entry.fileType, existing.fileType, 0x10);
            entry.attributes = existing.attributes;
            entry.permissions = existing.permissions;
            entry.version = existing.version;
        }
        else
        {
            overwrite = 0;
        }
    }
    if (overwrite == 0)
    {
        memset(entry.identifier, 0, 0x14);
        entry.permissions = 7;
    }

    if (req.resourceType == -1)
    {
        int dot = (int)fileName.find_last_of(L".", (unsigned int)-1);
        if (dot >= 0)
        {
            ext = fileName.Right(fileName.size() - dot - 1);
        }
    }
    else
    {
        int typeCopy = req.resourceType;
        ext = ECFileAccess::Aliases::Get()->GetExtensionForType(&typeCopy);
    }

    strncpy(entry.fileName, fileName.ToNarrow().c_str(), 0x80);
    strncpy(entry.description, req.description.ToNarrow().c_str(), 0x80);
    strncpy(entry.fileType, category.ToNarrow().c_str(), 0x10);

    entry.attributes = req.isPublic != 0 ? 0x10001 : 0x10002;

    if (req.buffer != 0 && req.bufferSize > 0)
    {
        transferSize = req.bufferSize;
        entry.fileSize = req.bufferSize;
        uploadBuffer = req.buffer;
        entry.localSize = req.bufferSize + 100;
    }
    else
    {
        ECBase::ECString fullPath;
        if (NotEqualString(fileName.Right(4), L"." + ext))
        {
            fullPath = dirPath + "\\" + fileName + L"." + ext;
        }
        else
        {
            fullPath = dirPath + "\\" + fileName;
        }

        transferFile =
            new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(fullPath), DAT_00AF0444, DAT_00AF0458, 2);
        if (transferFile != 0 && transferFile->handle != (void *)-1 && transferFile->Size() > 0)
        {
            unsigned int sz = transferFile->Size();
            transferSize = sz;
            entry.fileSize = sz;
            entry.localSize = sz + 100;
            uploadBuffer = (int)::operator new(transferFile->Size());
            if (transferFile->Read((void *)uploadBuffer, transferFile->Size(), 1) != transferFile->Size())
            {
                if (req.silent == 0)
                {
                    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
                    if (gui != 0)
                    {
                        ECBase::ECString msg(*LocString(0x5fe92).GetText());
                        PopupData popup;
                        popup.first.AssignText(msg);
                        *(unsigned char *)&popup.showInputBox = 0;
                        popup.locs28[0].SetStringId(0x4f76b);
                        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                        gui->ShowPopup(&popup);
                    }
                }
                if (uploadBuffer != 0)
                {
                    ::operator delete((void *)uploadBuffer);
                    uploadBuffer = 0;
                }
                if (transferFile != 0)
                {
                    delete transferFile;
                    transferFile = 0;
                }
                {
                    Multithreading::ScopedLock lock(&uploadQueueMutex, true);
                    uploadQueue.RemoveAt(0);
                }
                currentOperation = 0;
                return false;
            }
            if (transferFile != 0)
            {
                delete transferFile;
                transferFile = 0;
            }
        }
        else
        {
            if (req.silent == 0)
            {
                GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
                if (gui != 0)
                {
                    ECBase::ECString msg(*LocString(0x5fe93).GetText());
                    PopupData popup;
                    popup.first.AssignText(msg);
                    *(unsigned char *)&popup.showInputBox = 0;
                    popup.locs28[0].SetStringId(0x4f76b);
                    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                    gui->ShowPopup(&popup);
                }
            }
            if (uploadBuffer != 0)
            {
                ::operator delete((void *)uploadBuffer);
                uploadBuffer = 0;
            }
            if (transferFile != 0)
            {
                delete transferFile;
                transferFile = 0;
            }
            ClearQueues();
            currentOperation = 0;
            return false;
        }
    }

    ReadChunk(&lockerApi, 0);
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICommunityFeatures *cf = (GUI::GUICommunityFeatures *)gui->Scene(0x38);
        if (cf != 0)
        {
            cf->pendingUploadFileName = req.fileName;
        }
    }
    transferStartTime = GetTickCount();
    DirtySDK::LockerApiStartUpload(lockerApi, &entry, (int)pad_0024, overwrite, 0);
    return true;
}

ECFileAccess::JPGFileAccess::ExifTemplate ECFileAccess::JPGFileAccess::s_exifTemplate = {
    {0xFF, 0xD8},
    {0xFF, 0xE1},
    {0, 0},
    {'E', 'x', 'i', 'f', 0, 0},
    {'I', 'I'},
    0x2A,
    8,
    2,
    0x131,
    2,
    0,
    0x26,
    0x8769,
    4,
    1,
    0,
    0,
    1,
    0x927C,
    7,
    0,
    0,
    0,
    {'U', 'N', 'I', 'C', 'O', 'D', 'E', 0}};

// FUNCTION: 0x004954D0
int LockerManager::QueueCleanup(DirtySDK::LockerApiRef **locker)
{
    DirtySDK::LockerApiRef **api = locker;
    LockerDirectory *directory =
        api != 0 && *api != 0 ? static_cast<LockerDirectory *>(DirtySDK::LockerApiGetDirectory(*api)) : 0;
    struct
    {
        int index;
        LockerDirectoryEntry *entry;
        ECBase::ECDynArray<int> *list;
        Multithreading::Mutex *mutex;
    } state;
    int result = 0;
    state.mutex = &deleteQueueMutex;
    {
        Multithreading::ScopedLock lock(state.mutex, true);
        state.list = &deleteQueue;
        state.list->Clear(result);
    }
    if (directory != 0 && directoryReceived == true)
    {
        ECBase::ECString message;
        ECBase::ECString name;
        ECBase::ECString other;
        DirtySDK::LockerApiSortDirectory(*api, 4, -1);
        ECBase::ECString directoryName;
        directoryName.AssignUtf8(directory->name);
        ECBase::ECString::Format(&message, L"QueueLockerCleanup running on the locker for \"%s\"...",
                                 directoryName.c_str());
        OnlineDebugOutput(0, message.ToNarrow().c_str());
        state.index = 0;
        if (state.index < directory->numFiles)
        {
            state.entry = directory->files;
            do
            {
                if (state.entry->entry.version == 0)
                {
                    name.AssignUtf8(state.entry->entry.fileName);
                    for (int j = 0; j < directory->numFiles; ++j)
                    {
                        if (j != state.index)
                        {
                            other.AssignUtf8(directory->files[j].entry.fileName);
                            if (name == other)
                            {
                                ECBase::ECString id(directory->files[j].entry.identifier);
                                int value = id.WideToLongSigned();
                                if (!state.list->VectorContains(value))
                                {
                                    Multithreading::ScopedLock lock(state.mutex, true);
                                    ECBase::ECString currentId(state.entry->entry.identifier);
                                    int n = currentId.WideToLongSigned();
                                    value = n;
                                    state.list->push_back(value);
                                    ECBase::ECString::Format(&message,
                                                             L"QueueLockerCleanup:  file %d: \"%s\" to be removed...",
                                                             n, other.c_str());
                                    OnlineDebugOutput(0, message.ToNarrow().c_str());
                                    break;
                                }
                            }
                        }
                    }
                }
                ++state.index;
                ++state.entry;
            } while (state.index < directory->numFiles);
        }
        {
            Multithreading::ScopedLock lock(state.mutex, true);
            result = state.list->InlineSize();
        }
        ECBase::ECString::Format(&message, L"QueueLockerCleanup:  %d duplicate files to be removed from locker",
                                 result);
        OnlineDebugOutput(0, message.ToNarrow().c_str());
    }
    else
    {
        OnlineDebugOutput(0, "QueueLockerCleanup:  no directory available");
    }
    return result;
}

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    imageText.map.clear();
}

// FUNCTION: 0x00495A50
void LockerManager::Disconnect()
{
    ClearQueues();
    if (lockerApi != 0)
    {
        DirtySDK::FUN_00A1D850(lockerApi);
        lockerApi = 0;
    }
    if (download2924 != 0)
    {
        download2924->Clear();
    }
    if (download2928 != 0)
    {
        download2928->Clear();
    }
    ECFileAccess::FileAccess *fa = transferFile;
    currentOperation = 0;
    if (fa != 0)
    {
        delete fa;
        transferFile = 0;
    }
    if (uploadBuffer != 0)
    {
        ::operator delete((void *)uploadBuffer);
        uploadBuffer = 0;
    }
}

// FUNCTION: 0x00495AD0
void LockerManager::Update()
{
    if (currentOperation == 0 && lockerApi != 0)
    {
        if (DirtySDK::FUN_00A1DF70(lockerApi) != 0)
        {
            unsigned int n;
            {
                Multithreading::ScopedLock lock(&uploadQueueMutex, true);
                n = uploadQueue.InlineSize();
            }
            if (n > 0)
            {
                StartUpload();
                return;
            }
            if (downloadQueue.RawFirst() != 0 && downloadQueue.RawLast() - downloadQueue.RawFirst() != 0)
            {
                StartDownload();
                return;
            }
            {
                Multithreading::ScopedLock lock(&deleteQueueMutex, true);
                n = deleteQueue.InlineSize();
            }
            if (n > 0)
            {
                StartNextDelete();
                return;
            }
        }
    }
}

// FUNCTION: 0x00495BD0
void LockerManager::FinishUpload(void *locker, int result)
{
    if (uploadBuffer != 0)
    {
        ::operator delete((void *)uploadBuffer);
        uploadBuffer = 0;
    }

    ECBase::ECString path;
    int kind = 0;
    {
        Multithreading::ScopedLock lock(&uploadQueueMutex, true);
        if (uploadQueue.InlineSize() != 0)
        {
            path = AtIndex(uploadQueue, 0).directory + AtIndex(uploadQueue, 0).fileName;
            kind = AtIndex(uploadQueue, 0).category;
            uploadQueue.RemoveAt(0);
        }
    }

    LockerManager *lm = (LockerManager *)locker;
    lm->transferBytesReceived = 0;
    lm->transferBytesTotal = 0;
    lm->transferResult = 0;
    currentOperation = 0;

    if (result != -1)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            GUI::GUICommunityFeatures *cf = (GUI::GUICommunityFeatures *)gui->Scene(0x38);
            if (cf != 0)
            {
                cf->ReadPendingScreenshot();
            }
            else
            {
                if (path.size() != 0 && kind >= 5 && kind <= 7)
                {
                    ECFileAccess::JPGFileAccess jpg(&path, (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
                    if (jpg.handle != (void *)-1)
                    {
                        ECFileAccess::ImageTextInfo info(jpg.imageText);
                        SetInfoEntry(info, L"Status", LocString(0x5c000));
                        jpg.WriteExifIfAny(&info);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00495F10
void LockerManager::LockerCallback(DirtySDK::LockerApiRef *handle, int event, DirtySDK::LockerFile *fileName,
                                   void *locker)
{
    char *t = (char *)locker;
    ECBase::ECString text;
    ECBase::ECString message;
    ECBase::ECString::Format(&message, L"LockerCallback: Called with eEvent = %d", event);
    OnlineDebugOutput(0, message.ToNarrow().c_str());

    switch (event)
    {
    case -1: {
        int error = DirtySDK::LockerApiGetError(handle);
        bool clearQueues = false;
        switch (error)
        {
        case 0:
            text = *LocString(0x5b69a).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 1:
            text = *LocString(0x5b69a).GetText();
            text = *LocString(0x5b69b).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 2:
            text = *LocString(0x5b69c).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 3:
            text = *LocString(0x5b6a1).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            break;
        case 4:
            text = *LocString(0x5b69e).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 5:
            text = *LocString(0x5b69d).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 6:
            text = *LocString(0x5b6a0).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            break;
        case 7:
            text = *LocString(0x5b6a2).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            break;
        case 8:
            text = *LocString(0x5b6a3).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            break;
        case 9:
            text = *LocString(0x5b6a4).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            break;
        case 100:
            text = *LocString(0x5b6a5).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 101:
            text = *LocString(0x5b6a6).GetText();
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        }

        bool show = true;
        {
            Multithreading::ScopedLock lock(&uploadQueueMutex, true);
            if (currentOperation == 4)
            {
                if (uploadQueue.size() > 0 && ((LockerUploadRequest *)uploadQueue.At(0))->silent != 0)
                {
                    show = false;
                }
            }
        }
        if (currentOperation == 5)
        {
            show = false;
        }
        if (text.size() != 0 && show)
        {
            GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                PopupData popup;
                popup.first.AssignText(text);
                *(unsigned char *)&popup.showInputBox = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&popup);
            }
        }
        if (currentOperation == 4)
        {
            if (clearQueues)
            {
                ClearQueues();
            }
            FinishUpload(locker, -1);
            currentOperation = 0;
        }
        else
        {
            if (currentOperation == 3)
            {
                FinishDownload(locker, -1);
            }
            currentOperation = 0;
        }
        break;
    }
    case 0:
        OnlineDebugOutput(0, "_LockerCallback: NULL Event.");
        break;
    case 1:
        OnlineDebugOutput(0, "_LockerCallback: Directory Update Event.");
        UpdateDirectoryStats(locker);
        directoryReceived = true;
        if (!cleanupQueued)
        {
            cleanupQueued = true;
            QueueCleanup(static_cast<DirtySDK::LockerApiRef **>(locker));
        }
        if (currentOperation == 4)
        {
            FinishUpload(locker, 1);
        }
        else if (currentOperation == 5)
        {
            currentOperation = 0;
        }
        break;
    case 2: {
        int count = DirtySDK::LockerApiWrite(*(DirtySDK::LockerApiRef **)t, t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8);
        if (count > 0)
        {
            *(int *)(t + 0x28c8) = *(int *)(t + 0x28c8) == 0;
            int result = ReadChunk(locker, count);
            if (result == 0)
            {
                ECBase::ECString name;
                name.AssignUtf8((const char *)fileName);
                ECBase::ECString progress;
                ECBase::ECString::Format(&progress, L"Uploading File %s : %d/%d", name.c_str(), *(int *)(t + 0x28cc),
                                         *(int *)(t + 0x28d0));
                OnlineDebugOutput(0, progress.ToNarrow().c_str());
                OnlineDebugOutput(0, "locker: Last file chunk copied for upload.\n");
                ShowTransferProgress(locker, (int)fileName, 1);
            }
            else if (result < 0)
            {
                ECBase::ECString name;
                name.AssignUtf8((const char *)fileName);
                ECBase::ECString progress;
                ECBase::ECString::Format(&progress, L"Uploading File %s : %d/%d", name.c_str(), *(int *)(t + 0x28cc),
                                         *(int *)(t + 0x28d0));
                OnlineDebugOutput(0, progress.ToNarrow().c_str());
                OnlineDebugOutput(0, "locker: operation terminated due to memory read error.\n");
                bool show = true;
                {
                    Multithreading::ScopedLock lock(&uploadQueueMutex, true);
                    if (uploadQueue.size() > 0 && ((LockerUploadRequest *)uploadQueue.At(0))->silent != 0)
                    {
                        show = false;
                    }
                }
                DirtySDK::LockerApiAbort(*(DirtySDK::LockerApiRef **)t);
                FinishUpload(locker, 2);
                if (show)
                {
                    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
                    if (gui != 0)
                    {
                        ECBase::ECString msg(*LocString(0x5fe94).GetText());
                        PopupData popup;
                        popup.first.AssignText(msg);
                        *(unsigned char *)&popup.showInputBox = 0;
                        popup.locs28[0].SetStringId(0x4f76b);
                        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                        gui->ShowPopup(&popup);
                    }
                }
            }
            else
            {
                ECBase::ECString name;
                name.AssignUtf8((const char *)fileName);
                ECBase::ECString progress;
                ECBase::ECString::Format(&progress, L"Uploading File %s : %d/%d", name.c_str(), *(int *)(t + 0x28cc),
                                         *(int *)(t + 0x28d0));
                OnlineDebugOutput(0, progress.ToNarrow().c_str());
                ShowTransferProgress(locker, (int)fileName, 1);
            }
        }
        break;
    }
    case 3: {
        int count = DirtySDK::LockerApiRead(*(DirtySDK::LockerApiRef **)t, t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8);
        if (count > 0)
        {
            if (!WriteChunk(locker, count))
            {
                ShowTransferProgress(locker, (int)fileName, 0);
                FinishDownload(locker, 3);
                DirtySDK::LockerApiAbort(*(DirtySDK::LockerApiRef **)t);
            }
            else
            {
                ECBase::ECString name;
                name.AssignUtf8((const char *)fileName);
                ECBase::ECString progress;
                ECBase::ECString::Format(&progress, L"Downloading File %s : %d/%d", name.c_str(), *(int *)(t + 0x28cc),
                                         *(int *)(t + 0x28d0));
                OnlineDebugOutput(0, progress.ToNarrow().c_str());
                if (*(int *)(t + 0x28cc) == *(int *)(t + 0x28d0))
                {
                    OnlineDebugOutput(0, "locker: Last file chunk copied for download.\n");
                }
                ShowTransferProgress(locker, (int)fileName, 0);
            }
            *(int *)(t + 0x28c8) = *(int *)(t + 0x28c8) == 0;
        }
        break;
    }
    case 4:
        OnlineDebugOutput(0, "_LockerCallback: Data transfer operation is complete.");
        if (currentOperation == 3)
        {
            FinishDownload(locker, 3);
        }
        break;
    }
}

// Character storage preserves the original /GS local ordering.
class PopupStorage
{
  public:
    char storage[sizeof(PopupData)];
    __forceinline PopupStorage()
    {
        ((PopupData *)storage)->PopupData::PopupData();
    }
    __forceinline ~PopupStorage()
    {
        ((PopupData *)storage)->~PopupData();
    }
};

class VObj
{
  public:
    virtual void *vf00();
    virtual void *vf04();
    virtual void *vf08();
    virtual void *vf0C();
    virtual void *vf10();
    virtual void *vf14();
    virtual void *vf18();
    virtual void *vf1C();
    virtual void *vf20();
    virtual void *vf24();
    virtual void *vf28();
};

#define AS(p) ((VObj *)(p))

Fesl::ConnectionManagerImpl *FUN_0041E260();

namespace DirtySDK
{
struct LockerFile;

LockerApiRef *FUN_00A1D750(const char *name, void(__cdecl *callback)(LockerApiRef *, int, LockerFile *, void *),
                           void *userdata);

void FUN_00A1D890(LockerApiRef *record, const char *first, const char *second);

void FUN_00A1D8D0(LockerApiRef *p, const char *persona, const char *game);

} // namespace DirtySDK
// FUNCTION: 0x00496F90
void __cdecl LockerManager::StaticLockerCallback(DirtySDK::LockerApiRef *handle, int event,
                                                 DirtySDK::LockerFile *fileName, void *locker)
{
    g_lockerManager->LockerCallback(handle, event, fileName, locker);
}

float DAT_00c2afbc = std::numeric_limits<float>::infinity();

double DAT_00c2afc0 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACE920 `dynamic initializer for 'DAT_00c2afbc''

// FUNCTION: 0x00ACE930 `dynamic initializer for 'DAT_00c2afc0''

// FUNCTION: 0x00ACE940 `dynamic initializer for 'ECBase::ECDynArray<LockerUploadRequest>::s_default''

// FUNCTION: 0x00ACE960 `dynamic initializer for 'ECBase::ECDynArray<LockerDownloadRequest>::s_default''

// FUNCTION: 0x00AD55E0 `dynamic atexit destructor for 'ECBase::ECDynArray<LockerDownloadRequest>::s_default''

// FUNCTION: 0x00AD55F0 `dynamic atexit destructor for 'ECBase::ECDynArray<LockerUploadRequest>::s_default''

// From src/Online/0x00496FB0_LockerManager_LockerManager.cpp
// FUNCTION: 0x00496FB0
LockerManager::~LockerManager()
{
    Disconnect();
    Fesl::TxnPacket *p = download2924;
    if (p != 0)
    {
        p->~TxnPacket();
        ::operator delete(p);
        download2924 = 0;
    }
    p = download2928;
    if (p != 0)
    {
        p->~TxnPacket();
        ::operator delete(p);
        download2928 = 0;
    }
}

// FUNCTION: 0x004970A0
bool LockerManager::Connect()
{
    char buf[100];
    if (lockerApi != 0)
    {
        return false;
    }
    if (!(wname4.size() != 0 && wname4.size() <= 0x100 && FUN_0041E250() != 0 && FUN_0041E250()->GetManager5() != 0 &&
          AS(FUN_0041E250()->GetManager5())->vf28() != 0 && FUN_0041E250()->vf54() != 0))
    {
        GUI::DragonAgeGUISystem *gs = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            ECBase::ECString msg(*(ECBase::ECString *)LocString(0x5fe95).GetText());
            PopupStorage popupStorage;
            PopupData &pd = *(PopupData *)popupStorage.storage;
            pd.first.AssignText(msg);
            *(unsigned char *)&pd.showInputBox = false;
            pd.locs28[0].SetStringId(0x4f76b);
            ((ECBase::ECString &)pd.slots[0]).Assign(L"GUI.DialogBoxClosed");
            gs->ShowPopup(&pd);
        }
        return false;
    }
    char *name = (char *)AS(AS(FUN_0041E250()->GetManager5())->vf28())->vf04();
    reinterpret_cast<Fesl::DomainPartition *>(FUN_0041E250()->vf54())->Format(buf);
    strncpy(host64, FUN_0041E260()->vf26(), 0x80);
    strncpy(name24, name, 0x40);
    void *pv;
    if (wname4.capacity() >= 8)
    {
        pv = *(void **)((char *)&wname4 + 4);
    }
    else
    {
        pv = (char *)&wname4 + 4;
    }
    ATL::CW2AEX<128> conv(static_cast<const wchar_t *>(pv));
    DirtySDK::LockerApiRef *h = DirtySDK::FUN_00A1D750(conv.m_psz, StaticLockerCallback, &lockerApi);
    lockerApi = h;
    unk8e4 = -1;
    DirtySDK::FUN_00A1D890(h, host64, name24);
    deleteQueue.Clear(false);
    directoryReceived = false;
    cleanupQueued = false;
    DirtySDK::FUN_00A1D8D0(lockerApi, name24, buf);
    return true;
}
