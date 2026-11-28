#include "LockerManager.h"
#include "DirectoryEntry.h"
#include "LockerEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECMemory/ECMemory.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "DirtySDK/LockerApi.h"
#include "GUI/DragonAgeGUISystem.h"
#include "PopupData.h"
#include "GUI/GUICommunityFeatures.h"
#include "CClientExoApp.h"
#include "ECFileAccess/FileAccess.h"
#include "Stub.h"
#include <string.h>
#include "IGUISystem.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "Multithreading/ScopedLock.h"
#include "LocString.h"

int FUN_00A1D9B0(int v);

void FUN_00A1DD60(int a, int b);

class OnlineDownload
{
  public:
    char pad0[0x40];
    OnlineDownload();
    void FUN_0041FE20();
    void FUN_004244C0();
};

void FUN_00A1D850(int p);

extern LockerManager *g_lockerManager;

extern int DAT_00AF0448;

extern unsigned int DAT_00AF0440;
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0450;
extern unsigned int DAT_00AF0454;
extern unsigned int DAT_00AF0458;

int FUN_00A1DF70(int v);

extern LockerUploadRequest g_defaultLockerUploadRequest;

template <> ECBase::ECString &std::map<ECBase::ECString, ECBase::ECString>::operator[](const ECBase::ECString &key);

static __forceinline LockerUploadRequest &AtIndex(ECBase::ECDynArray<LockerUploadRequest> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return g_defaultLockerUploadRequest;
}

static __forceinline void SetInfoEntry(ECFileAccess::ImageTextInfo &info, const ECBase::ECString &key, LocString &val)
{
    ECBase::ECString &slot = info.entries[key];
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

template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> void std::vector<LockerUploadRequest>::push_back(const LockerUploadRequest &);
template <> void *ECBase::ECDynArray<LockerUploadRequest>::At(unsigned int) throw();
template <> void *ECBase::ECDynArray<LockerDownloadRequest>::At(unsigned int);

// FUNCTION: 0x004916B0
void LockerManager::DeleteFileById(int id)
{
    if (unk20 != 0)
    {
        char *obj = (char *)FUN_00A1D9B0(unk20);
        if (obj != 0 && *(int *)(obj + 0x60) > 0)
        {
            for (int i = 0; i < *(int *)(obj + 0x60); ++i)
            {
                ECBase::ECString s((const char *)(obj + 0x1c0 + i * 0x194));
                if (s.WideToLongSigned() == id)
                {
                    FUN_00A1DD60(unk20, i);
                    break;
                }
            }
        }
    }
}

// FUNCTION: 0x004917A0
void LockerManager::UpdateDirectoryStats(void *event)
{
    char *obj = (char *)FUN_00A1D9B0(*(int *)event);
    int i = 0;
    if (obj != 0)
    {
        unk2940 = *(int *)(obj + 0x60);
        unk293c = *(int *)(obj + 0x64);
        unk2934 = *(int *)(obj + 0x6c);
        unk2938 = *(int *)(obj + 0x68);
        if (*(int *)(obj + 0x60) > 0)
        {
            unk2944 = 0;
            unk294c = 0;
            unk2954 = 0;
            unk295c = 0;
            if (*(int *)(obj + 0x60) > 0)
            {
                char *text = obj + 0x1b0;
                do
                {
                    {
                        ECBase::ECString s(text);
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
                    text += 0x194;
                } while (i < *(int *)(obj + 0x60));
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
    if (unk28fc == 0)
    {
        return n;
    }
    if (n == 0)
    {
        return 0;
    }
    memcpy(t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8, (char *)unk28fc + pos, n);
    return n;
}

// FUNCTION: 0x004919D0
bool LockerManager::WriteChunk(void *transfer, int count)
{
    ECFileAccess::FileAccess *fa = fileAccess28f8;
    if (fa != 0 && fa->handle != (void *)-1)
    {
        char *t = (char *)transfer;
        unsigned int n = fa->Write(t + *(int *)(t + 0x28c8) * 0x1000 + 0x8c8, count, 1);
        if (n != (unsigned int)count)
        {
            Stub::NoOp(0, "WriteChunk FAILED! Failed to write data.\n");
            return false;
        }
        *(int *)(t + 0x28cc) += count;
        return true;
    }
    Stub::NoOp(0, "WriteChunk FAILED! Invalid file handle.\n");
    return false;
}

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
                float v = (float)*(int *)((char *)transfer + 0x28cc) / (float)*(int *)((char *)transfer + 0x28d0);
                obj->attr144.Set(v);
            }
        }
    }
}

#pragma strict_gs_check(push, on)
// FUNCTION: 0x004923A0
DirectoryEntry LockerManager::GetDirectoryEntry(ECBase::ECString *name)
{
    char *obj = (char *)FUN_00A1D9B0(unk20);
    if (obj != 0 && *(int *)(obj + 0x60) > 0)
    {
        char *entryPtr = obj + 0x70;
        for (int i = 0; i < *(int *)(obj + 0x60); ++i)
        {
            {
                ECBase::ECString s(entryPtr + 0x150);
                ECBase::ECString cmp;
                cmp.AssignUtf8(entryPtr);
                if (cmp.EqualsNoCase(name))
                {
                    return *(DirectoryEntry *)(obj + 0x70 + i * 0x194);
                }
            }
            entryPtr += 0x194;
        }
    }

    ECBase::ECString empty("");
    DirectoryEntry result;
    result.unk178 = 0;
    result.unk180 = 0;
    result.unk17c = 0;
    result.unk184 = 0;
    result.unk188 = 0;
    strncpy(result.unk80, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.unk164, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.unk100, empty.ToNarrow().c_str(), 0x40);
    strncpy(result.unk150, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.unk0, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.unk140, empty.ToNarrow().c_str(), 0x10);
    return result;
}

#pragma strict_gs_check(pop)

template <> void ECBase::ECDynArray<unsigned int>::RemoveAt(unsigned int) throw();

static __forceinline const unsigned int *FirstDeleteId(ECBase::ECDynArray<unsigned int> &requests)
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
    return reinterpret_cast<const unsigned int *>(&ECBase::ECDynArray<int>::s_default);
}

