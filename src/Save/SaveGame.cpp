#include "SaveGame.h"
#include "Gff4/RootedFile.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Stub.h"
#include "CClientExoApp.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include <string.h>
#include <vector>
#include "Gff4/Template.h"
#include "CCPlayer.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

namespace ECFileAccess {
class Aliases
{
public:
    static Aliases* Get();
    ECBase::ECString* Find(const ECBase::ECString& name);
};
}


#define private public

#define protected public

#undef protected

#undef private

namespace EngineServices {
int __cdecl GetBuildVersion();
}


extern "C" __int64 __cdecl _time64(__int64* timer);

__forceinline void AddMetaField(Gff4::Template& t, unsigned id, unsigned k)
{
    t.AddField(id, k);
}

__forceinline void AddFieldInline(Gff4::Template& tmpl, unsigned int id, unsigned int value)
{
    tmpl.AddField(id, Gff4::FieldType(value));
}

namespace std {
template <> void vector<int*>::_Tidy() throw();
}


inline void AddStoryField(Gff4::Template& tmpl, unsigned int id, unsigned int value)
{
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*WordMethod)(unsigned int, Gff4::TypeWord);
    FieldMethod addField = &Gff4::Template::AddField;
    (tmpl.*reinterpret_cast<WordMethod>(addField))(id, Gff4::TypeWord(value));
}

__forceinline void Field(Gff4::Template& t, unsigned int id)
{
    t.AddField(id, Gff4::FieldType(0xe));
}

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}

template<> ECFileAccess::DirectoryEntry& std::list<ECFileAccess::DirectoryEntry>::front();

template<> void std::list<ECFileAccess::DirectoryEntry>::clear();

namespace ECFileAccess {
bool __cdecl FindFiles(const ECBase::ECString& path, const ECBase::ECString& pattern, ECBase::ECList<DirectoryEntry>& files, bool sort);
}


namespace EngineServices {
int GetBuildVersion();
}


class ScriptBackend {
public:
    static void __fastcall ForScript_SetCheatUsedFlag(SaveGame* save);
};

// FUNCTION: 0x00642BD0
bool SaveGame::IsFileValid()
{
    if (saveFile != 0) {
        return saveFile->IsRootBlockValid();
    }
    return true;
}

// From src/Save/0x00642BE0_SaveGame_PlayersFolder.cpp
// FUNCTION: 0x00642BE0
ECBase::ECString __cdecl SaveGame::PlayersFolder()
{
    return ECBase::ECString(*ECFileAccess::Aliases::Get()->Find(L"PLAYERS"));
}

// From src/Save/0x00642C70_SaveGame_SlotPrefix.cpp
// FUNCTION: 0x00642C70
void* __cdecl SaveGame::SlotPrefix(void* outString, int kind)
{
    volatile int tmp = 0;
    switch (kind) {
    case 0:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"Slot_");
        return outString;
    case 1:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"AutoSave_");
        return outString;
    case 2:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"QuickSave_");
        return outString;
    case 3:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"PostCampaign_");
        return outString;
    default:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"");
        return outString;
    }
}

// From src/Save/0x00642E50_SaveGame_SaveGame.cpp
// FUNCTION: 0x00642E50
SaveGame::~SaveGame()
{
    Gff4::RootedFile* f = saveFile;
    if (f != 0) {
        f->Gff4::RootedFile::~RootedFile();
        ::operator delete(f);
        saveFile = 0;
    }
    Gff4::RootedFile* m = metaFile;
    if (m != 0) {
        m->Gff4::RootedFile::~RootedFile();
        ::operator delete(m);
        metaFile = 0;
    }
    unsigned char* b = fileBuffer;
    if (b != 0) {
        ::operator delete(b);
        fileBuffer = 0;
    }
}

// From src/Save/0x00642EF0_SaveGame_GetCampaignStruct.cpp
// FUNCTION: 0x00642EF0
void SaveGame::GetCampaignStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef s = root.GetStructField(0x3e80);
            if (s.block != 0) {
                *(Gff4::BlockRef*)outHandle = s;
                return;
            }
        }
    }
    Gff4::BlockRef* out = (Gff4::BlockRef*)outHandle;
    out->block = 0;
    out->unk4 = 0;
    out->offset = 0;
}

