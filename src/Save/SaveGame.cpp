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

#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"
#include "CCObject.h"
#include "CCParty.h"
#include "CCArea.h"
#include "WorldDatabase.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CAIEvent.h"
#include "CCTrigger.h"
#include "CCTriggerTrap.h"
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioReverb.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerAudioMusicVolume.h"
#ifdef CreateMetaFile
#undef CreateMetaFile
#endif

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
}

extern ECBase::ECString g_emptyString;
extern unsigned int g_scriptVarTemplateSVI1;
extern unsigned int g_scriptVarTemplateSVF1;
extern unsigned int g_scriptVarTemplateSVS1;
extern unsigned int g_scriptVarTemplateSVO1;
extern unsigned int g_scriptVarTemplateSVR1;

// the cursor of ECList::front is built by a call (0x005389F0)
template<> std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();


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



// FUNCTION: 0x00642BA0
SaveGame::SaveGame()
    : unk0(0), unk4(0), fileBuffer(0), unkC(0), saveFile(0), metaFile(0)
{
}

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
    return ECBase::ECString(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"PLAYERS")));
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
Gff4::BlockRef* SaveGame::GetVersionStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef v = root.GetStructField(0x3e84);
            if (v.block != 0) {
                *(Gff4::BlockRef*)outHandle = v;
                return (Gff4::BlockRef*)outHandle;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
    return (Gff4::BlockRef*)outHandle;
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

static __forceinline const Gff4::BlockRef& AsBlockRef(const Gff4::Handle& handle)
{
    return reinterpret_cast<const Gff4::BlockRef&>(handle);
}

// FUNCTION: 0x00643420
Gff4::BlockRef SaveGame::GetPlayerCharCharStruct()
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef r = root.GetStructField(0x3e82);
            if (r.block != 0) {
                Gff4::Handle ref = r.GetReferenceField(0x3f50);
                Gff4::BlockRef h;
                if (ref.block != 0) {
                    if (reinterpret_cast<Gff4::BlockRef&>(ref).IsReferenceNull()) {
                        goto fail;
                    }
                    h = AsBlockRef(reinterpret_cast<Gff4::BlockRef&>(ref).ResolveReference());
                } else {
                    h = r.GetStructField(0x3f50);
                }
                if (h.block == 0) {
                    goto fail;
                }
                return h;
            }
        }
    }
fail:
    return Gff4::BlockRef(0, 0, Gff4::TypeWord(0));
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
void __fastcall SaveGame::ForScript_SetCheatUsedFlag(SaveGame* save)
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

// FUNCTION: 0x00643DD0
ECBase::ECString __cdecl SaveGame::SlotFolder(const ECBase::ECString& character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString::Format(&result, L"%ls%ls\\Saves\\%ls%d",
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"PLAYERS")).c_str(), character.c_str(), SlotPrefix(kind).c_str(), slot);
    return result;
}

