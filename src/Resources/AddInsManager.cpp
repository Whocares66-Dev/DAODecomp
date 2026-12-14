// The original translation unit of the object 0x005ECA90..0x005FB800 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "GdaStore.h"
#include "ModuleResourceManager.h"

#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include <algorithm>
#include "OfferManager.h"
#include "Offer.h"
#include "CTlkTable.h"
#include "ECBase/ECString.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "ECFileAccess/Aliases.h"
#include <tinyxml.h>
#include "ECResMan/ResMan.h"
#include <windows.h>
#include "AddInRecord.h"
#include "AddInXmlEntry.h"
#include "CClientOptions.h"
#include "SaveGame.h"
#include <utility>
#include "LocString.h"
#include "ECBase/ECDynArray.h"
#include "Diagnostics.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "AddInRecordPriorityLess.h"

extern template void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

typedef SaveGame::AddInNames AddInPair;

static inline int AreAllClassified(unsigned pending, unsigned failed)
{
    return !(failed + pending);
}

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern CTlkTable *g_tlkTable;

extern CClientOptions *g_ClientOptions;

AddInsManager g_addInsManager;

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &dateText);

}

using ECBase::ECString;

// FUNCTION: 0x005ECA90
bool AddInRecord::operator==(const AddInRecord &other) const
{
    return uid.ToLowerAscii() == other.uid.ToLowerAscii();
}

// FUNCTION: 0x005ECB30
bool AddInsManager::AddFolderSource(const ECBase::ECString &addInName, const ECBase::ECString &subfolder, int priority,
                                    bool flag)
{
    bool result = false;
    if (flag)
    {
        bool ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), true,
                                                 priority, 0, 0, 0, 0) != 0;
        if (ok)
        {
            result = true;
        }
        else
        {
            ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder),
                                                true, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok)
            {
                result = true;
            }
        }
    }
    else
    {
        bool ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), false,
                                                 priority, 0, 0, 0, 0) != 0;
        if (ok)
        {
            result = true;
        }
        else
        {
            ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder),
                                                false, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok)
            {
                result = true;
            }
        }
    }
    return result;
}

// FUNCTION: 0x005ECF00
bool AddInsManager::ReleaseFolderSource(const ECBase::ECString &addInName)
{
    bool failed;
    failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"ADDINS:") + addInName);
    if (failed)
    {
        failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_ADDINS:") + addInName);
        if (failed)
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x005ED030
bool AddInsManager::SetModuleTalkTable(const ECBase::ECString *name, int priority, bool mount)
{
    bool result = false;
    ECBase::ECString lower = name->ToLowerAscii();
    lower.ReplaceAll(" ", "");
    if (mount)
    {
        bool ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                   "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\"),
                                                 true, priority + 9000, 0, 0, 0, 0) == 1;
        if (!ok)
        {
            ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                  "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\"),
                                                true, priority + 19000, 0, 0, 0, 0) == 1;
        }
        if (ok)
        {
            result = true;
        }
        if (g_tlkTable->LoadTables(lower))
        {
            result |= true;
        }
    }
    else
    {
        bool ok = ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                     "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\") == 1;
        if (!ok)
        {
            ok = ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                    "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\") == 1;
        }
        if (ok)
        {
            result = true;
        }
        if (g_tlkTable->UnloadFile(lower))
        {
            result |= true;
        }
    }
    return result;
}

// FUNCTION: 0x005EDB10
bool AddInsManager::MarkAddInsXmlDirty()
{
    return isAddInsXmlDirty = true;
}

// FUNCTION: 0x005EDB20
bool AddInsManager::TryLock()
{
    if (addInsXmlMutex != 0)
    {
        if (WaitForSingleObject(addInsXmlMutex, 0) == 0)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005EDB40
void AddInsManager::Unlock()
{
    if (addInsXmlMutex != 0)
        ReleaseMutex(addInsXmlMutex);
}

// FUNCTION: 0x005EDB60 std::vector<AddInXmlEntry>::size

// FUNCTION: 0x005EDC50 std::_Find<AddInRecord *,AddInRecord>

// FUNCTION: 0x005EDC90 std::_Copy_opt<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *,std::forward_iterator_tag>

// FUNCTION: 0x005EDCF0 std::_Construct<AddInsManager::AddInEntry,AddInsManager::AddInEntry>

// FUNCTION: 0x005EDD80 std::_Copy_backward_opt<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *,std::forward_iterator_tag>

// FUNCTION: 0x005EDDE0
void AddInRecord::CheckGameVersion()
{
    isGameVersionCompatible = true;
    EclipseGame *eg = EclipseGame::Get();
    ECBase::ECString s = eg->platform->GetExecutableVersion();
    int i = s.find(L'.', 0) + 1;
    unsigned j = s.find(L'.', i);
    s = s.Left(j);
    double a = gameVersion.WideToFloat();
    int ok = a <= (double)s.WideToFloat();
    isGameVersionCompatible = isGameVersionCompatible & ok;
}

// FUNCTION: 0x005EDEE0
ECBase::ECString *AddInRecord::GetLocalizedText()
{
    ECBase::ECString s(*g_ClientOptions->locale.GetValueAddress());
    s = s.ToLowerAscii();
    if (s == L"fr-fr")
        return &this->titleFrFr;
    if (s == L"it-it")
        return &this->titleItIt;
    if (s == L"de-de")
        return &this->titleDeDe;
    if (s == L"es-es")
        return &this->titleEsEs;
    if (s == L"pl-pl")
        return &this->titlePlPl;
    if (s == L"ru-ru")
        return &this->titleRuRu;
    if (s == L"pseudo")
        return &this->titlePseudo;
    if (s == L"cs-cz")
        return &this->titleCsCz;
    if (s == L"hu-hu")
        return &this->titleHuHu;
    return &this->titleEnUs;
}

// FUNCTION: 0x005EE090 std::_Fill<AddInsManager::AddInEntry *,AddInsManager::AddInEntry>

// FUNCTION: 0x005EE0F0 std::_Copy_backward_opt<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *>

// FUNCTION: 0x005EE150
bool AddInsManager::IsComplete()
{
    if (!entry30.uid.empty() && entry30.type.WideToLongSigned() != -1 && entry30.priority != -1)
        return true;
    return false;
}

// FUNCTION: 0x005EE180 stdext::unchecked_copy<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *>

// FUNCTION: 0x005EE1E0 std::_Uninit_copy<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *,std::allocator<AddInsManager::AddInEntry> >

// FUNCTION: 0x005EE270
void AddInsManager::SetTextureQualitySources(int quality)
{
    if (!hasCompletedAddInLoad)
    {
        return;
    }

    ECBase::ECString current, previous;
    int desired;
    switch (quality)
    {
    default:
        current.Assign(L"medium");
        previous.Assign(L"high");
        desired = 1;
        break;
    case 2:
        current.Assign(L"high");
        previous.Assign(L"medium");
        desired = 2;
        break;
    }

    int priority = 0x2325;
    int count = InlineSize();
    for (int i = count - 1; i >= 0; --i, priority -= 7)
    {
        if ((*this)[i].enabled)
        {
            if ((*this)[i].i178 != desired && (*this)[i].isGameVersionCompatible)
            {
                int type = At(i)->addInType;
                switch (type)
                {
                case 0: {
                    ECBase::ECString path(L"core");
                    path = path + "\\" + L"textures" + "\\";
                    ReleaseFolderSource(At(i)->uid + "\\" + path + L"patch_" + previous);
                    ReleaseFolderSource(At(i)->uid + "\\" + path + previous);
                    AddFolderSource(At(i)->uid, path + current + L"\\", priority, true);
                    AddFolderSource(At(i)->uid, path + L"patch_" + current + L"\\", priority, true);
                    At(i)->i178 = desired;
                    break;
                }
                default:
                    switch (type - 1)
                    {
                    case 0:
                    case 1: {
                        ECBase::ECString path(L"core");
                        path = path + "\\" + L"textures" + "\\";
                        ReleaseFolderSource(At(i)->uid + "\\" + path + L"patch_" + previous);
                        ReleaseFolderSource(At(i)->uid + "\\" + path + previous);
                        AddFolderSource(At(i)->uid, path + current + L"\\", priority, true);
                        AddFolderSource(At(i)->uid, path + L"patch_" + current + L"\\", priority, true);
                        At(i)->i178 = desired;
                        break;
                    }
                    default:
                        continue;
                    }
                    break;
                }
            }
        }
        else if ((*this)[i].i178)
        {
            ECBase::ECString path(L"core");
            path = path + "\\" + L"textures" + "\\";
            ReleaseFolderSource((*this)[i].uid + "\\" + path + L"patch_" + previous);
            ReleaseFolderSource((*this)[i].uid + "\\" + path + previous);
            (*this)[i].i178 = 0;
        }
    }
}

// FUNCTION: 0x005EF0B0
bool AddInsManager::IsModuleAddInEnabled(const ECBase::ECString &uid)
{
    ECBase::ECString lower = uid.ToLowerAscii();
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].enabled && (*this)[i].addInType == 2 && (*this)[i].uid.ToLowerAscii() == lower)
            return true;
    }
    return false;
}