// FUNCTION: 0x00492700
bool LockerManager::StartNextDelete()
{
    int id;
    {
        Multithreading::ScopedLock lock(&mutex2984, true);
        if (list29a4.empty())
        {
            unk0 = 0;
            return false;
        }
        id = *FirstDeleteId(list29a4);
        list29a4.RemoveAt(0);
    }
    if (id != 0 && flag29b4)
    {
        unk0 = 5;
        DeleteFileById(id);
        return true;
    }
    return false;
}

// FUNCTION: 0x00493280
bool LockerManager::StartDownload()
{
    if ((unsigned int)++unk2930 < (unsigned int)unk292c)
    {
        return false;
    }
    unk2930 = 0;
    if (list2914.InlineSize() == 0)
    {
        unk0 = 0;
        return false;
    }

    LockerDownloadRequest request(*static_cast<LockerDownloadRequest *>(list2914.At(0)));
    char *directory =
        static_cast<char *>(DirtySDK::LockerApiGetDirectory(reinterpret_cast<DirtySDK::LockerApiRef *>(unk20)));
    if (directory == 0)
    {
        Stub::NoOp(0, "StartDownload() failed! No Directory");
        return false;
    }
    if (request.state >= *reinterpret_cast<int *>(directory + 0x60))
    {
        list2914.RemoveAt(0);
        unk0 = 0;
        return false;
    }

    ECBase::ECString first(request.first);
    ECBase::ECString second(request.second);
    int type = request.unk3C;
    ECBase::ECString extension = ECFileAccess::Aliases::Get()->GetExtensionForType(&type);
    ECBase::ECString path = second + "\\" + first + L"." + extension;
    unsigned int disposition = DAT_00AF0450;
    if (request.flag44)
    {
        disposition = DAT_00AF0454;
    }

    fileAccess28f8 =
        new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(path), DAT_00AF0440, disposition, 2);
    if (fileAccess28f8 == 0 || fileAccess28f8->handle == (void *)-1)
    {
        ECBase::ECString error(*LocString(0x5b699).GetText());
        Stub::NoOp(0, error.ToNarrow().c_str());
        if (fileAccess28f8 != 0)
        {
            delete fileAccess28f8;
            fileAccess28f8 = 0;
        }
        list2914.RemoveAt(0);
        unk0 = 0;
        return false;
    }

    unk0 = 3;
    unk28f0 = *reinterpret_cast<int *>(directory + request.state * 0x194 + 0x1ec);
    unk28f4 = GetTickCount();
    DirtySDK::LockerApiStartDownload(reinterpret_cast<DirtySDK::LockerApiRef *>(unk20), request.state);
    ECBase::ECString message, name;
    name.AssignUtf8(directory + request.state * 0x194 + 0x70);
    ECBase::ECString::Format(&message, L"Downloading file: %s : %d/%d", name.c_str(), unk28ec, unk28f0);
    Stub::NoOp(0, message.ToNarrow().c_str());
    return true;
}

