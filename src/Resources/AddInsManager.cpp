#include "AddInsManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include <algorithm>
#include "OfferManager.h"
#include "Offer.h"
#include "CTlkTable.h"
#include "ECBase/ECString.h"
#include <stdio.h>
#include "ECFileAccess/Aliases.h"
#include "TiXmlDocument.h"
#include "ECResMan/ResMan.h"
#include <windows.h>
#include "AddInRecord.h"
#include "AddInXmlEntry.h"
#include "CClientOptions.h"

bool operator==(const AddInRecord& a, const AddInRecord& b);

class PathString : public ECBase::ECString {
public:
    __forceinline PathString(const char* value, int) : ECBase::ECString(value) {}
};

class ReplacementText : public ECBase::ECString {
public:
    ReplacementText(const char* value) : ECBase::ECString(value) {}
};

extern CTlkTable* g_tlkTable;
extern CClientOptions* g_ClientOptions;

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}



inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_) {
        ::operator delete(rep_);
    }
}

inline TiXmlDocument::~TiXmlDocument()
{
}

namespace ECResMan {
ResMan* __cdecl Manager();
}


struct AddInsFlag {
    bool v;
};

__forceinline AddInsFlag MakeAddInsFlag(bool b)
{
    AddInsFlag f;
    f.v = b;
    return f;
}