// From src/Save/0x00642F60_SaveGame_GetPartyListStruct.cpp
// FUNCTION: 0x00642F60
void SaveGame::GetPartyListStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef party = root.GetStructField(0x3e83);
            if (party.block != 0) {
                *(Gff4::BlockRef*)outHandle = party;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

// From src/Save/0x00642FD0_SaveGame_GetPlayerCharStruct.cpp
// FUNCTION: 0x00642FD0
void SaveGame::GetPlayerCharStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef r = root.GetStructField(0x3e82);
            if (r.block != 0) {
                *(Gff4::BlockRef*)outHandle = r;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

// From src/Save/0x00643040_SaveGame_GetGameStateStruct.cpp
// FUNCTION: 0x00643040
void SaveGame::GetGameStateStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef r = saveFile->GetRootRef();
        if (r.block != 0) {
            Gff4::BlockRef s = r.GetStructField(0x3e85);
            if (s.block != 0) {
                *(Gff4::BlockRef*)outHandle = s;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

// From src/Save/0x006430B0_SaveGame_GetVersionStruct.cpp
// FUNCTION: 0x006430B0
void SaveGame::GetVersionStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef v = root.GetStructField(0x3e84);
            if (v.block != 0) {
                *(Gff4::BlockRef*)outHandle = v;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

// From src/Save/0x00643120_SaveGame_GetMetaRootStruct.cpp
// FUNCTION: 0x00643120
void SaveGame::GetMetaRootStruct(void* outHandle)
{
    if (metaFile != 0) {
        Gff4::BlockRef r = metaFile->GetRootRef();
        if (r.block != 0) {
            *(Gff4::BlockRef*)outHandle = r;
            return;
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

// From src/Save/0x006431B0_SaveGame_GetStorySoFarStruct.cpp
// FUNCTION: 0x006431B0
void SaveGame::GetStorySoFarStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef story = root.GetStructField(0x3e88);
            if (story.block != 0) {
                unsigned int* o = (unsigned int*)outHandle;
                o[0] = (unsigned int)story.block;
                o[1] = story.unk4;
                o[2] = story.offset;
                return;
            }
        }
    }
    unsigned int* o = (unsigned int*)outHandle;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
}

// From src/Save/0x006434F0_SaveGame_StampVersion.cpp
// FUNCTION: 0x006434F0
void SaveGame::StampVersion()
{
    int local_c[3];
    int local_10;
    unsigned char local_11;

    GetVersionStruct(local_c);
    if (local_c[0] != 0) {
        int v = EngineServices::GetBuildVersion();
        local_10 = ((int)(((Stub*)v)->GetDword_0x0()));
        ((Gff4::BlockRef*)local_c)->SetInt32(0x4182, &local_10);
        local_10 = 1;
        ((Gff4::BlockRef*)local_c)->SetInt32(0x4183, &local_10);
        bool bVar1 = ((Gff4::BlockRef*)local_c)->HasField(0x3e87);
        if (bVar1) {
            local_11 = 0;
            ((Gff4::BlockRef*)local_c)->SetUInt8(0x3e87, &local_11);
        }
    }
}

// FUNCTION: 0x00643570
void __fastcall ScriptBackend::ForScript_SetCheatUsedFlag(SaveGame* save)
{
    unsigned char flag;
    Gff4::BlockRef ref;
    save->GetVersionStruct(&ref);
    if (ref.block != 0) {
        int v = EngineServices::GetBuildVersion();
        ((Stub*)v)->GetDword_0x0();
        if (ref.HasField(0x3e87)) {
            flag = 1;
            ref.SetUInt8(0x3e87, &flag);
        }
    }
}

// From src/Scripting/0x00643BF0_SaveGame_ForScript_LogStoryEvent.cpp
// FUNCTION: 0x00643BF0
void SaveGame::ForScript_LogStoryEvent(unsigned int a, void* b)
{
    unsigned long long t;
    Gff4::BlockRef handle;
    GetStorySoFarStruct(&handle);
    if (handle.block != 0) {
        Gff4::BlockRef list;
        handle.GetStructListField(&list, 0x424a);
        if (list.block != 0) {
            Gff4::BlockRef stamp;
            list.AppendStructListElement(&stamp);
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, list.GetListCount() - 1);
            if (entry.block != 0) {
                stamp.block = 0;
                stamp.unk4 = 0;
                ((unsigned int*)&t)[0] = 0;
                _time64((__int64*)&stamp);
                CClientExoApp* app = g_clientExoApp;
                if (app != 0 && app->player != 0) {
                    *(unsigned int*)&t = app->player->ForScript_GetPlayTime();
                }
                entry.SetUInt32(0x424b, &a);
                entry.SetUInt32(0x424c, &t);
                t = *(unsigned long long*)&stamp;
                entry.SetUInt64(0x424d, &t);
                entry.SetStringById(0x424e, b);
            }
        }
    }
}

// From src/Save/0x00645510_SaveGame_IsSupportedVersion.cpp
// FUNCTION: 0x00645510
bool __stdcall SaveGame::IsSupportedVersion(void* data, unsigned int size)
{
    static unsigned char s_acceptOldBuilds;
    struct {
        unsigned int base, size;
    } imageStorage;
    Gff4::ImageView& image = reinterpret_cast<Gff4::ImageView&>(imageStorage);
    image.unk0 = (unsigned int)data;
    image.unk4 = size;
    Gff4::StructReader root;

    Gff4::TemplateView tv;
    int minVer = -1;
    bool result;

    image.GetRootStructReader(&root);
    if (root.dataPtr == 0)
        goto fail;
    {
        void* fld = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tv))->FindFieldById(0x3e84);
        Gff4::StructReader section = root.GetStructField(static_cast<Gff4::Field*>(fld));
        if (section.dataPtr == 0)
            goto fail;
        {
            data = (void*)minVer;
            void* f1 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x4182);
            minVer = section.ReadDword((unsigned int*)f1, (unsigned int*)&data);
            data = (void*)0xffffffff;
            void* f2 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x4183);
            int r2 = section.ReadDword((unsigned int*)f2, (unsigned int*)&data);
            *(unsigned char*)&data = 0;
            void* f3 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x3e87);
            section.ReadByte(f3, (unsigned char*)&data);
            if (r2 == -1)
                goto fail;
            goto success;
        fail:
            result = false;
            goto tail;
        success:
            result = r2 >= 0;
            goto tail;
        }
    }