// FUNCTION: 0x00493850
void LockerManager::FinishDownload(void *locker, int result)
{
    if (fileAccess28f8 != 0)
    {
        delete fileAccess28f8;
        fileAccess28f8 = 0;
    }
    list2914.RemoveAt(0);
    LockerManager *lm = static_cast<LockerManager *>(locker);
    lm->unk28cc = 0;
    lm->unk28d0 = 0;
    lm->unk28d4 = 0;
    unk0 = 0;
}

static __forceinline LockerUploadRequest &FirstUpload(ECBase::ECDynArray<LockerUploadRequest> &requests)
{
    if (requests.InlineSize() != 0)
    {
        return requests.CheckedAt(0);
    }
    return g_defaultLockerUploadRequest;
}

// FUNCTION: 0x00494230
void LockerManager::ClearQueues()
{
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        while (list2904.InlineSize())
        {
            if (FirstUpload(list2904).unk0)
            {
                ECMemory::Free((void *)FirstUpload(list2904).unk0);
                FirstUpload(list2904).unk0 = 0;
            }
            list2904.RemoveAt(0);
        }
    }
    {
        Multithreading::ScopedLock lock(&mutex2984, true);
        list29a4.Clear(true);
    }
    while (list2914.size())
        list2914.RemoveAt(0);
}

static __forceinline LockerUploadRequest &QueuedUploadAt(ECBase::ECDynArray<LockerUploadRequest> &requests,
                                                         unsigned int i)
{
    if (i < requests.InlineSize())
    {
        _ReadWriteBarrier();
        return requests.RawFirst()[i];
    }
    return g_defaultLockerUploadRequest;
}

// FUNCTION: 0x00494400
bool LockerManager::QueueUpload(LockerUploadRequest req)
{
    unsigned count = 0;
    if (EclipseGame::Get() != 0 && ((Stub *)EclipseGame::Get())->GetByte_0x270())
        return true;

    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        for (unsigned i = 0; i < list2904.InlineSize(); ++i)
        {
            if (QueuedUploadAt(list2904, i).name8 == req.name8)
                return false;
        }
    }

    {
        Multithreading::ScopedLock lock2(&mutex2964, true);
        count = list2904.InlineSize();
    }

    if (count >= (unsigned)unk2900)
    {
        if (req.unk0 != 0)
        {
            ::operator delete((void *)req.unk0);
            req.unk0 = 0;
        }
        req.unk4 = 0;
    }

    {
        Multithreading::ScopedLock lock3(&mutex2964, true);
        list2904.push_back(req);
    }

    return true;
}

