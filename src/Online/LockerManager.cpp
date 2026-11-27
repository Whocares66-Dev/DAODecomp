#include "LockerManager.h"
#include "ECBase/ECString.h"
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

class GUISystem {
public:
    virtual void vf00();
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
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUICommunityFeatures* MakeCommunityFeatures(int size);
};

extern CClientExoApp* g_clientExoApp;

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

struct DirectoryString {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    __forceinline DirectoryString() { value().ECString::ECString(); }
    __forceinline DirectoryString(const char* text) { value().ECString::ECString(text); }
    __forceinline ~DirectoryString() { value().~ECString(); }
};

struct DirectoryEntry {
    char unk0[0x80];
    char unk80[0x80];
    char unk100[0x40];
    char unk140[0x10];
    char unk150[0x14];
    char unk164[0x14];
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
};

class OnlineDownload {
public:
    void FUN_0041FE20();
};

void FUN_00A1D850(int p);

extern LockerManager* g_lockerManager;

extern int DAT_00AF0448;

extern int DAT_00AF0458;

extern LockerUploadRequest g_defaultLockerUploadRequest;

namespace std {
template<> ECBase::ECString& map<ECBase::ECString, ECBase::ECString>::operator[](const ECBase::ECString& key);
}


static __forceinline LockerUploadRequest& AtIndex(ECBase::ECDynArray<LockerUploadRequest>& arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return g_defaultLockerUploadRequest;
}

static __forceinline void SetInfoEntry(ECFileAccess::ImageTextInfo& info, const ECBase::ECString& key, LocString& val)
{
    ECBase::ECString& slot = info.entries[key];
    slot = *val.GetText();
}

// From src/Online/0x004916B0_LockerManager_DeleteFileById.cpp
// FUNCTION: 0x004916B0
void LockerManager::DeleteFileById(int id)
{
    if (unk20 != 0) {
        char* obj = (char*)FUN_00A1D9B0(unk20);
        if (obj != 0 && *(int*)(obj + 0x60) > 0) {
            for (int i = 0; i < *(int*)(obj + 0x60); ++i) {
                ECBase::ECString s((const char*)(obj + 0x1c0 + i * 0x194));
                if (((ECBase::ECString*)&s)->WideToLongSigned() == id) {
                    FUN_00A1DD60(unk20, i);
                    break;
                }
            }
        }
    }
}