tail:
    if (!s_acceptOldBuilds && minVer < 0x1ff7) {
        return false;
    }
    return result;
}

// FUNCTION: 0x00645E00
ECBase::ECString __cdecl SaveGame::FindSave(const ECBase::ECString& character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString folder = SlotFolder(character, slot, kind);
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, L"*.das", files, true);
    ECFileAccess::DirectoryEntry& entry = files.front();
    if (!entry.unk2C && entry.unk28 > 0) {
        result = folder + L"\\" + entry.name;
    }
    return result;
}

// From src/Save/0x00647710_SaveGame_BuildMetaTemplate.cpp
// FUNCTION: 0x00647710
unsigned char SaveGame::BuildMetaTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t(0);
    AddMetaField(t, 0x41a7, 0xe);
    AddMetaField(t, 0x41a0, 0xe);
    AddMetaField(t, 0x407f, 0xe);
    AddMetaField(t, 0x41a1, 5);
    AddMetaField(t, 0x41a2, 5);
    AddMetaField(t, 0x41a3, 5);
    AddMetaField(t, 0x41a4, 5);
    AddMetaField(t, 0x41a5, 5);
    AddMetaField(t, 0x41a6, 5);
    AddMetaField(t, 0x41a8, 0xe);
    AddMetaField(t, 0x41a9, 0xe);
    AddMetaField(t, 0x41aa, 0xe);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}