// FUNCTION: 0x004945C0
bool LockerManager::StartUpload()
{
    if ((unsigned int)++unk2930 < (unsigned int)unk292c)
    {
        return false;
    }
    unk2930 = 0;

    LockerUploadRequest req;
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        if (list2904.InlineSize() == 0)
        {
            unk0 = 0;
            return false;
        }
        req = *(LockerUploadRequest *)list2904.At(0);
    }

    if (unk0 != 0 || !flag29b4 || fileAccess28f8 != 0)
    {
        return false;
    }

    if (unk20 == 0)
    {
        if (req.unk66 == 0)
        {
            GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                ECBase::ECString msg(*LocString(0x5fe91).GetText());
                PopupData popup;
                popup.first.AssignText(msg);
                *(unsigned char *)&popup.pad138 = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&popup);
            }
        }
        {
            Multithreading::ScopedLock lock(&mutex2964, true);
            list2904.RemoveAt(0);
        }
        unk0 = 0;
        return false;
    }

    unk0 = 4;
    if (unk28fc != 0)
    {
        ::operator delete((void *)unk28fc);
        unk28fc = 0;
    }

    ECBase::ECString game(L"Dragonage: Origins");
    ECBase::ECString fileName(req.name8);
    ECBase::ECString dirPath(req.name24);
    ECBase::ECString category((long)req.unk60, (const wchar_t *)0);
    ECBase::ECString ext;
    int overwrite = req.unk64;
    unk28ec = 0;
    unk28f4 = 0;
    unk28e8 = 0;

    DirectoryEntry entry;
    strncpy(entry.unk100, game.ToNarrow().c_str(), 0x40);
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
        ECBase::ECString existingId(existing.unk150);
        if (existingId.size() != 0)
        {
            strncpy(entry.unk150, existing.unk150, 0x14);
            strncpy(entry.unk100, existing.unk100, 0x40);
            strncpy(entry.unk140, existing.unk140, 0x10);
            entry.unk178 = existing.unk178;
            entry.unk184 = existing.unk184;
            entry.unk188 = existing.unk188;
        }
        else
        {
            overwrite = 0;
        }
    }
    if (overwrite == 0)
    {
        memset(entry.unk150, 0, 0x14);
        entry.unk184 = 7;
    }

    if (req.unk5C == -1)
    {
        int dot = (int)fileName.find_last_of(L".", (unsigned int)-1);
        if (dot >= 0)
        {
            ext = fileName.Right(fileName.size() - dot - 1);
        }
    }
    else
    {
        int typeCopy = req.unk5C;
        ext = ECFileAccess::Aliases::Get()->GetExtensionForType(&typeCopy);
    }

    strncpy(entry.unk0, fileName.ToNarrow().c_str(), 0x80);
    strncpy(entry.unk80, req.name40.ToNarrow().c_str(), 0x80);
    strncpy(entry.unk140, category.ToNarrow().c_str(), 0x10);

    entry.unk178 = req.unk65 != 0 ? 0x10001 : 0x10002;

    if (req.unk0 != 0 && req.unk4 > 0)
    {
        unk28f0 = req.unk4;
        entry.unk17c = req.unk4;
        unk28fc = req.unk0;
        entry.unk180 = req.unk4 + 100;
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

        fileAccess28f8 =
            new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(fullPath), DAT_00AF0444, DAT_00AF0458, 2);
        if (fileAccess28f8 != 0 && fileAccess28f8->handle != (void *)-1 && fileAccess28f8->Size() > 0)
        {
            unsigned int sz = fileAccess28f8->Size();
            unk28f0 = sz;
            entry.unk17c = sz;
            entry.unk180 = sz + 100;
            unk28fc = (int)::operator new(fileAccess28f8->Size());
            if (fileAccess28f8->Read((void *)unk28fc, fileAccess28f8->Size(), 1) != fileAccess28f8->Size())
            {
                if (req.unk66 == 0)
                {
                    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
                    if (gui != 0)
                    {
                        ECBase::ECString msg(*LocString(0x5fe92).GetText());
                        PopupData popup;
                        popup.first.AssignText(msg);
                        *(unsigned char *)&popup.pad138 = 0;
                        popup.locs28[0].SetStringId(0x4f76b);
                        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                        gui->ShowPopup(&popup);
                    }
                }
                if (unk28fc != 0)
                {
                    ::operator delete((void *)unk28fc);
                    unk28fc = 0;
                }
                if (fileAccess28f8 != 0)
                {
                    delete fileAccess28f8;
                    fileAccess28f8 = 0;
                }
                {
                    Multithreading::ScopedLock lock(&mutex2964, true);
                    list2904.RemoveAt(0);
                }
                unk0 = 0;
                return false;
            }
            if (fileAccess28f8 != 0)
            {
                delete fileAccess28f8;
                fileAccess28f8 = 0;
            }
        }
        else
        {
            if (req.unk66 == 0)
            {
                GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
                if (gui != 0)
                {
                    ECBase::ECString msg(*LocString(0x5fe93).GetText());
                    PopupData popup;
                    popup.first.AssignText(msg);
                    *(unsigned char *)&popup.pad138 = 0;
                    popup.locs28[0].SetStringId(0x4f76b);
                    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                    gui->ShowPopup(&popup);
                }
            }
            if (unk28fc != 0)
            {
                ::operator delete((void *)unk28fc);
                unk28fc = 0;
            }
            if (fileAccess28f8 != 0)
            {
                delete fileAccess28f8;
                fileAccess28f8 = 0;
            }
            ClearQueues();
            unk0 = 0;
            return false;
        }
    }

    ReadChunk(&unk20, 0);
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICommunityFeatures *cf = (GUI::GUICommunityFeatures *)gui->Scene(0x38);
        if (cf != 0)
        {
            cf->field178 = req.name8;
        }
    }
    unk28f4 = GetTickCount();
    DirtySDK::LockerApiStartUpload((DirtySDK::LockerApiRef *)unk20, &entry, (int)pad_0024, overwrite, 0);
    return true;
}