// From src/Online/0x004917A0_LockerManager_UpdateDirectoryStats.cpp
// FUNCTION: 0x004917A0
void LockerManager::UpdateDirectoryStats(void* event)
{
    char* obj = (char*)FUN_00A1D9B0(*(int*)event);
    int i = 0;
    if (obj != 0) {
        unk2940 = *(int*)(obj + 0x60);
        unk293c = *(int*)(obj + 0x64);
        unk2934 = *(int*)(obj + 0x6c);
        unk2938 = *(int*)(obj + 0x68);
        if (*(int*)(obj + 0x60) > 0) {
            unk2944 = 0;
            unk294c = 0;
            unk2954 = 0;
            unk295c = 0;
            if (*(int*)(obj + 0x60) > 0) {
                char* text = obj + 0x1b0;
                do {
                    {
                        ECBase::ECString s(text);
                        switch (((ECBase::ECString*)&s)->WideToLongSigned()) {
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
                } while (i < *(int*)(obj + 0x60));
            }
        }
        CClientExoApp* app = g_clientExoApp;
        GUISystem* gs = (GUISystem *)(app->guiSystem);
        if (gs != 0) {
            GUI::GUICommunityFeatures* f = gs->MakeCommunityFeatures(0x38);
            if (f != 0) {
                f->UpdateAchievementText();
            }
        }
    }
}

// From src/Online/0x00491960_LockerManager_ReadChunk.cpp
// FUNCTION: 0x00491960
int LockerManager::ReadChunk(void* transfer, int count)
{
    char* t = (char*)transfer;
    *(int*)(t + 0x28cc) += count;
    int pos = *(int*)(t + 0x28cc);
    int n = 0x1000;
    int end = *(int*)(t + 0x28d0);
    if (!(pos + 0x1000 <= end)) {
        n = end - pos;
        if (n < 0) {
            return n;
        }
    }
    if (unk28fc == 0) {
        return n;
    }
    if (n == 0) {
        return 0;
    }
    memcpy(t + *(int*)(t + 0x28c8) * 0x1000 + 0x8c8, (char*)unk28fc + pos, n);
    return n;
}

// From src/Online/0x004919D0_LockerManager_WriteChunk.cpp
// FUNCTION: 0x004919D0
bool LockerManager::WriteChunk(void* transfer, int count)
{
    ECFileAccess::FileAccess* fa = fileAccess28f8;
    if (fa != 0 && fa->handle != (void*)-1) {
        char* t = (char*)transfer;
        unsigned int n = fa->Write(t + *(int*)(t + 0x28c8) * 0x1000 + 0x8c8, count, 1);
        if (n != (unsigned int)count) {
            Stub::NoOp(0, 0xaebeec);
            return false;
        }
        *(int*)(t + 0x28cc) += count;
        return true;
    }
    Stub::NoOp(0, 0xaebec0);
    return false;
}

// From src/Online/0x004923A0_LockerManager_GetDirectoryEntry.cpp
// FUNCTION: 0x004923A0
DirectoryEntry LockerManager::GetDirectoryEntry(ECBase::ECString* name)
{
    char* obj = (char*)FUN_00A1D9B0(unk20);
    if (obj != 0 && *(int*)(obj + 0x60) > 0) {
        char* entryPtr = obj + 0x70;
        for (int i = 0; i < *(int*)(obj + 0x60); ++i) {
            {
                DirectoryString s(entryPtr + 0x150);
                DirectoryString cmp;
                cmp.value().AssignUtf8(entryPtr);
                if (cmp.value().EqualsNoCase(name)) {
                    return *(DirectoryEntry*)(obj + 0x70 + i * 0x194);
                }
            }
            entryPtr += 0x194;
        }
    }

    DirectoryString empty("");
    DirectoryEntry result;
    result.unk178 = 0;
    result.unk180 = 0;
    result.unk17c = 0;
    result.unk184 = 0;
    result.unk188 = 0;
    strncpy(result.unk80, empty.value().ToNarrow().c_str(), 0x80);
    strncpy(result.unk164, empty.value().ToNarrow().c_str(), 0x14);
    strncpy(result.unk100, empty.value().ToNarrow().c_str(), 0x40);
    strncpy(result.unk150, empty.value().ToNarrow().c_str(), 0x14);
    strncpy(result.unk0, empty.value().ToNarrow().c_str(), 0x80);
    strncpy(result.unk140, empty.value().ToNarrow().c_str(), 0x10);
    return result;
}

// From src/Online/0x00495A50_LockerManager_Disconnect.cpp
// FUNCTION: 0x00495A50
void LockerManager::Disconnect()
{
    ClearQueues();
    if (unk20 != 0) {
        FUN_00A1D850(unk20);
        unk20 = 0;
    }
    if (download2924 != 0) {
        download2924->FUN_0041FE20();
    }
    if (download2928 != 0) {
        download2928->FUN_0041FE20();
    }
    ECFileAccess::FileAccess* fa = fileAccess28f8;
    unk0 = 0;
    if (fa != 0) {
        delete fa;
        fileAccess28f8 = 0;
    }
    if (unk28fc != 0) {
        ::operator delete((void*)unk28fc);
        unk28fc = 0;
    }
}

// FUNCTION: 0x00495BD0
void LockerManager::FinishUpload(void* locker, int result)
{
    if (unk28fc != 0) {
        ::operator delete((void*)unk28fc);
        unk28fc = 0;
    }

    ECBase::ECString path;
    int kind = 0;
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        if (list2904.InlineSize() != 0) {
            path = AtIndex(list2904, 0).name24 + AtIndex(list2904, 0).name8;
            kind = AtIndex(list2904, 0).unk60;
            list2904.RemoveAt(0);
        }
    }

    LockerManager* lm = (LockerManager*)locker;
    lm->unk28cc = 0;
    lm->unk28d0 = 0;
    lm->unk28d4 = 0;
    unk0 = 0;

    if (result != -1) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            GUI::GUICommunityFeatures* cf = (GUI::GUICommunityFeatures*)gui->Scene(0x38);
            if (cf != 0) {
                cf->ReadPendingScreenshot();
            } else {
                if (path.size() != 0 && kind >= 5 && kind <= 7) {
                    ECFileAccess::JPGFileAccess jpg(&path, (void*)DAT_00AF0448, (void*)DAT_00AF0458, (void*)2);
                    if (jpg.handle != (void*)-1) {
                        ECFileAccess::ImageTextInfo info(jpg.imageText);
                        SetInfoEntry(info, L"Status", LocString(0x5c000));
                        jpg.WriteExifIfAny(&info);
                    }
                }
            }
        }
    }
}

// From src/Online/0x00496F90_LockerManager_StaticLockerCallback.cpp
// FUNCTION: 0x00496F90
void __cdecl LockerManager::StaticLockerCallback(void* handle, int event, void* fileName, void* locker)
{
    g_lockerManager->LockerCallback(handle, event, fileName, locker);
}