// From src/Save/0x00647990_SaveGame_BuildVersionTemplate.cpp
// FUNCTION: 0x00647990
unsigned int __stdcall SaveGame::BuildVersionTemplate(void* file)
{
    Gff4::Template tmpl(0x53524556);
    AddFieldInline(tmpl, 0x4182, 5U);
    AddFieldInline(tmpl, 0x4183, 5U);
    AddFieldInline(tmpl, 0x3e87, 0U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00647A60_SaveGame_BuildStoryEventTemplate.cpp
// FUNCTION: 0x00647A60
unsigned int __stdcall SaveGame::BuildStoryEventTemplate(void* file)
{
    Gff4::Template tmpl(0x45465353);
    AddStoryField(tmpl, 0x424b, 4);
    AddStoryField(tmpl, 0x424c, 4);
    AddStoryField(tmpl, 0x424d, 6);
    AddStoryField(tmpl, 0x424e, 0xe);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00647B40_SaveGame_BuildStoryLevelUpTemplate.cpp
// FUNCTION: 0x00647B40
unsigned int SaveGame::BuildStoryLevelUpTemplate(Gff4::RootedFile* file)
{
    Gff4::Template root(0x4c465353);
    AddFieldInline(root, 0x424b, 4);
    AddFieldInline(root, 0x424c, 4);
    AddFieldInline(root, 0x424d, 6);
    AddFieldInline(root, 0x4250, 0xe);
    AddFieldInline(root, 0x4251, 5);
    AddFieldInline(root, 0x4252, 5);
    AddFieldInline(root, 0x4253, 5);
    AddFieldInline(root, 0x4254, 5);
    AddFieldInline(root, 0x4255, 5);
    AddFieldInline(root, 0x4256, 5);
    AddFieldInline(root, 0x4257, 5);
    AddFieldInline(root, 0x4258, 0x80000004);
    AddFieldInline(root, 0x4259, 0x80000004);
    AddFieldInline(root, 0x425a, 0x80000004);

    Gff4::Template a(0x41465353);
    AddFieldInline(a, 0x425c, 5);
    AddFieldInline(a, 0x425d, 5);
    AddFieldInline(root, 0x425b, file->AddTemplate(&a) | 0xc0000000);

    Gff4::Template b(0x50514553);
    AddFieldInline(b, 0x425f, 4);
    AddFieldInline(b, 0x4260, 0xe);
    AddFieldInline(b, 0x4261, 5);

    Gff4::Template c(0x49465353);
    AddFieldInline(c, 0x4262, 4);
    AddFieldInline(c, 0x4263, 4);
    AddFieldInline(b, 0x4264, file->AddTemplate(&c) | 0xc0000000);
    AddFieldInline(root, 0x425e, file->AddTemplate(&b) | 0xc0000000);
    return file->AddTemplate(&root);
}

// From src/Save/0x00647ED0_SaveGame_BuildAddInTemplate.cpp
// FUNCTION: 0x00647ED0
unsigned int __stdcall SaveGame::BuildAddInTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t(0x4e494441);
    Field(t, 0x4024);
    Field(t, 0x4025);
    Field(t, 0x4026);
    Field(t, 0x4027);
    Field(t, 0x4028);
    Field(t, 0x4029);
    Field(t, 0x402a);
    Field(t, 0x402b);
    Field(t, 0x402c);
    Field(t, 0x402d);
    Field(t, 0x402e);
    return file->AddTemplate(&t);
}

// From src/Save/0x006488A0_SaveGame_ParseData.cpp
// FUNCTION: 0x006488A0
bool SaveGame::ParseData()
{
    Gff4::RootedFile* old = saveFile;
    if (old != 0) {
        delete old;
        saveFile = 0;
    }
    Gff4::RootedFile* file = new Gff4::RootedFile();
    saveFile = file;
    bool ok = file->Load(fileBuffer, unkC);
    if (ok) {
        ok = IsFileValid();
        if (!ok) {
            if (saveFile != 0) {
                delete saveFile;
                saveFile = 0;
            }
        } else {
            ok = PrepareTemplates();
            if (ok) {
                if (fileBuffer != 0) {
                    delete fileBuffer;
                    fileBuffer = 0;
                }
                unkC = 0;
                return ok;
            }
        }
    }
    if (saveFile != 0) {
        delete saveFile;
        saveFile = 0;
    }
    return ok;
}