static __forceinline int DirectoryCount(const char *directory)
{
    return *reinterpret_cast<const int *>(directory + 0x60);
}

static __forceinline LockerEntry *DirectoryEntries(char *directory)
{
    return reinterpret_cast<LockerEntry *>(directory + 0x70);
}

// FUNCTION: 0x004954D0
int LockerManager::QueueCleanup(LockerRef *locker)
{
    DirtySDK::LockerApiRef **api = reinterpret_cast<DirtySDK::LockerApiRef **>(locker);
    char *directory = api != 0 && *api != 0 ? static_cast<char *>(DirtySDK::LockerApiGetDirectory(*api)) : 0;
    struct
    {
        int index;
        LockerEntry *entry;
        ECBase::ECDynArray<unsigned int> *list;
        Multithreading::Mutex *mutex;
    } state;
    int result = 0;
    state.mutex = &mutex2984;
    {
        Multithreading::ScopedLock lock(state.mutex, true);
        state.list = &list29a4;
        state.list->Clear(result);
    }
    if (directory != 0 && flag29b4 == true)
    {
        ECBase::ECString message;
        ECBase::ECString name;
        ECBase::ECString other;
        DirtySDK::LockerApiSortDirectory(*api, 4, -1);
        ECBase::ECString directoryName;
        directoryName.AssignUtf8(directory);
        ECBase::ECString::Format(&message, L"QueueLockerCleanup running on the locker for \"%s\"...",
                                 directoryName.c_str());
        Stub::NoOp(0, message.ToNarrow().c_str());
        state.index = 0;
        if (state.index < DirectoryCount(directory))
        {
            state.entry = DirectoryEntries(directory);
            do
            {
                if (state.entry->status == 0)
                {
                    name.AssignUtf8(reinterpret_cast<const char *>(state.entry));
                    for (int j = 0; j < DirectoryCount(directory); ++j)
                    {
                        if (j != state.index)
                        {
                            other.AssignUtf8(reinterpret_cast<const char *>(&DirectoryEntries(directory)[j]));
                            if (name == other)
                            {
                                ECBase::ECString id(DirectoryEntries(directory)[j].id);
                                unsigned int value = id.WideToLongSigned();
                                if (!state.list->VectorContains(value))
                                {
                                    Multithreading::ScopedLock lock(state.mutex, true);
                                    ECBase::ECString currentId(state.entry->id);
                                    unsigned int n = currentId.WideToLongSigned();
                                    value = n;
                                    state.list->push_back(value);
                                    ECBase::ECString::Format(&message,
                                                             L"QueueLockerCleanup:  file %d: \"%s\" to be removed...",
                                                             n, other.c_str());
                                    Stub::NoOp(0, message.ToNarrow().c_str());
                                    break;
                                }
                            }
                        }
                    }
                }
                ++state.index;
                ++state.entry;
            } while (state.index < DirectoryCount(directory));
        }
        {
            Multithreading::ScopedLock lock(state.mutex, true);
            result = state.list->InlineSize();
        }
        ECBase::ECString::Format(&message, L"QueueLockerCleanup:  %d duplicate files to be removed from locker",
                                 result);
        Stub::NoOp(0, message.ToNarrow().c_str());
    }
    else
    {
        Stub::NoOp(0, "QueueLockerCleanup:  no directory available");
    }
    return result;
}