// FUNCTION: 0x005EF260
bool AddInsManager::IsEnabled(const ECBase::ECString *uid)
{
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].uid.ToLowerAscii() == uid->ToLowerAscii())
            return (*this)[i].enabled;
    }
    return false;
}

// FUNCTION: 0x005EF3A0
AddInRecord *AddInsManager::Find(const ECBase::ECString &uid)
{
    AddInRecord *result = 0;
    unsigned int i = 0;
    if (GetCount() > 0)
    {
        do
        {
            if (result != 0)
            {
                break;
            }
            AddInRecord *entry = &(*this)[i];
            if (entry->uid.EqualsNoCase(uid))
            {
                result = &(*this)[i];
            }
            ++i;
        } while (i < GetCount());
    }
    return result;
}

// FUNCTION: 0x005EF460
int AddInsManager::MountResources(const ECBase::ECString &moduleName, bool mount)
{
    int count = 0;
    ECBase::ECString module(L"module");
    int priority = 9000;
    ECBase::ECString locale(*g_ClientOptions->locale.GetValueAddress());
    for (int i = (int)InlineSize() - 1; i >= 0; --i)
    {
        if ((*this)[i].enabled && (*this)[i].isGameVersionCompatible &&
            (*this)[i].extendedModuleUid.ToLowerAscii() == moduleName.ToLowerAscii() &&
            (((*this)[i].requiresAuthorization && At(i)->authorized) || !(*this)[i].requiresAuthorization))
        {
            ECBase::ECString lower = (*this)[i].uid.ToLowerAscii();
            lower.ReplaceAll(" ", "");
            if (mount)
            {
                ++(*this)[i].i164;
                if ((*this)[i].i164 <= 1 && !(*this)[i].moduleMounted)
                {
                    bool ok = true;
                    ok &= AddFolderSource(At(i)->uid, module, priority, false);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_DATA"), priority, true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_ENV"), priority, true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_AUDIO_SOUND"), priority - 1, true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_AUDIO_VO"), priority - 2, true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_LOCALE") + locale + L"\\", priority - 4,
                                          true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_PATCH"), priority - 5, true);
                    ok &= AddFolderSource(At(i)->uid, module + FindAlias("CAMP_OVERRIDE"), priority - 6, true);
                    At(i)->moduleMounted = true;
                    g_tlkTable->LoadTables(lower);
                    if (ok)
                        ++count;
                    ECResMan::Manager()->LoadRim(lower + "_dscripts.rim", false, 0, 0, -1, -1, -1);
                }
            }
            else
            {
                --(*this)[i].i164;
                if ((*this)[i].i164 <= 0 && (*this)[i].moduleMounted)
                {
                    ECResMan::Manager()->ReleaseRim(lower + "_dscripts.rim");
                    At(i)->i164 = 0;
                    g_tlkTable->UnloadFile(lower);
                    module = (At(i)->uid + L"\\") + "module";
                    ReleaseFolderSource(module + FindAlias("CAMP_OVERRIDE"));
                    ReleaseFolderSource(module + FindAlias("CAMP_PATCH"));
                    ReleaseFolderSource(module + FindAlias("CAMP_LOCALE") + locale + L"\\");
                    ReleaseFolderSource(module + FindAlias("CAMP_AUDIO_VO"));
                    ReleaseFolderSource(module + FindAlias("CAMP_AUDIO_SOUND"));
                    ReleaseFolderSource(module + FindAlias("CAMP_ENV"));
                    ReleaseFolderSource(module + FindAlias("CAMP_DATA"));
                    ReleaseFolderSource(module + L"\\");
                    At(i)->moduleMounted = false;
                }
            }
        }
        priority -= 7;
    }
    ECBase::ECString scripts = moduleName + "_dscripts.rim";
    scripts.ReplaceAll(" ", "");
    if (mount)
        ECResMan::Manager()->LoadRim(scripts, false, 0, 0, -1, -1, -1);
    else
        ECResMan::Manager()->ReleaseRim(scripts);
    return count;
}