// FUNCTION: 0x006453E0
void* SaveGame::GetCampaignResource(void* outString)
{
    Gff4::ImageView image;
    image.unk0 = 0;
    _ReadWriteBarrier();
    image.unk4 = unkC;
    image.unk0 = reinterpret_cast<unsigned int>(fileBuffer);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    if (root.dataPtr != 0) {
        Gff4::StructReader field;
        {
            int tmpl[4];
            Gff4::Field* desc = static_cast<Gff4::Field*>(root.GetTemplateView(&tmpl)->FindFieldById(16000));
            root.GetStructField(&field, desc);
        }
        if (field.dataPtr != 0) {
            field.ReadWStringById(outString, 0x3e8e, &ECBase::ECString());
            return outString;
        }
    }
    ((ECBase::ECString*)outString)->ECBase::ECString::ECString(g_emptyString);
    return outString;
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

// FUNCTION: 0x00645A60
ECBase::ECString __stdcall SaveGame::MakeNewHeroFolderName()
{
    if (!g_clientExoApp->GetControlledCreature()) return ECBase::ECString(L"");
    CClientExoApp* app = g_clientExoApp;
    CCObject* object = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
    ECBase::ECString hero(*((LocString*)(((Stub*)&object->nameAttribute)->GetAddress_0xC()))->GetText());
    hero.RemoveInvalidCharacters(false, false, false);
    if (!hero.size()) hero.Assign(L"Hero");
    ECBase::ECString folder = PlayersFolder();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECBase::ECString name(hero);
    int counter = 1;
    for (;;) {
        ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
        ECFileAccess::FindFiles(folder, name, files, true);
        files.front(&it);
        if (!it.second) return name;
        files.clear();
        {
            ECBase::ECString path = folder + name;
            ECFileAccess::FindFiles(path, "Saves", files, true);
            files.front(&it);
            if (!it.second) {
                files.clear();
                ECFileAccess::FindFiles(path, "*.gff", files, true);
                files.front(&it);
                if (!it.second) return name;
            }
            files.clear();
            ECBase::ECString::Format(&name, L"%ls%d", hero.c_str(), counter);
            ++counter;
        }
    }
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

// FUNCTION: 0x006460E0
bool SaveGame::CreateSlotFolder(int slot, int kind)
{
    if (characterFolderName.empty()) {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder = SlotFolder(characterFolderName, slot, kind);
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}

// FUNCTION: 0x006461B0
bool SaveGame::LoadFromSlot(ECBase::ECString* character, int slot, int kind)
{
    if (!character->empty()) {
        ECBase::ECString out = FindSave(*character, slot, kind);
        if (out.size() > 0) {
            if (Read(&out)) {
                characterFolderName = *character;
                return true;
            }
        }
    }
    return false;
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
unsigned int SaveGame::BuildVersionTemplate(void* file)
{
    Gff4::Template tmpl(0x53524556);
    AddFieldInline(tmpl, 0x4182, 5U);
    AddFieldInline(tmpl, 0x4183, 5U);
    AddFieldInline(tmpl, 0x3e87, 0U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00647A60_SaveGame_BuildStoryEventTemplate.cpp
// FUNCTION: 0x00647A60
unsigned int SaveGame::BuildStoryEventTemplate(void* file)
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
unsigned int SaveGame::BuildAddInTemplate(Gff4::RootedFile* file)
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

// FUNCTION: 0x00648050
void SaveGame::CreateMetaFile()
{
    Gff4::RootedFile* old = metaFile;
    if (old != 0) {
        old->~RootedFile();
        ::operator delete(old);
        metaFile = 0;
    }
    metaFile = new Gff4::RootedFile();
    if (metaFile != 0) {
        metaFile->SetFileTypeAndVersion(0x544d5653, 0x312e3156);
        metaFile->SetPlatform(0x20204350);
        BuildMetaTemplate(metaFile);
    }
}

// FUNCTION: 0x00648460
unsigned int SaveGame::BuildStorySoFarTemplate(Gff4::RootedFile* file)
{
    unsigned int uVar1 = BuildStoryEventTemplate(file);
    unsigned int uVar2 = BuildStoryLevelUpTemplate(file);
    Gff4::Template tmpl(0x31465353);
    AddFieldInline(tmpl, 0x424a, uVar1 | 0xc0000000);
    AddFieldInline(tmpl, 0x424f, uVar2 | 0xc0000000);
    return file->AddTemplate(&tmpl);
}

// FUNCTION: 0x006486E0
bool SaveGame::PrepareTemplates()
{
    bool ok = true;
    if (saveFile != 0) {
        Gff4::BlockRef version;
        unsigned int local_10 = 0;
        int n = GetVersionStruct(&version)->GetRawDword(0x4183, &local_10);
        if (n >= 1) {
            if (BuildRootTemplate(saveFile) == 0) {
                Gff4::RootedFile* f = saveFile;
                if (f != 0) {
                    f->Gff4::RootedFile::~RootedFile();
                    ::operator delete(f);
                    saveFile = 0;
                }
                ok = false;
            }
        }
        else {
            SaveGame::s_areaTemplate = (void*)saveFile->FindTemplateByLabel(0x31455241);
            CreaturePropertySimple::s_saveTemplate = saveFile->FindTemplateByLabel(0x4c504d53);
            CreaturePropertyAttribute::s_saveTemplate = saveFile->FindTemplateByLabel(0x52545441);
            CreaturePropertyDepletable::s_saveTemplate = saveFile->FindTemplateByLabel(0x544c5044);
            CAIEvent::s_saveTemplateBase = saveFile->FindTemplateByLabel(0x53414245);
            CAIEvent::s_saveTemplateScript = saveFile->FindTemplateByLabel(0x52435345);
            CCTrigger::s_saveTemplate = saveFile->FindTemplateByLabel(0x52475254);
            CCTriggerTrap::s_saveTemplate = saveFile->FindTemplateByLabel(0x50545254);
            CCTriggerAreaTransition::s_saveTemplate = saveFile->FindTemplateByLabel(0x54415254);
            CCTriggerAudioReverb::s_dataClass = saveFile->FindTemplateByLabel(0x52415254);
            CCTriggerAudioVolume::s_dataClass = saveFile->FindTemplateByLabel(0x56415254);
            CCTriggerAudioMusicVolume::s_dataClass = saveFile->FindTemplateByLabel(0x4d415254);
            g_scriptVarTemplateSVI1 = saveFile->FindTemplateByLabel(0x31495653);
            g_scriptVarTemplateSVF1 = saveFile->FindTemplateByLabel(0x31465653);
            g_scriptVarTemplateSVS1 = saveFile->FindTemplateByLabel(0x31535653);
            g_scriptVarTemplateSVO1 = saveFile->FindTemplateByLabel(0x314f5653);
            g_scriptVarTemplateSVR1 = saveFile->FindTemplateByLabel(0x31525653);
        }
    }
    return ok;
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

// FUNCTION: 0x00749FF0
unsigned int __cdecl SaveGame::MakeAppearanceCreatureTemplate(void* writer)
{
    Gff4::Template t(0x31435041);
    AddAppearanceCommonFields(&t, writer);
    return ((Gff4::RootedFile*)writer)->AddTemplate(&t);
}

// FUNCTION: 0x0074A080
void __cdecl SaveGame::AddAppearancePoolFields(Gff4::Template* tmpl, void* writer)
{
    AddAppearanceCommonFields(tmpl, writer);
    AddFieldInline(*tmpl, 0x3fc1, 2);
    AddFieldInline(*tmpl, 0x3fc7, 2);
    AddFieldInline(*tmpl, 0x3fc2, 0);
}

// FUNCTION: 0x0074A0E0
unsigned int __cdecl SaveGame::MakeAppearancePoolTemplate(void* writer)
{
    Gff4::Template tmpl(0x314C5041);
    AddAppearancePoolFields(&tmpl, writer);
    return static_cast<Gff4::RootedFile*>(writer)->AddTemplate(&tmpl);
}

// FUNCTION: 0x0074A170
void __cdecl SaveGame::AddAppearanceHeroFields(Gff4::Template* tmpl, void* writer)
{
    AddAppearancePoolFields(tmpl, writer);
    AddFieldInline(*tmpl, 0x3fc8, 0xe);
}

// FUNCTION: 0x0074A1A0
unsigned int __cdecl SaveGame::MakeAppearanceHeroTemplate(void* writer)
{
    Gff4::Template t(0x31505041);
    AddAppearanceHeroFields(&t, writer);
    return ((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