// FUNCTION: 0x00495A50
void LockerManager::Disconnect()
{
    ClearQueues();
    if (unk20 != 0)
    {
        FUN_00A1D850(unk20);
        unk20 = 0;
    }
    if (download2924 != 0)
    {
        download2924->FUN_0041FE20();
    }
    if (download2928 != 0)
    {
        download2928->FUN_0041FE20();
    }
    ECFileAccess::FileAccess *fa = fileAccess28f8;
    unk0 = 0;
    if (fa != 0)
    {
        delete fa;
        fileAccess28f8 = 0;
    }
    if (unk28fc != 0)
    {
        ::operator delete((void *)unk28fc);
        unk28fc = 0;
    }
}

// FUNCTION: 0x00495AD0
void LockerManager::Update()
{
    if (unk0 == 0 && unk20 != 0)
    {
        if (FUN_00A1DF70(unk20) != 0)
        {
            unsigned int n;
            {
                Multithreading::ScopedLock lock(&mutex2964, true);
                n = list2904.InlineSize();
            }
            if (n > 0)
            {
                StartUpload();
                return;
            }
            if (list2914.RawFirst() != 0 && list2914.RawLast() - list2914.RawFirst() != 0)
            {
                StartDownload();
                return;
            }
            {
                Multithreading::ScopedLock lock(&mutex2984, true);
                n = list29a4.InlineSize();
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
    if (unk28fc != 0)
    {
        ::operator delete((void *)unk28fc);
        unk28fc = 0;
    }

    ECBase::ECString path;
    int kind = 0;
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        if (list2904.InlineSize() != 0)
        {
            path = AtIndex(list2904, 0).name24 + AtIndex(list2904, 0).name8;
            kind = AtIndex(list2904, 0).unk60;
            list2904.RemoveAt(0);
        }
    }

    LockerManager *lm = (LockerManager *)locker;
    lm->unk28cc = 0;
    lm->unk28d0 = 0;
    lm->unk28d4 = 0;
    unk0 = 0;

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
void LockerManager::LockerCallback(void *handle, int event, void *fileName, void *locker)
{
    char *t = (char *)locker;
    ECBase::ECString text;
    ECBase::ECString message;
    ECBase::ECString::Format(&message, L"LockerCallback: Called with eEvent = %d", event);
    Stub::NoOp(0, message.ToNarrow().c_str());

    switch (event)
    {
    case -1: {
        int error = DirtySDK::LockerApiGetError((DirtySDK::LockerApiRef *)handle);
        bool clearQueues = false;
        switch (error)
        {
        case 0:
            text = *LocString(0x5b69a).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 1:
            text = *LocString(0x5b69a).GetText();
            text = *LocString(0x5b69b).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 2:
            text = *LocString(0x5b69c).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 3:
            text = *LocString(0x5b6a1).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            break;
        case 4:
            text = *LocString(0x5b69e).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 5:
            text = *LocString(0x5b69d).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 6:
            text = *LocString(0x5b6a0).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            break;
        case 7:
            text = *LocString(0x5b6a2).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            break;
        case 8:
            text = *LocString(0x5b6a3).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            break;
        case 9:
            text = *LocString(0x5b6a4).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            break;
        case 100:
            text = *LocString(0x5b6a5).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        case 101:
            text = *LocString(0x5b6a6).GetText();
            Stub::NoOp(0, text.ToNarrow().c_str());
            clearQueues = true;
            break;
        }

        bool show = true;
        {
            Multithreading::ScopedLock lock(&mutex2964, true);
            if (unk0 == 4)
            {
                if (list2904.size() > 0 && ((LockerUploadRequest *)list2904.At(0))->unk66 != 0)
                {
                    show = false;
                }
            }
        }
        if (unk0 == 5)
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
                *(unsigned char *)&popup.pad138 = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&popup);
            }
        }
        if (unk0 == 4)
        {
            if (clearQueues)
            {
                ClearQueues();
            }
            FinishUpload(locker, -1);
            unk0 = 0;
        }
        else
        {
            if (unk0 == 3)
            {
                FinishDownload(locker, -1);
            }
            unk0 = 0;
        }
        break;
    }
    case 0:
        Stub::NoOp(0, "_LockerCallback: NULL Event.");
        break;
    case 1:
        Stub::NoOp(0, "_LockerCallback: Directory Update Event.");
        UpdateDirectoryStats(locker);
        flag29b4 = true;
        if (!flag29b5)
        {
            flag29b5 = true;
            QueueCleanup((LockerRef *)locker);
        }
        if (unk0 == 4)
        {
            FinishUpload(locker, 1);
        }
        else if (unk0 == 5)
        {
            unk0 = 0;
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
                Stub::NoOp(0, progress.ToNarrow().c_str());
                Stub::NoOp(0, "locker: Last file chunk copied for upload.\n");
                ShowTransferProgress(locker, (int)fileName, 1);
            }
            else if (result < 0)
            {
                ECBase::ECString name;
                name.AssignUtf8((const char *)fileName);
                ECBase::ECString progress;
                ECBase::ECString::Format(&progress, L"Uploading File %s : %d/%d", name.c_str(), *(int *)(t + 0x28cc),
                                         *(int *)(t + 0x28d0));
                Stub::NoOp(0, progress.ToNarrow().c_str());
                Stub::NoOp(0, "locker: operation terminated due to memory read error.\n");
                bool show = true;
                {
                    Multithreading::ScopedLock lock(&mutex2964, true);
                    if (list2904.size() > 0 && ((LockerUploadRequest *)list2904.At(0))->unk66 != 0)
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
                        *(unsigned char *)&popup.pad138 = 0;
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
                Stub::NoOp(0, progress.ToNarrow().c_str());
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
                Stub::NoOp(0, progress.ToNarrow().c_str());
                if (*(int *)(t + 0x28cc) == *(int *)(t + 0x28d0))
                {
                    Stub::NoOp(0, "locker: Last file chunk copied for download.\n");
                }
                ShowTransferProgress(locker, (int)fileName, 0);
            }
            *(int *)(t + 0x28c8) = *(int *)(t + 0x28c8) == 0;
        }
        break;
    }
    case 4:
        Stub::NoOp(0, "_LockerCallback: Data transfer operation is complete.");
        if (unk0 == 3)
        {
            FinishDownload(locker, 3);
        }
        break;
    }
}