// FUNCTION: 0x005F03D0
int AddInsManager::WriteToSave()
{
    Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
    Gff4::BlockRef list, element, temp;
    if (root.block)
    {
        root.GetStructListField(&list, 0x3e86);
        if (list.block)
        {
            unsigned count = 0;
            for (unsigned i = 0; i < GetCount(); ++i)
            {
                if (GetOrDefault(i)->enabled &&
                    (!GetOrDefault(i)->requiresAuthorization || (At(i)->requiresAuthorization && At(i)->authorized)))
                {
                    ++count;
                }
            }
            list.ResizeList(count);

            unsigned out = 0;
            for (unsigned i = 0; i < GetCount(); ++i)
            {
                if (GetOrDefault(i)->enabled &&
                    (!GetOrDefault(i)->requiresAuthorization ||
                     (GetOrDefault(i)->requiresAuthorization && GetOrDefault(i)->authorized)))
                {
                    const Gff4::BlockRef &src = *list.GetStructListElement(&temp, out++);
                    Gff4::Block *b = src.block;
                    unsigned o = src.blockOffset;
                    unsigned t = src.offset;
                    element.block = b;
                    element.blockOffset = o;
                    element.offset = t;
                    element.SetStringById(0x4024, &GetOrDefault(i)->uid);
                    element.SetStringById(0x4025, &GetOrDefault(i)->titleEnUs);
                    element.SetStringById(0x4026, &GetOrDefault(i)->titleFrFr);
                    element.SetStringById(0x4027, &GetOrDefault(i)->titleItIt);
                    element.SetStringById(0x4028, &GetOrDefault(i)->titleDeDe);
                    element.SetStringById(0x4029, &GetOrDefault(i)->titleEsEs);
                    element.SetStringById(0x402a, &GetOrDefault(i)->titlePlPl);
                    element.SetStringById(0x402b, &GetOrDefault(i)->titleRuRu);
                    element.SetStringById(0x402c, &GetOrDefault(i)->titlePseudo);
                    element.SetStringById(0x402d, &GetOrDefault(i)->titleCsCz);
                    element.SetStringById(0x402e, &GetOrDefault(i)->titleHuHu);
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const ECBase::ECString &uid)
{
    for (unsigned int index = 0; index < GetCount(); ++index)
    {
        const AddInRecord &record = (*this)[index];
        if (record.uid.ToLowerAscii() == uid.ToLowerAscii())
        {
            return record.prerequisites.size() > 0;
        }
    }
    return false;
}

// FUNCTION: 0x005F0A90
void AddInsManager::FindAddInFolder(const ECBase::ECString &name, bool *found, bool *hasFiles, bool *isBuildAddIn)
{
    *found = false;
    *hasFiles = false;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"ADDINS") + name;
    *isBuildAddIn = false;

    WIN32_FIND_DATAW data;
    HANDLE handle = FindFirstFileW(path.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        DWORD error = 0;
        while (error != ERROR_NO_MORE_FILES)
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name.EqualsNoCase(data.cFileName))
            {
                *found = true;
                FindClose(handle);
                path = ECFileAccess::Aliases::Get()->Find(L"ADDINS") + name + L"\\" + "*";
                handle = FindFirstFileW(path.c_str(), &data);
                error = 0;
                do
                {
                    if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
                    {
                        *hasFiles = true;
                        FindClose(handle);
                        return;
                    }
                    if (!FindNextFileW(handle, &data))
                    {
                        error = GetLastError();
                    }
                } while (error != ERROR_NO_MORE_FILES);
                FindClose(handle);
                break;
            }
            if (!FindNextFileW(handle, &data))
            {
                error = GetLastError();
            }
        }
        FindClose(handle);
    }

    path = ECFileAccess::Aliases::Get()->Find(L"BUILD_ADDINS") + name;
    handle = FindFirstFileW(path.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        DWORD error = 0;
        while (error != ERROR_NO_MORE_FILES)
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name.EqualsNoCase(data.cFileName))
            {
                *found = true;
                *isBuildAddIn = true;
                FindClose(handle);
                path = ECFileAccess::Aliases::Get()->Find(L"BUILD_ADDINS") + name + L"\\" + "*";
                handle = FindFirstFileW(path.c_str(), &data);
                error = 0;
                do
                {
                    if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
                    {
                        *hasFiles = true;
                        FindClose(handle);
                        return;
                    }
                    if (!FindNextFileW(handle, &data))
                    {
                        error = GetLastError();
                    }
                } while (error != ERROR_NO_MORE_FILES);
                FindClose(handle);
                break;
            }
            if (!FindNextFileW(handle, &data))
            {
                error = GetLastError();
            }
        }
        FindClose(handle);
    }
}

// FUNCTION: 0x005F10B0
void AddInsManager::MarkAddInSeen(ECBase::ECString *uid, bool quiet)
{
    if (!quiet)
    {
        quiet = false;
        unsigned i = 0;
        if (GetCount() > 0)
        {
            do
            {
                if ((*this)[i].uid.ToLowerAscii() == uid->ToLowerAscii())
                {
                    quiet |= !(*this)[i].hadAuthenticationFailures;
                    (*this)[i].hadAuthenticationFailures = true;
                    (*this)[i].requiresAuthorization = true;
                }
                ++i;
            } while (i < GetCount());
            if (quiet)
            {
                EclipseGame *game = EclipseGame::Get();
                if (game)
                {
                    OnlineFeatures *of = game->GetOnlineFeatures();
                    if (of->contentManager)
                        of->contentManager->Refresh(0, 0);
                }
            }
        }
    }
}

// FUNCTION: 0x005F1280
void AddInsManager::ClearAddInSeenFlags()
{
    bool changed = false;
    unsigned int count = GetCount();
    unsigned int i = 0;
    while (i < count)
    {
        changed |= (*this)[i].hadAuthenticationFailures;
        (*this)[i].hadAuthenticationFailures = false;
        ++i;
        count = GetCount();
    }
    if (changed)
    {
        EclipseGame *game = EclipseGame::Get();
        if (game != 0)
        {
            OnlineFeatures *of = game->GetOnlineFeatures();
            if (of->contentManager != 0)
            {
                of->contentManager->Refresh(0, 0);
            }
        }
    }
}

// FUNCTION: 0x005F1350
void AddInsManager::ResolveAddInImageName(int index)
{
    if (index >= 0 && index < static_cast<int>(InlineSize()))
    {
        bool failed = !ECResMan::Manager()->HasResource(At(index)->image + L".dds");
        if (failed)
        {
            failed = !ECResMan::Manager()->HasResource(At(index)->image + L".png");
            if (failed)
            {
                At(index)->image.Assign(L"DefaultAddIn");
            }
        }
    }
}

// FUNCTION: 0x005F1470 stdext::_Unchecked_move_backward<AddInsManager::AddInEntry *,AddInsManager::AddInEntry *>

// FUNCTION: 0x005F14A0 std::_Uninit_fill_n<AddInsManager::AddInEntry *,unsigned int,AddInsManager::AddInEntry,std::allocator<AddInsManager::AddInEntry> >

// FUNCTION: 0x005F1530
ECBase::ECString AddInsManager::ReadLocalizedText(const TiXmlElement *node)
{
    ECBase::ECString result(L"");
    ECBase::ECString lang;
    if (g_ClientOptions)
    {
        lang = *g_ClientOptions->locale.GetValueAddress();
        lang = lang.ToLowerAscii();
        if (node)
        {
            const TiXmlElement *child = node->FirstChildElement(lang.ToNarrow().c_str());
            const char *text = node->Attribute("DefaultText");
            if (child && child->ToElement())
            {
                text = child->ToElement()->GetText();
            }
            else if (!text)
            {
                text = node->GetText();
            }
            if (text)
            {
                result.AssignUtf8(text);
            }
        }
    }
    return result;
}

// FUNCTION: 0x005F16C0
bool AddInsManager::CreateDefaultAddInsXml()
{
    bool ok = true;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"AddIns.xml";
    TiXmlDocument doc(path.ToNarrow().c_str());
    doc.Parse("<?xml version=\"1.0\" encoding=\"utf-8\" ?>\n<!--   AddIn "
              "information -->\n<AddInsList>\n</AddInsList>",
              0, TIXML_ENCODING_UNKNOWN);
    FILE *fp = _wfopen(path.c_str(), L"wb");
    if (!fp || !doc.SaveFile(fp))
    {
        ECBase::ECString msg(L"SaveAddIns() : Failed to create new default AddIns.xml file.");
        ok = false;
    }
    if (fp)
    {
        fclose(fp);
    }
    return ok;
}

// FUNCTION: 0x005F18A0
bool AddInsManager::ContainsAddInRecord(const AddInRecord &record)
{
    return std::find(begin(), end(), record) != end();
}

// FUNCTION: 0x005F1910
int AddInsManager::IndexOfAddInRecord(const AddInRecord &record)
{
    std::vector<AddInRecord>::iterator it = std::find(begin(), end(), record);
    if (it == end())
    {
        return -1;
    }
    return (it - begin());
}