// FUNCTION: 0x005ECF00
bool AddInsManager::ReleaseFolderSource(const ECBase::ECString& addInName)
{
    bool failed;
    failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"ADDINS:") + addInName);
    if (failed) {
        failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_ADDINS:") + addInName);
        if (failed) {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x005ED030
bool __stdcall AddInsManager::SetModuleTalkTable(const ECBase::ECString* name,int priority,bool mount)
{
 bool result = false;
 ECBase::ECString lower = name->ToLowerAscii();
 lower.ReplaceAll((ECBase::ECString*)&ReplacementText(" "), (ECBase::ECString*)&ReplacementText(""));
 if (mount) {
  bool ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\"), true, priority + 9000, 0, 0, 0, 0) == 1;
  if (!ok) ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\"), true, priority + 19000, 0, 0, 0, 0) == 1;
  if (ok) result = true;
  if (g_tlkTable->LoadTables(lower)) result |= true;
 } else {
  bool ok = ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\")) == 1;
  if (!ok) ok = ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\")) == 1;
  if (ok) result = true;
  if (g_tlkTable->UnloadFile(lower)) result |= true;
 }
 return result;
}

// FUNCTION: 0x005EDB10
bool AddInsManager::MarkAddInsXmlDirty()
{
    return unk2F5 = true;
}

// FUNCTION: 0x005EDB20
bool AddInsManager::TryLock()
{
    if (unk2F8 != 0) {
        if (WaitForSingleObject(unk2F8, 0) == 0) {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005EDB40
void AddInsManager::Unlock()
{
    if (unk2F8 != 0)
        ReleaseMutex(unk2F8);
}

// FUNCTION: 0x005EF0B0
bool AddInsManager::IsModuleAddInEnabled(const ECBase::ECString& uid)
{
    ECBase::ECString lower = uid.ToLowerAscii();
    for (unsigned i = 0; i < GetCount(); ++i) {
        if ((*this)[i].field15d && (*this)[i].pad150 == 2 && (*this)[i].w1c.ToLowerAscii() == lower) return true;
    }
    return false;
}

// FUNCTION: 0x005EF260
bool AddInsManager::IsEnabled(ECBase::ECString* uid)
{
    for (unsigned i = 0; i < GetCount(); ++i) {
        if ((*this)[i].w1c.ToLowerAscii() == uid->ToLowerAscii()) return (*this)[i].field15d;
    }
    return false;
}

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const ECBase::ECString& uid)
{
    for (unsigned int index = 0; index < GetCount(); ++index) {
        const AddInRecord& record = (*this)[index];
        if (record.w1c.ToLowerAscii() == uid.ToLowerAscii()) {
            return record.v294.size() > 0;
        }
    }
    return false;
}

// FUNCTION: 0x005F10B0
void AddInsManager::MarkAddInSeen(ECBase::ECString* uid, bool quiet)
{
    if (!quiet) {
        quiet = false;
        unsigned i = 0;
        if (GetCount() > 0) {
            do {
                if ((*this)[i].w1c.ToLowerAscii() == uid->ToLowerAscii()) {
                    quiet |= !(*this)[i].b160;
                    (*this)[i].b160 = true;
                    (*this)[i].b15e = true;
                }
                ++i;
            } while (i < GetCount());
            if (quiet) { EclipseGame* game = EclipseGame::Get(); if (game) { OnlineFeatures* of = game->GetOnlineFeatures(); if (of->contentManager) of->contentManager->Refresh(0, 0); } }
        }
    }
}

// FUNCTION: 0x005F1280
void AddInsManager::ClearAddInSeenFlags()
{
    bool changed = false;
    unsigned int count = GetCount();
    unsigned int i = 0;
    while (i < count) {
        changed |= reinterpret_cast<bool&>((*this)[i].b160);
        (*this)[i].b160 = false;
        ++i;
        count = GetCount();
    }
    if (changed) {
        EclipseGame* game = EclipseGame::Get();
        if (game != 0) {
            OnlineFeatures* of = game->GetOnlineFeatures();
            if (of->contentManager != 0) {
                of->contentManager->Refresh(0, 0);
            }
        }
    }
}

// FUNCTION: 0x005F16C0
bool AddInsManager::CreateDefaultAddInsXml()
{
    bool ok = true;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"OPTIONS")) + L"AddIns.xml";
    TiXmlDocument doc(path.ToNarrow().c_str());
    doc.Parse("<?xml version=\"1.0\" encoding=\"utf-8\" ?>\n<!--   AddIn information -->\n<AddInsList>\n</AddInsList>", 0, 0);
    FILE* fp = _wfopen(path.c_str(), L"wb");
    if (!fp || !doc.SaveFile(fp)) {
        ECBase::ECString msg(L"SaveAddIns() : Failed to create new default AddIns.xml file.");
        ok = false;
    }
    if (fp) {
        fclose(fp);
    }
    return ok;
}

// From src/Resources/0x005F18A0_AddInsManager_ContainsAddInRecord.cpp
// FUNCTION: 0x005F18A0
bool AddInsManager::ContainsAddInRecord(const AddInRecord& record)
{
    return std::find(begin(), end(), record) != end();
}

// From src/Resources/0x005F1910_AddInsManager_IndexOfAddInRecord.cpp
// FUNCTION: 0x005F1910
int AddInsManager::IndexOfAddInRecord(const AddInRecord& record)
{
    std::vector<AddInRecord>::iterator it = std::find(begin(), end(), record);
    if (it == end()) {
        return -1;
    }
    return (int)(it - begin());
}

// FUNCTION: 0x005F8AF0
AddInsManager::~AddInsManager()
{
}

// FUNCTION: 0x005F8D50
template<>
void ECBase::ECDynArray<AddInRecord>::Clear(bool freeStorage)
{
    if (freeStorage) {
        erase(begin(), end());
        std::vector<AddInRecord> tmp;
        tmp.swap(*this);
    } else {
        if (!empty()) {
            resize(0);
        }
    }
}

// FUNCTION: 0x005F8FD0
AddInsManager::AddInsManager() : ECBase::ECDynArray<AddInRecord>(0), records10(0), entries20(0)
{
    unk2F4 = 0;
    unk2F5 = 0;
    unk2F8 = 0;
    unk2F8 = CreateMutexW(0, 0, L"DragonAgeAddInsXML");
}

// FUNCTION: 0x005F9070
void AddInsManager::ReleaseAllResources()
{
    ECBase::ECString locale;
    ECBase::ECString texQuality("high");

    if (g_ClientOptions != 0) {
        locale = *g_ClientOptions->attr118.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2) {
            texQuality = "medium";
        }
    }

    for (int i = (int)InlineSize() - 1; i >= 0; --i) {
        ReleaseFolderSource((*this)[i].w1c);
        if ((*this)[i].field15d && ((*this)[i].pad150 == 2 || (*this)[i].pad150 == 1)) {
            ECBase::ECString tlkName = (*this)[i].w1c.ToLowerAscii();
            ReplaceAllStr(tlkName, " ", "");
            g_tlkTable->UnloadFile(tlkName);

            if ((*this)[i].b175) {
                ECBase::ECString coreTlk = (*this)[i].w1c + L"_c";
                g_tlkTable->UnloadFile(coreTlk);

                ECBase::ECString corePath = (*this)[i].w1c + L"\\" + "core";
                ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                (*this)[i].b175 = 0;
            }

            if ((*this)[i].b176) {
                ECBase::ECString modPath = (*this)[i].w1c + L"\\" + "module";
                ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                ReleaseFolderSource(modPath + L"\\");
                (*this)[i].b176 = 0;
            }
        }

        ECBase::ECString texPath(L"core");
        texPath = texPath + "\\" + L"textures" + "\\";
        ReleaseFolderSource((*this)[i].w1c + "\\" + texPath + L"patch_" + texQuality);
        ReleaseFolderSource((*this)[i].w1c + "\\" + texPath + texQuality);
    }

    entries20.Clear(false);
    CloseHandle(unk2F8);
}

// From src/Resources/0x005FA590_AddInsManager_AddParsedEntry.cpp
// FUNCTION: 0x005FA590
bool AddInsManager::AddParsedEntry()
{
    AddInRecord rec;
    reinterpret_cast<AddInXmlEntry*>(this)->ToAddInRecord(&rec);
    if (!reinterpret_cast<AddInXmlEntry*>(this)->IsComplete()) {
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    bool flagA = false;
    bool flagB = false;
    bool flagC = false;
    FindAddInFolder(&entry30, &flagA, &flagB, &flagC);
    if (!flagA) {
        entries20.push_back(entry30);
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    if (!flagB) {
        rec.field15d = false;
    }
    if (EclipseGame::Get() != 0) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* of = game->GetOnlineFeatures();
        if (of->offerMgr != 0) {
            ECBase::ECDynArray<Offer>* list = reinterpret_cast<ECBase::ECDynArray<Offer>*>(of->offerMgr->GetOfferList());
            if (list != 0) {
                unsigned int i = 0;
                if (list->size() > 0) {
                    do {
                        if (reinterpret_cast<ECBase::ECString*>(list->At(i))->EqualsNoCase(&rec.w1c)) {
                            rec.b15f = true;
                        }
                        i = i + 1;
                    } while (i < list->size());
                }
            }
        }
    }
    push_back(rec);
    ResetWorkingEntry();
    return true;
}