// FUNCTION: 0x00496F90
void __cdecl LockerManager::StaticLockerCallback(void *handle, int event, void *fileName, void *locker)
{
    g_lockerManager->LockerCallback(handle, event, fileName, locker);
}

// From src/Online/0x004940A0_LockerManager_LockerManager.cpp
LockerManager *g_lockerManager;

// FUNCTION: 0x004940A0
LockerManager::LockerManager()
    : list2904(0), list2914(0), unk2934(-1), unk2938(-1), unk293c(-1), unk2940(-1), unk2944(-1), unk2948(0x15e),
      unk294c(-1), unk2950(10), unk2954(-1), unk2958(10), unk295c(-1), unk2960(100), mutex2964(true, 0),
      mutex2984(true, 0), list29a4(0)
{
    download2924 = new OnlineDownload();
    download2928 = new OnlineDownload();
    unk20 = 0;
    fileAccess28f8 = 0;
    unk28fc = 0;
    unk2900 = 2;
    g_lockerManager = this;
    unk292c = 0;
    unk2930 = 0;
    unk0 = 0;
    flag29b4 = false;
    flag29b5 = false;
}

// From src/Online/0x00496FB0_LockerManager_LockerManager.cpp
// FUNCTION: 0x00496FB0
LockerManager::~LockerManager()
{
    Disconnect();
    OnlineDownload *p = download2924;
    if (p != 0)
    {
        p->FUN_004244C0();
        ::operator delete(p);
        download2924 = 0;
    }
    p = download2928;
    if (p != 0)
    {
        p->FUN_004244C0();
        ::operator delete(p);
        download2928 = 0;
    }
}