// FUNCTION: 0x005F19B0 std::vector<AddInsManager::AddInEntry>::_Destroy

// FUNCTION: 0x005F19E0 std::vector<AddInsManager::AddInEntry>::_Tidy

// FUNCTION: 0x005F1A30 std::vector<AddInsManager::AddInEntry>::_Ufill

// FUNCTION: 0x005F1A70 ECBase::ECDynArray<PrereqItem>::RemoveAt

// FUNCTION: 0x005F1B20 std::vector<AddInsManager::AddInEntry>::erase

// FUNCTION: 0x005F1B90 std::vector<AddInsManager::AddInEntry>::_Umove<AddInsManager::AddInEntry *>

// FUNCTION: 0x005F1BC0
void AddInsManager::ResetWorkingEntry()
{
    entry30.uid = "";
    entry30.extendedModuleUid = "";
    entry30.titleStrref = 0;
    entry30.title = "";
    entry30.descriptionStrref = 0;
    entry30.description = "";
    entry30.ratingStrref = 0;
    entry30.image = "";
    entry30.rating = "";
    entry30.ratingDescriptionStrref = 0;
    entry30.ratingDescription = "";
    entry30.urlStrref = 0;
    entry30.url = "";
    entry30.releaseDate = "";
    entry30.version = "";
    entry30.gameVersion = "";
    entry30.publisherStrref = 0;
    entry30.publisher = "";
    entry30.type = "-1";
    entry30.xmlFormat = 0;
    entry30.addInType = -1;
    entry30.priority = -1;
    entry30.reserved174 = 0;
    entry30.isBioWare = false;
    entry30.requiresAuthorization = false;
    entry30.enabled = false;
    while (!entry30.prereqs.empty())
    {
        entry30.prereqs.RemoveAt(0);
    }
}

// FUNCTION: 0x005F1F00 ECBase::ECDynArray<AddInsManager::AddInEntry>::~ECDynArray

// FUNCTION: 0x005F1F10 ECBase::ECDynArray<AddInsManager::AddInEntry>::RemoveAt

// FUNCTION: 0x005F1FC0
AddInXmlEntry::~AddInXmlEntry()
{
}

// FUNCTION: 0x005F2170 AddInRecordPriorityLess::operator()

// FUNCTION: 0x005F21E0 std::vector<AddInsManager::AddInEntry>::_Insert_n

// FUNCTION: 0x005F2510 std::vector<AddInsManager::AddInEntry>::resize

// FUNCTION: 0x005F2630 std::vector<AddInsManager::AddInEntry>::insert

// FUNCTION: 0x005F26E0
AddInXmlEntry &AddInXmlEntry::operator=(const AddInXmlEntry &other)
{
    uid.operator=(other.uid);
    extendedModuleUid.operator=(other.extendedModuleUid);
    title.operator=(other.title);
    description.operator=(other.description);
    image.operator=(other.image);
    rating.operator=(other.rating);
    ratingDescription.operator=(other.ratingDescription);
    url.operator=(other.url);
    releaseDate.operator=(other.releaseDate);
    version.operator=(other.version);
    gameVersion.operator=(other.gameVersion);
    publisher.operator=(other.publisher);
    type.operator=(other.type);
    addInType = other.addInType;
    priority = other.priority;
    reserved174 = other.reserved174;
    isBioWare = other.isBioWare;
    enabled = other.enabled;
    requiresAuthorization = other.requiresAuthorization;
    addInState = other.addInState;
    xmlFormat = other.xmlFormat;
    titleEnUs.operator=(other.titleEnUs);
    titleFrFr.operator=(other.titleFrFr);
    titleItIt.operator=(other.titleItIt);
    titleDeDe.operator=(other.titleDeDe);
    titleEsEs.operator=(other.titleEsEs);
    titlePlPl.operator=(other.titlePlPl);
    titleRuRu.operator=(other.titleRuRu);
    titlePseudo.operator=(other.titlePseudo);
    titleCsCz.operator=(other.titleCsCz);
    titleHuHu.operator=(other.titleHuHu);
    prereqs = other.prereqs;
    titleStrref = other.titleStrref;
    descriptionStrref = other.descriptionStrref;
    ratingStrref = other.ratingStrref;
    ratingDescriptionStrref = other.ratingDescriptionStrref;
    urlStrref = other.urlStrref;
    publisherStrref = other.publisherStrref;
    return *this;
}

// FUNCTION: 0x005F29F0 std::vector<AddInsManager::AddInEntry>::push_back

// FUNCTION: 0x005F2A90
AddInXmlEntry::AddInXmlEntry(const AddInXmlEntry &other)
    : uid(other.uid), extendedModuleUid(other.extendedModuleUid), title(other.title), description(other.description),
      image(other.image), rating(other.rating), ratingDescription(other.ratingDescription), url(other.url),
      releaseDate(other.releaseDate), version(other.version), gameVersion(other.gameVersion),
      publisher(other.publisher), type(other.type), addInType(other.addInType), priority(other.priority),
      reserved174(other.reserved174), isBioWare(other.isBioWare), enabled(other.enabled),
      requiresAuthorization(other.requiresAuthorization), addInState(other.addInState), xmlFormat(other.xmlFormat),
      titleEnUs(other.titleEnUs), titleFrFr(other.titleFrFr), titleItIt(other.titleItIt), titleDeDe(other.titleDeDe),
      titleEsEs(other.titleEsEs), titlePlPl(other.titlePlPl), titleRuRu(other.titleRuRu),
      titlePseudo(other.titlePseudo), titleCsCz(other.titleCsCz), titleHuHu(other.titleHuHu), prereqs(other.prereqs),
      titleStrref(other.titleStrref), descriptionStrref(other.descriptionStrref), ratingStrref(other.ratingStrref),
      ratingDescriptionStrref(other.ratingDescriptionStrref), urlStrref(other.urlStrref),
      publisherStrref(other.publisherStrref)
{
}

// FUNCTION: 0x005F3240
AddInXmlEntry::AddInXmlEntry() : prereqs(0)
{
}

// FUNCTION: 0x005F33F0
void AddInsManager::CollectEnabledAddInNames(const ECBase::ECString &filter, unsigned char decorate,
                                             std::vector<ECBase::ECString> &names)
{
    ECBase::ECString lower = filter.ToLowerAscii();
    for (unsigned int i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].enabled && (*this)[i].addInType == 1 && (*this)[i].extendedModuleUid.ToLowerAscii() == lower)
        {
            ECBase::ECString uid = (*this)[i].uid.ToLowerAscii();
            if (decorate)
            {
                uid.ReplaceAll(" ", "");
            }
            if (!uid.empty())
            {
                names.push_back(uid);
            }
        }
    }
}

// FUNCTION: 0x005F3690
void AddInsManager::ParsePrereqItem(const TiXmlAttribute *first_attribute, const TiXmlElement *element)
{
    PrereqItem item;
    unsigned flags = 0;
    if (first_attribute != 0)
    {
        do
        {
            const char *name = first_attribute->Name();
            const char *text = first_attribute->Value();
            if (strcmp(name, "ProductID") == 0)
            {
                item.productId = atol(text);
                flags |= 1;
            }
            else if (strcmp(name, "microContentID") == 0)
            {
                item.microContentId = text;
                flags |= 2;
            }
            else if (strcmp(name, "Title") == 0)
            {
                item.title = text;
                const ECBase::ECString &loc = ReadLocalizedText(element);
                if (!loc.empty())
                {
                    item.title = loc;
                }
                flags |= 4;
            }
            else
            {
                flags |= 0x10;
            }
            first_attribute = first_attribute->Next();
        } while (first_attribute != 0);
        if (flags == 7)
        {
            entry30.prereqs.push_back(item);
            return;
        }
    }
    {
        // the message is formatted in a block of its own and dropped unused
        ECBase::ECString message;
        ECBase::ECString::Format(&message, L"AddIns.xml : Invalid attribute data found in PrereqItem");
    }
}

// FUNCTION: 0x005F38C0
void AddInsManager::ParsePrereqItemWithStrref(const TiXmlAttribute *first_attribute)
{
    PrereqItem item;
    unsigned flags = 0;
    if (first_attribute != 0)
    {
        do
        {
            const char *name = first_attribute->Name();
            const char *text = first_attribute->Value();
            if (strcmp(name, "ProductID") == 0)
            {
                item.productId = atol(text);
                flags |= 1;
            }
            else if (strcmp(name, "microContentID") == 0)
            {
                item.microContentId = text;
                flags |= 2;
            }
            else if (strcmp(name, "strref") == 0)
            {
                item.titleStrref = atol(text);
                flags |= 4;
            }
            else if (strcmp(name, "Title") == 0)
            {
                item.title = text;
                flags |= 8;
            }
            else
            {
                flags |= 0x10;
            }
            first_attribute = first_attribute->Next();
        } while (first_attribute != 0);
        if (flags == 0xf)
        {
            entry30.prereqs.push_back(item);
            return;
        }
    }
    {
        // the message is formatted in a block of its own and dropped unused
        ECBase::ECString message;
        ECBase::ECString::Format(&message, L"AddIns.xml : Invalid attribute data found in PrereqItem");
    }
}

// FUNCTION: 0x005F3AB0
void AddInsManager::ToAddInRecord(AddInRecord *out_record)
{
    out_record->uid = entry30.uid.Trim(L"\t\n ");
    ECBase::ECString *name = &out_record->uid;
    out_record->sortKey = entry30.priority;
    if (!entry30.xmlFormat)
    {
        SetModuleTalkTable(name, out_record->sortKey, true);
        ECBase::ECString text;
        if (entry30.titleStrref > 0)
        {
            text = *LocString(entry30.titleStrref).GetText();
            if (!text.empty())
                entry30.title = text;
        }
        if (entry30.descriptionStrref > 0)
        {
            text = *LocString(entry30.descriptionStrref).GetText();
            if (!text.empty())
                entry30.description = text;
        }
        if (entry30.ratingStrref > 0)
        {
            text = *LocString(entry30.ratingStrref).GetText();
            if (!text.empty())
                entry30.rating = text;
        }
        if (entry30.ratingDescriptionStrref > 0)
        {
            text = *LocString(entry30.ratingDescriptionStrref).GetText();
            if (!text.empty())
                entry30.ratingDescription = text;
        }
        if (entry30.urlStrref > 0)
        {
            text = *LocString(entry30.urlStrref).GetText();
            if (!text.empty())
                entry30.url = text;
        }
        if (entry30.publisherStrref > 0)
        {
            text = *LocString(entry30.publisherStrref).GetText();
            if (!text.empty())
                entry30.publisher = text;
        }
    }
    if (entry30.image.empty())
        out_record->image.Assign(L"DefaultAddIn");
    else
        out_record->image = entry30.image.Trim(L"\t\n ");
    out_record->extendedModuleUid = entry30.extendedModuleUid.Trim(L"\t\n ");
    out_record->title = entry30.title.Trim(L"\t\n ");
    out_record->description = entry30.description.Trim(L"\t\n ");
    out_record->rating = entry30.rating.Trim(L"\t\n ");
    out_record->ratingDescription = entry30.ratingDescription.Trim(L"\t\n ");
    out_record->url = entry30.url.Trim(L"\t\n ");
    out_record->releaseDate = entry30.releaseDate.Trim(L"\t\n ");
    out_record->version = entry30.version;
    out_record->gameVersion = entry30.gameVersion;
    out_record->publisher = entry30.publisher;
    out_record->addInType = entry30.type.WideToLongSigned();
    out_record->enabled = entry30.enabled;
    out_record->addInState = entry30.addInState;
    out_record->isBioWare = entry30.isBioWare;
    out_record->requiresAuthorization = entry30.requiresAuthorization;
    out_record->titleEnUs = entry30.titleEnUs;
    out_record->titleFrFr = entry30.titleFrFr;
    out_record->titleItIt = entry30.titleItIt;
    out_record->titleDeDe = entry30.titleDeDe;
    out_record->titleEsEs = entry30.titleEsEs;
    out_record->titlePlPl = entry30.titlePlPl;
    out_record->titleRuRu = entry30.titleRuRu;
    out_record->titlePseudo = entry30.titlePseudo;
    out_record->titleCsCz = entry30.titleCsCz;
    out_record->titleHuHu = entry30.titleHuHu;
    for (unsigned i = 0; i < entry30.prereqs.size(); ++i)
        out_record->prerequisites.push_back(entry30.prereqs[i]);
    if (!entry30.xmlFormat)
        SetModuleTalkTable(name, out_record->sortKey, false);
}

// FUNCTION: 0x005F40B0 ECBase::ECDynArray<AddInsManager::AddInEntry>::ECDynArray(unsigned int)

// FUNCTION: 0x005F4610
bool AddInsManager::ApplyChanges()
{
    if (g_rules != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        if (store != 0)
        {
            store->DeleteIndexedTables();
        }
    }

    if (g_ClientOptions != 0)
    {
        SetTextureQualitySources(g_ClientOptions->texturePack.Get());
    }

    ECBase::ECString locale(*g_ClientOptions->locale.GetValueAddress());
    ECBase::ECString coreStr(L"core");
    int priority = 9000;

    for (int i = (int)InlineSize() - 1; i >= 0; priority -= 7, --i)
    {
        if ((*this)[i].changed)
        {
            (*this)[i].changed = 0;

            ECBase::ECString name((*this)[i].uid);
            name.ReplaceAll(" ", "");
            ECBase::ECString coreName = name + L"_c";

            if ((*this)[i].enabled && (*this)[i].isGameVersionCompatible &&
                (((*this)[i].requiresAuthorization && (At(i))->authorized) || !(*this)[i].requiresAuthorization))
            {
                if (!IsLogSuppressed() && EngineServices::Get())
                {
                    ECBase::ECString *uid = &At(i)->uid;
                    ECLog::Log(EngineServices::GetLog(), L".\\AddInsManager.cpp", 206, 0x2e, L"Enabled AddIn: %s.",
                               uid->c_str());
                }

                if (!(At(i))->coreMounted)
                {
                    switch ((At(i))->addInType)
                    {
                    case 0:
                        ReleaseFolderSource((At(i))->uid);
                        AddFolderSource((At(i))->uid, (At(i))->uid + L"\\", priority, true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    case 1:
                    case 2:
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_DATA"), priority, true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_ENV"), priority, true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_AUDIO_SOUND"), priority - 1, true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_AUDIO_VO"), priority - 2, true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_LOCALE") + locale + L"\\", priority - 4,
                                        true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_PATCH"), priority - 5, true);
                        AddFolderSource((At(i))->uid, coreStr + FindAlias("CAMP_OVERRIDE"), priority - 6, true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    default:
                        break;
                    }
                    (At(i))->coreMounted = 1;
                }
            }
            else
            {
                if (!IsLogSuppressed() && EngineServices::Get())
                {
                    ECLog::Log(EngineServices::GetLog(), L".\\AddInsManager.cpp", 245, 0x2e, L"Disabled AddIn: %s.",
                               (*this)[i].uid.c_str());
                }

                switch ((*this)[i].addInType)
                {
                case 0:
                    if ((*this)[i].coreMounted)
                    {
                        g_tlkTable->UnloadFile(coreName);
                        ReleaseFolderSource((*this)[i].uid);
                        AddFolderSource((*this)[i].uid, (*this)[i].uid + L"\\", priority, false);
                        (*this)[i].coreMounted = 0;
                    }
                    break;
                case 1:
                case 2:
                    (At(i))->i164--;
                    if ((At(i))->i164 <= 0)
                    {
                        (At(i))->i164 = 0;
                        g_tlkTable->UnloadFile(name);
                    }

                    if ((At(i))->coreMounted)
                    {
                        g_tlkTable->UnloadFile(coreName);
                        ECBase::ECString corePath = (At(i))->uid + L"\\" + "core";
                        ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                        (At(i))->coreMounted = 0;
                    }

                    if ((At(i))->moduleMounted)
                    {
                        ECBase::ECString modPath = (At(i))->uid + L"\\" + "module";
                        ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                        ReleaseFolderSource(modPath + L"\\");
                        (At(i))->moduleMounted = 0;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (g_rules != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        if (store != 0)
        {
            store->Load();
            if (EclipseGame::Get() != 0)
            {
                EclipseGame::Get()->GetOnlineFeatures()->InitializeOfflineAchievements();
            }
        }
    }

    if (g_clientExoApp != 0)
    {
        g_clientExoApp->moduleInfos.GetValueAddress()->DeleteAll(false);
        CClientExoApp *app = g_clientExoApp;
        app->RefreshModuleInfoList(app->moduleInfos.GetValueAddress());
        g_clientExoApp->moduleInfos.NotifyObservers();
    }

    return true;
}

// FUNCTION: 0x005F5B10
int AddInsManager::ClassifyAddInFiles(ECBase::ECDynArray<ECBase::ECString> *out1,
                                      ECBase::ECDynArray<ECBase::ECString> *out2,
                                      ECBase::ECDynArray<ECBase::ECString> *out3,
                                      ECBase::ECDynArray<ECBase::ECString> *out4)
{
    unsigned int i;
    out1->Clear(false);
    out2->Clear(false);
    out4->Clear(false);
    ECBase::ECDynArray<AddInPair> files(0);
    SaveGame *sg = g_clientExoApp->saveGame;
    sg->LoadAddInNames(&files);
    ECBase::ECString tmp;
    unsigned int count = files.InlineSize();
    for (i = 0; i < count; ++i)
    {
        ECBase::ECString name(files[i].first);
        AddInRecord rec;
        rec.uid = name;
        if (!ContainsAddInRecord(rec))
        {
            out1->push_back(files[i].second);
        }
        else
        {
            int idx = IndexOfAddInRecord(rec);
            if (!(*this)[idx].enabled)
            {
                out2->push_back(files[i].second);
                out3->push_back(files[i].first);
            }
            if ((*this)[idx].requiresAuthorization && !(*this)[idx].authorized)
            {
                out4->push_back(files[i].second);
            }
        }
    }
    return AreAllClassified(out4->InlineSize(), out1->InlineSize() + out2->InlineSize());
}

// FUNCTION: 0x005F5F40
void AddInsManager::EnableAddIn(const ECBase::ECString &name, unsigned char recurse, unsigned char noApply)
{
    if (!noApply && g_clientExoApp)
    {
        ModuleResourceManager *manager = g_clientExoApp->moduleResourceManager;
        if (manager)
            manager->UnloadModuleResources();
    }

    for (unsigned i = 0; i < GetCount(); ++i)
    {
        AddInRecord &record = (*this)[i];
        if (record.uid.ToLowerAscii() == name.ToLowerAscii())
        {
            if (!record.enabled && record.isGameVersionCompatible)
            {
                record.changed = true;
                record.enabled = true;
            }
            if (recurse == 1)
            {
                for (unsigned j = 0; j < record.prerequisites.size(); ++j)
                {
                    EnableAddIn(record.prerequisites[j].microContentId, 1, 1);
                }
            }
        }
    }

    if (!noApply)
        ApplyChanges();
    if (EclipseGame::Get())
    {
        ECBase::ECString detail = name.Left(13);
        detail.append(L"/1");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, detail, 0);
    }
}

// FUNCTION: 0x005F6190
void AddInsManager::Disable(const ECBase::ECString &name, unsigned char recurse, unsigned char noApply)
{
    if (!noApply && g_clientExoApp)
    {
        ModuleResourceManager *manager = g_clientExoApp->moduleResourceManager;
        if (manager)
            manager->UnloadModuleResources();
    }
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].uid.ToLowerAscii() == name.ToLowerAscii())
        {
            if ((*this)[i].enabled)
            {
                (*this)[i].changed = true;
                (*this)[i].enabled = false;
            }
            if (recurse == 1)
            {
                for (unsigned j = 0; j < GetCount(); ++j)
                {
                    for (unsigned k = 0; k < (*this)[j].prerequisites.size(); ++k)
                    {
                        if ((*this)[j].prerequisites[k].microContentId.ToLowerAscii() == name.ToLowerAscii())
                            Disable((*this)[j].uid, 1, 1);
                    }
                }
            }
        }
    }
    if (!noApply)
        ApplyChanges();
    if (EclipseGame::Get())
    {
        ECBase::ECString detail = name.Left(13);
        detail.append(L"/0");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, detail, 0);
    }
}

// FUNCTION: 0x005F65C0
bool AddInsManager::ParseAddInItem(const TiXmlNode *node)
{
    bool result = false;
    if (node)
    {
        entry30.title = ReadLocalizedText(node->FirstChildElement("Title"));
        entry30.description = ReadLocalizedText(node->FirstChildElement("Description"));
        entry30.rating = ReadLocalizedText(node->FirstChildElement("Rating"));
        entry30.ratingDescription = ReadLocalizedText(node->FirstChildElement("RatingDescription"));
        entry30.url = ReadLocalizedText(node->FirstChildElement("URL"));
        entry30.publisher = ReadLocalizedText(node->FirstChildElement("Publisher"));
        const TiXmlElement *title = node->FirstChildElement("Title");
        if (title)
        {
            const TiXmlElement *child = title->FirstChildElement("en-us");
            if (child && child->ToElement())
            {
                entry30.titleEnUs.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("fr-fr");
            if (child && child->ToElement())
            {
                entry30.titleFrFr.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("it-it");
            if (child && child->ToElement())
            {
                entry30.titleItIt.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("de-de");
            if (child && child->ToElement())
            {
                entry30.titleDeDe.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("es-es");
            if (child && child->ToElement())
            {
                entry30.titleEsEs.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("pl-pl");
            if (child && child->ToElement())
            {
                entry30.titlePlPl.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("ru-ru");
            if (child && child->ToElement())
            {
                entry30.titleRuRu.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("pseudo");
            if (child && child->ToElement())
            {
                entry30.titlePseudo.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("cs-cz");
            if (child && child->ToElement())
            {
                entry30.titleCsCz.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("hu-hu");
            if (child && child->ToElement())
            {
                entry30.titleHuHu.AssignUtf8(child->ToElement()->GetText());
            }
        }
        const TiXmlNode *child;
        child = node->FirstChild("Image");
        if (child && child->ToElement())
        {
            entry30.image = child->ToElement()->GetText();
        }
        child = node->FirstChild("ReleaseDate");
        if (child && child->ToElement())
        {
            entry30.releaseDate = child->ToElement()->GetText();
            Online::ParseReleaseDate(entry30.releaseDate);
        }
        child = node->FirstChild("Version");
        if (child && child->ToElement())
        {
            entry30.version = child->ToElement()->GetText();
        }
        child = node->FirstChild("GameVersion");
        if (child && child->ToElement())
        {
            entry30.gameVersion = child->ToElement()->GetText();
        }
        child = node->FirstChild("Type");
        if (child && child->ToElement())
        {
            entry30.type = child->ToElement()->GetText();
        }
        const TiXmlElement *list = node->FirstChildElement("PrereqList");
        if (list)
        {
            for (const TiXmlElement *item = list->FirstChildElement("PrereqItem"); item;
                 item = item->NextSiblingElement("PrereqItem"))
            {
                const TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && strcmp(value, "PrereqItem") == 0)
                {
                    ParsePrereqItem(attr, item);
                }
            }
        }
        result = true;
    }
    return result;
}

// FUNCTION: 0x005F6C30
bool AddInsManager::ParseAddInItemWithStrref(const TiXmlNode *node)
{
    bool result = false;
    if (node)
    {
        ECBase::ECString unused;
        const TiXmlElement *e;
        const TiXmlNode *n;

        e = node->FirstChildElement("Title");
        if (e && e->Attribute("strref"))
        {
            entry30.titleStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("Title");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.title = temp;
        }

        e = node->FirstChildElement("Description");
        if (e && e->Attribute("strref"))
        {
            entry30.descriptionStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("Description");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.description = temp;
        }

        n = node->FirstChild("Image");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.image = temp;
        }

        e = node->FirstChildElement("Rating");
        if (e && e->Attribute("strref"))
        {
            entry30.ratingStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("Rating");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.rating = temp;
        }

        e = node->FirstChildElement("RatingDescription");
        if (e && e->Attribute("strref"))
        {
            entry30.ratingDescriptionStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("RatingDescription");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.ratingDescription = temp;
        }

        e = node->FirstChildElement("URL");
        if (e && e->Attribute("strref"))
        {
            entry30.urlStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("URL");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.url = temp;
        }

        n = node->FirstChild("ReleaseDate");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.releaseDate = temp;
        }

        n = node->FirstChild("Version");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.version = temp;
        }

        n = node->FirstChild("GameVersion");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.gameVersion = temp;
        }

        e = node->FirstChildElement("Publisher");
        if (e && e->Attribute("strref"))
        {
            entry30.publisherStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("Publisher");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.publisher = temp;
        }

        n = node->FirstChild("Type");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.type = temp;
        }

        e = node->FirstChildElement("PrereqList");
        if (e)
        {
            for (e = e->FirstChildElement("PrereqItem"); e; e = e->NextSiblingElement("PrereqItem"))
            {
                const TiXmlAttribute *attr = e->FirstAttribute();
                const char *name = e->Value();
                if (name && strcmp(name, "PrereqItem") == 0)
                {
                    ParsePrereqItemWithStrref(attr);
                }
            }
        }
        result = true;
    }
    return result;
}

// FUNCTION: 0x005F8AF0
AddInsManager::~AddInsManager()
{
}

// FUNCTION: 0x005F8CD0 ECBase::ECDynArray<AddInRecord>::ECDynArray(unsigned int)

// FUNCTION: 0x005F8D50 ECBase::ECDynArray<AddInRecord>::Clear(bool)

// FUNCTION: 0x005F8E50 ECBase::ECDynArray<AddInXmlEntry>::ECDynArray(unsigned int)

// FUNCTION: 0x005F8ED0 ECBase::ECDynArray<AddInXmlEntry>::Clear(bool)

// FUNCTION: 0x005F8FD0
AddInsManager::AddInsManager() : ECBase::ECDynArray<AddInRecord>(0), records10(0), entries20(0)
{
    hasCompletedAddInLoad = 0;
    isAddInsXmlDirty = 0;
    addInsXmlMutex = 0;
    addInsXmlMutex = CreateMutexW(0, 0, L"DragonAgeAddInsXML");
}

// FUNCTION: 0x005F9070
void AddInsManager::ReleaseAllResources()
{
    ECBase::ECString locale;
    ECBase::ECString texQuality("high");

    if (g_ClientOptions != 0)
    {
        locale = *g_ClientOptions->locale.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2)
        {
            texQuality = "medium";
        }
    }

    for (int i = (int)InlineSize() - 1; i >= 0; --i)
    {
        ReleaseFolderSource((*this)[i].uid);
        if ((*this)[i].enabled && ((*this)[i].addInType == 2 || (*this)[i].addInType == 1))
        {
            ECBase::ECString tlkName = (*this)[i].uid.ToLowerAscii();
            tlkName.ReplaceAll(" ", "");
            g_tlkTable->UnloadFile(tlkName);

            if ((*this)[i].coreMounted)
            {
                ECBase::ECString coreTlk = (*this)[i].uid + L"_c";
                g_tlkTable->UnloadFile(coreTlk);

                ECBase::ECString corePath = (*this)[i].uid + L"\\" + "core";
                ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                (*this)[i].coreMounted = 0;
            }

            if ((*this)[i].moduleMounted)
            {
                ECBase::ECString modPath = (*this)[i].uid + L"\\" + "module";
                ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                ReleaseFolderSource(modPath + L"\\");
                (*this)[i].moduleMounted = 0;
            }
        }

        ECBase::ECString texPath(L"core");
        texPath = texPath + "\\" + L"textures" + "\\";
        ReleaseFolderSource((*this)[i].uid + "\\" + texPath + L"patch_" + texQuality);
        ReleaseFolderSource((*this)[i].uid + "\\" + texPath + texQuality);
    }

    entries20.Clear(false);
    CloseHandle(addInsXmlMutex);
}

// FUNCTION: 0x005FA090
bool AddInsManager::SaveAddInsXml()
{
    using ECBase::ECString;
    bool result = false;
    ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"AddIns.xml";
    TiXmlDocument doc;
    FILE *file = _wfopen(path.c_str(), L"rb");
    if (file)
    {
        result = doc.LoadFile(file, TIXML_ENCODING_UNKNOWN);
        fclose(file);
        if (result)
        {
            TiXmlElement *root = doc.FirstChildElement();
            if (!root || strcmp(root->Value(), "AddInsList") != 0)
            {
                ECString diagnostic(L"SaveAddIns() not a valid AddIns.xml file. Must begin with AddInsList element.");
                return false;
            }
            ECString unused;
            for (unsigned i = 0; i < entries20.size(); ++i)
            {
                for (TiXmlElement *node = root->FirstChildElement("AddInItem"); node;
                     node = node->NextSiblingElement("AddInItem"))
                {
                    TiXmlElement *element = node->ToElement();
                    if (element)
                    {
                        ECString uid(element->Attribute("UID"));
                        if (uid == entries20[i].uid)
                        {
                            root->RemoveChild(element);
                            break;
                        }
                    }
                }
            }
            entries20.Clear(false);
            for (root = root->FirstChildElement("AddInItem"); root; root = root->NextSiblingElement("AddInItem"))
            {
                TiXmlElement *element = root->ToElement();
                if (element)
                {
                    ECString uid(element->Attribute("UID"));
                    for (unsigned i = 0; i < GetCount(); ++i)
                    {
                        if (uid == (*this)[i].uid)
                        {
                            if ((*this)[i].enabled)
                                element->SetAttribute("Enabled", 1);
                            else
                                element->SetAttribute("Enabled", 0);
                            break;
                        }
                    }
                }
            }
            file = _wfopen(path.c_str(), L"wb");
            if (!file || !doc.SaveFile(file))
            {
                ECString diagnostic(L"SaveAddIns() : Failed to save AddIns.xml file.");
                result = false;
            }
            if (file)
                fclose(file);
        }
    }
    return result;
}

// FUNCTION: 0x005FA590
bool AddInsManager::AddParsedEntry()
{
    AddInRecord rec;
    ToAddInRecord(&rec);
    if (!IsComplete())
    {
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    bool flagA = false;
    bool flagB = false;
    bool flagC = false;
    FindAddInFolder(entry30.uid, &flagA, &flagB, &flagC);
    if (!flagA)
    {
        entries20.push_back(entry30);
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    if (!flagB)
    {
        rec.enabled = false;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *game = EclipseGame::Get();
        OnlineFeatures *of = game->GetOnlineFeatures();
        if (of->offerMgr != 0)
        {
            ECBase::ECDynArray<Offer> *list = of->offerMgr->GetOfferList();
            if (list != 0)
            {
                unsigned int i = 0;
                if (list->size() > 0)
                {
                    do
                    {
                        if (list->At(i)->contentId.EqualsNoCase(rec.uid))
                        {
                            rec.authorized = true;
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

// FUNCTION: 0x005FA730
void AddInsManager::WriteAddInsXmlIfDirty()
{
    if (isAddInsXmlDirty)
    {
        if (TryLock())
        {
            SaveAddInsXml();
            Unlock();
            isAddInsXmlDirty = false;
        }
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x005FA760
bool AddInsManager::LoadAddIns()
{
    bool result = false;
    ECBase::ECDynArray<AddInEntry> saved;
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        AddInEntry entry;
        entry.uid = (*this)[i].uid;
        entry.moduleMountRefCount = (*this)[i].i164;
        entry.rootSourceMountCount = (*this)[i].rootSourceMountCount;
        entry.textureQuality = (*this)[i].i178;
        entry.changed = (*this)[i].changed;
        entry.coreMounted = (*this)[i].coreMounted;
        entry.moduleMounted = (*this)[i].moduleMounted;
        entry.hasBeenSeen = (*this)[i].detailsViewed;
        saved.push_back(entry);
    }
    Clear(false);
    records10.Clear(false);
    entries20.Clear(false);

    ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"AddIns.xml";
    TiXmlDocument document;
    FILE *file = _wfopen(path.c_str(), L"rb");
    if (file)
    {
        result = document.LoadFile(file, TIXML_ENCODING_UNKNOWN);
        fclose(file);
    }
    if (result)
    {
        TiXmlElement *root = document.FirstChildElement();
        if (!root || strcmp(root->Value(), "AddInsList") != 0)
        {
            ECString error(L"LoadAddIns() not a valid AddIns.xml file. Must begin with AddInsList element.");
            return false;
        }
        for (const TiXmlElement *item = root->FirstChildElement("AddInItem"); item;
             item = item->NextSiblingElement("AddInItem"))
        {
            ResetWorkingEntry();
            const TiXmlElement *element = item->ToElement();
            if (element)
            {
                ECString value;
                entry30.uid = element->Attribute("UID");
                value = element->Attribute("ExtendedModuleUID");
                if (value.empty())
                {
                    value = element->Attribute("ExtendedModuleName");
                    if (value.empty())
                        value = element->Attribute("ModuleName");
                }
                entry30.extendedModuleUid = value;
                value = element->Attribute("Priority");
                if (!value.empty())
                    entry30.priority = atoi(value.ToNarrow().c_str());
                value = element->Attribute("Enabled");
                if (!value.empty())
                {
                    int enabled = atoi(value.ToNarrow().c_str());
                    entry30.enabled = enabled != 0;
                }
                value = element->Attribute("State");
                if (!value.empty())
                    entry30.addInState = atoi(value.ToNarrow().c_str());
                value = element->Attribute("BioWare");
                if (!value.empty() && atoi(value.ToNarrow().c_str()) != 0)
                    entry30.isBioWare = true;
                value = element->Attribute("RequiresAuthorization");
                if (!value.empty() && atoi(value.ToNarrow().c_str()) != 0)
                    entry30.requiresAuthorization = true;
                ECString format(element->Attribute("Format"));
                entry30.xmlFormat = format.WideToLongSigned();
                if (!entry30.xmlFormat)
                    result = ParseAddInItemWithStrref(element);
                else
                    result = ParseAddInItem(element);
            }
            AddParsedEntry();
        }
    }
    else if (!IsLogSuppressed() && EngineServices::Get())
    {
        ECLog::Log(EngineServices::GetLog(), L".\\AddInsManager.cpp", 0x4d9, 0x2e,
                   L"LoadAddIns() : Unable to read file '%s'!", path.c_str());
    }

    std::sort(begin(), end(), AddInRecordPriorityLess());
    int priority = 9000;
    for (int i = static_cast<int>(size()) - 1; i >= 0; --i)
    {
        for (int j = static_cast<int>(saved.size()) - 1; j >= 0; --j)
        {
            if ((*this)[i].uid.EqualsNoCase(saved[j].uid))
            {
                (*this)[i].i164 = saved[j].moduleMountRefCount;
                (*this)[i].rootSourceMountCount = saved[j].rootSourceMountCount;
                (*this)[i].changed = saved[j].changed;
                (*this)[i].i178 = saved[j].textureQuality;
                (*this)[i].coreMounted = saved[j].coreMounted;
                (*this)[i].moduleMounted = saved[j].moduleMounted;
                (*this)[i].detailsViewed = saved[j].hasBeenSeen;
                saved.RemoveAt(j);
                break;
            }
        }
        if ((*this)[i].rootSourceMountCount <= 0)
        {
            AddFolderSource((*this)[i].uid, L"\\", priority, false);
            ++(*this)[i].rootSourceMountCount;
            ResolveAddInImageName(i);
        }
        priority -= 7;
        (*this)[i].CheckGameVersion();
        if (!(*this)[i].isGameVersionCompatible)
            (*this)[i].enabled = false;
    }
    hasCompletedAddInLoad = true;
    return result;
}

// FUNCTION: 0x00AD03A0 `dynamic initializer for 'g_addInsManager''
// FUNCTION: 0x00AD03C0 `dynamic initializer for 'ECBase::ECDynArray<AddInXmlEntry>::s_default''
// FUNCTION: 0x00AD6490 `dynamic atexit destructor for 'ECBase::ECDynArray<AddInXmlEntry>::s_default''
// FUNCTION: 0x00AD64A0 `dynamic atexit destructor for 'g_addInsManager''
