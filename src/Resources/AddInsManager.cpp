#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "GdaStore.h"
#include "ModuleResourceManager.h"
#include "Stub.h"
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
#include "TiXmlDocument.h"
#include "ECResMan/ResMan.h"
#include <windows.h>
#include "AddInRecord.h"
#include "AddInXmlEntry.h"
#include "CClientOptions.h"
#include "SaveGame.h"
#include <utility>

typedef std::pair<ECBase::ECString, ECBase::ECString> AddInPair;

template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &_Val);
template <> void std::vector<AddInPair>::_Tidy();

static __forceinline int AreAllClassified(unsigned pending, unsigned failed)
{
    return !(failed + pending);
}

__forceinline bool operator==(const AddInRecord &a, const AddInRecord &b)
{
    return const_cast<AddInRecord &>(a).UidEqualsNoCase(const_cast<AddInRecord *>(&b));
}

extern CRules *g_rules;
extern CClientExoApp *g_clientExoApp;
extern CTlkTable *g_tlkTable;
extern CClientOptions *g_ClientOptions;

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &dateText);
}

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        ::operator delete(rep_);
    }
}

inline TiXmlDocument::~TiXmlDocument()
{
}

static __forceinline void AssignPrereqText(ECBase::ECString &field, const ECBase::ECString &value)
{
    field = value;
}

static __forceinline void ReportInvalidPrereq()
{
    ECBase::ECString message;
    ECBase::ECString::Format(&message, L"AddIns.xml : Invalid attribute data found in PrereqItem");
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
    ReplaceAllStr(lower, " ", "");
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
        bool ok = ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                       "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\")) == 1;
        if (!ok)
        {
            ok =
                ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" +
                                                     "module" + L"\\" + "data" + L"\\" + "talktables" + L"\\")) == 1;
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
        if ((*this)[i].field15d)
        {
            if ((*this)[i].i178 != desired && (*this)[i].b177)
            {
                int type = static_cast<AddInRecord *>(At(i))->pad150;
                switch (type)
                {
                case 0: {
                    ECBase::ECString path(L"core");
                    path = path + "\\" + L"textures" + "\\";
                    ReleaseFolderSource(static_cast<AddInRecord *>(At(i))->w1c + "\\" + path + L"patch_" + previous);
                    ReleaseFolderSource(static_cast<AddInRecord *>(At(i))->w1c + "\\" + path + previous);
                    AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, path + current + L"\\", priority, true);
                    AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, path + L"patch_" + current + L"\\",
                                    priority, true);
                    static_cast<AddInRecord *>(At(i))->i178 = desired;
                    break;
                }
                default:
                    switch (static_cast<unsigned int>(type - 1))
                    {
                    case 0:
                    case 1: {
                        ECBase::ECString path(L"core");
                        path = path + "\\" + L"textures" + "\\";
                        ReleaseFolderSource(static_cast<AddInRecord *>(At(i))->w1c + "\\" + path + L"patch_" +
                                            previous);
                        ReleaseFolderSource(static_cast<AddInRecord *>(At(i))->w1c + "\\" + path + previous);
                        AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, path + current + L"\\", priority, true);
                        AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, path + L"patch_" + current + L"\\",
                                        priority, true);
                        static_cast<AddInRecord *>(At(i))->i178 = desired;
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
            ReleaseFolderSource((*this)[i].w1c + "\\" + path + L"patch_" + previous);
            ReleaseFolderSource((*this)[i].w1c + "\\" + path + previous);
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
        if ((*this)[i].field15d && (*this)[i].pad150 == 2 && (*this)[i].w1c.ToLowerAscii() == lower)
            return true;
    }
    return false;
}

// FUNCTION: 0x005EF260
bool AddInsManager::IsEnabled(ECBase::ECString *uid)
{
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].w1c.ToLowerAscii() == uid->ToLowerAscii())
            return (*this)[i].field15d;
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
            // Reload the first entry after checking the array bounds.
            AddInRecord *entry =
                i < InlineSize() ? static_cast<AddInRecord *volatile &>(RawFirstRef()) + i : &s_default;
            if (entry->w1c.EqualsNoCase(uid))
            {
                result = i < InlineSize() ? static_cast<AddInRecord *volatile &>(RawFirstRef()) + i : &s_default;
            }
            ++i;
        } while (i < GetCount());
    }
    return result;
}

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const ECBase::ECString &uid)
{
    for (unsigned int index = 0; index < GetCount(); ++index)
    {
        const AddInRecord &record = (*this)[index];
        if (record.w1c.ToLowerAscii() == uid.ToLowerAscii())
        {
            return record.v294.size() > 0;
        }
    }
    return false;
}

// FUNCTION: 0x005F0A90
void AddInsManager::FindAddInFolder(const ECBase::ECString &name, bool *found, bool *hasFiles, bool *isBuildAddIn)
{
    *found = false;
    *hasFiles = false;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"ADDINS")) + name;
    *isBuildAddIn = false;

    WIN32_FIND_DATAW data;
    HANDLE handle = FindFirstFileW(path.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        DWORD error = 0;
        while (error != ERROR_NO_MORE_FILES)
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                const_cast<ECBase::ECString &>(name).EqualsNoCase(data.cFileName))
            {
                *found = true;
                FindClose(handle);
                path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"ADDINS")) + name +
                       L"\\" + static_cast<const ECBase::ECString &>("*");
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

    path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"BUILD_ADDINS")) + name;
    handle = FindFirstFileW(path.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        DWORD error = 0;
        while (error != ERROR_NO_MORE_FILES)
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                const_cast<ECBase::ECString &>(name).EqualsNoCase(data.cFileName))
            {
                *found = true;
                *isBuildAddIn = true;
                FindClose(handle);
                path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"BUILD_ADDINS")) +
                       name + L"\\" + static_cast<const ECBase::ECString &>("*");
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
                if ((*this)[i].w1c.ToLowerAscii() == uid->ToLowerAscii())
                {
                    quiet |= !(*this)[i].b160;
                    (*this)[i].b160 = true;
                    (*this)[i].b15e = true;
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
        changed |= reinterpret_cast<bool &>((*this)[i].b160);
        (*this)[i].b160 = false;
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
        bool failed = !ECResMan::Manager()->HasResource(static_cast<AddInRecord *>(At(index))->w70 + L".dds");
        if (failed)
        {
            failed = !ECResMan::Manager()->HasResource(static_cast<AddInRecord *>(At(index))->w70 + L".png");
            if (failed)
            {
                static_cast<AddInRecord *>(At(index))->w70.Assign(L"DefaultAddIn");
            }
        }
    }
}

// FUNCTION: 0x005F1530
ECBase::ECString AddInsManager::ReadLocalizedText(TiXmlElement *node)
{
    ECBase::ECString result(L"");
    ECBase::ECString lang;
    if (g_ClientOptions)
    {
        lang = *g_ClientOptions->attr118.GetValueAddress();
        lang = lang.ToLowerAscii();
        if (node)
        {
            TiXmlElement *child = node->FirstChildElement(lang.ToNarrow().c_str());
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
    ECBase::ECString path =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"AddIns.xml";
    TiXmlDocument doc(path.ToNarrow().c_str());
    doc.Parse("<?xml version=\"1.0\" encoding=\"utf-8\" ?>\n<!--   AddIn "
              "information -->\n<AddInsList>\n</AddInsList>",
              0, 0);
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
    return (int)(it - begin());
}

// FUNCTION: 0x005F1A70
template <> void ECBase::ECDynArray<PrereqItem>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x005F1BC0
void AddInsManager::ResetWorkingEntry()
{
    entry30.w0 = "";
    entry30.w1 = "";
    entry30.titleStrref = 0;
    entry30.w2 = "";
    entry30.descriptionStrref = 0;
    entry30.w3 = "";
    entry30.ratingStrref = 0;
    entry30.w4 = "";
    entry30.w5 = "";
    entry30.ratingDescriptionStrref = 0;
    entry30.w6 = "";
    entry30.urlStrref = 0;
    entry30.w7 = "";
    entry30.w8 = "";
    entry30.w9 = "";
    entry30.w10 = "";
    entry30.publisherStrref = 0;
    entry30.w11 = "";
    entry30.w12 = "-1";
    entry30.xmlFormat = 0;
    entry30.unk16C = -1;
    entry30.priority = -1;
    entry30.unk174 = 0;
    entry30.isBioWare = false;
    entry30.requiresAuthorization = false;
    entry30.enabled = false;
    while (!entry30.prereqs.empty())
    {
        entry30.prereqs.RemoveAt(0);
    }
}

// FUNCTION: 0x005F1F10
template <> void ECBase::ECDynArray<AddInsManager::AddInEntry>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x005F33F0
void AddInsManager::CollectEnabledAddInNames(const ECBase::ECString &filter, unsigned char decorate,
                                             std::vector<ECBase::ECString> &names)
{
    ECBase::ECString lower = filter.ToLowerAscii();
    for (unsigned int i = 0; i < GetCount(); ++i)
    {
        if ((*this)[i].field15d && (*this)[i].pad150 == 1 && (*this)[i].w00.ToLowerAscii() == lower)
        {
            ECBase::ECString uid = (*this)[i].w1c.ToLowerAscii();
            if (decorate)
            {
                ReplaceAllStr(uid, " ", "");
            }
            if (!uid.empty())
            {
                names.push_back(uid);
            }
        }
    }
}

// FUNCTION: 0x005F3690
void AddInsManager::ParsePrereqItem(NXU::TiXmlAttribute *first_attribute, TiXmlElement *element)
{
    PrereqItem item;
    unsigned flags = 0;
    if (first_attribute != 0)
    {
        do
        {
            const char *name = first_attribute->name.data();
            const char *text = first_attribute->value.data();
            if (strcmp(name, "ProductID") == 0)
            {
                item.unk1c = atol(text);
                flags |= 1;
            }
            else if (strcmp(name, "microContentID") == 0)
            {
                AssignPrereqText(item.w00, text);
                flags |= 2;
            }
            else if (strcmp(name, "Title") == 0)
            {
                AssignPrereqText(item.w24, text);
                const ECBase::ECString &loc = ReadLocalizedText(element);
                if (!loc.empty())
                {
                    item.w24 = loc;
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
    ReportInvalidPrereq();
}

// FUNCTION: 0x005F38C0
void AddInsManager::ParsePrereqItemWithStrref(NXU::TiXmlAttribute *first_attribute)
{
    PrereqItem item;
    unsigned flags = 0;
    NXU::TiXmlAttribute *&attr = first_attribute;
    if (first_attribute != 0)
    {
        do
        {
            const char *name = attr->name.data();
            const char *text = attr->value.data();
            if (strcmp(name, "ProductID") == 0)
            {
                item.unk1c = atol(text);
                flags |= 1;
            }
            else if (strcmp(name, "microContentID") == 0)
            {
                AssignPrereqText(item.w00, text);
                flags |= 2;
            }
            else if (strcmp(name, "strref") == 0)
            {
                item.unk20 = atol(text);
                flags |= 4;
            }
            else if (strcmp(name, "Title") == 0)
            {
                AssignPrereqText(item.w24, text);
                flags |= 8;
            }
            else
            {
                flags |= 0x10;
            }
            attr = attr->Next();
        } while (attr != 0);
        if (flags == 0xf)
        {
            entry30.prereqs.push_back(item);
            return;
        }
    }
    ReportInvalidPrereq();
}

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

    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    ECBase::ECString coreStr(L"core");
    int priority = 9000;

    for (int i = (int)InlineSize() - 1; i >= 0; priority -= 7, --i)
    {
        if ((*this)[i].b16c)
        {
            (*this)[i].b16c = 0;

            ECBase::ECString name((*this)[i].w1c);
            ReplaceAllStr(name, " ", "");
            ECBase::ECString coreName = name + L"_c";

            if ((*this)[i].field15d && (*this)[i].b177 &&
                (((*this)[i].b15e && ((AddInRecord *)At(i))->b15f) || !(*this)[i].b15e))
            {
                if (!Stub::ReturnFalse() && EngineServices::Get())
                {
                    ECBase::ECString *uid = &((AddInRecord *)At(i))->w1c;
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\AddInsManager.cpp", 206, 0x2e,
                               L"Enabled AddIn: %s.", uid->c_str());
                }

                if (!((AddInRecord *)At(i))->b175)
                {
                    switch (((AddInRecord *)At(i))->pad150)
                    {
                    case 0:
                        ReleaseFolderSource(((AddInRecord *)At(i))->w1c);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, ((AddInRecord *)At(i))->w1c + L"\\", priority,
                                        true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    case 1:
                    case 2:
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_DATA"), priority, true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_ENV"), priority, true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_AUDIO_SOUND"),
                                        priority - 1, true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_AUDIO_VO"), priority - 2,
                                        true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c,
                                        coreStr + FindAlias("CAMP_LOCALE") + locale + L"\\", priority - 4, true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_PATCH"), priority - 5,
                                        true);
                        AddFolderSource(((AddInRecord *)At(i))->w1c, coreStr + FindAlias("CAMP_OVERRIDE"), priority - 6,
                                        true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    default:
                        break;
                    }
                    ((AddInRecord *)At(i))->b175 = 1;
                }
            }
            else
            {
                if (!Stub::ReturnFalse() && EngineServices::Get())
                {
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\AddInsManager.cpp", 245, 0x2e,
                               L"Disabled AddIn: %s.", (*this)[i].w1c.c_str());
                }

                switch ((*this)[i].pad150)
                {
                case 0:
                    if ((*this)[i].b175)
                    {
                        g_tlkTable->UnloadFile(coreName);
                        ReleaseFolderSource((*this)[i].w1c);
                        AddFolderSource((*this)[i].w1c, (*this)[i].w1c + L"\\", priority, false);
                        (*this)[i].b175 = 0;
                    }
                    break;
                case 1:
                case 2:
                    ((AddInRecord *)At(i))->i164--;
                    if (((AddInRecord *)At(i))->i164 <= 0)
                    {
                        ((AddInRecord *)At(i))->i164 = 0;
                        g_tlkTable->UnloadFile(name);
                    }

                    if (((AddInRecord *)At(i))->b175)
                    {
                        g_tlkTable->UnloadFile(coreName);
                        ECBase::ECString corePath = ((AddInRecord *)At(i))->w1c + L"\\" + "core";
                        ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                        ((AddInRecord *)At(i))->b175 = 0;
                    }

                    if (((AddInRecord *)At(i))->b176)
                    {
                        ECBase::ECString modPath = ((AddInRecord *)At(i))->w1c + L"\\" + "module";
                        ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                        ReleaseFolderSource(modPath + L"\\");
                        ((AddInRecord *)At(i))->b176 = 0;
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
        rec.w1c = name;
        if (!ContainsAddInRecord(rec))
        {
            out1->push_back(files[i].second);
        }
        else
        {
            int idx = IndexOfAddInRecord(rec);
            if (!(*this)[idx].field15d)
            {
                out2->push_back(files[i].second);
                out3->push_back(files[i].first);
            }
            if ((*this)[idx].b15e && !(*this)[idx].b15f)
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
        if (record.w1c.ToLowerAscii() == name.ToLowerAscii())
        {
            if (!record.field15d && record.unk177)
            {
                record.b16c = true;
                record.field15d = true;
            }
            if (recurse == 1)
            {
                for (unsigned j = 0; j < record.v294.size(); ++j)
                {
                    EnableAddIn(record.v294[j].w00, 1, 1);
                }
            }
        }
    }

    if (!noApply)
        ApplyChanges();
    if (EclipseGame::Get())
    {
        ECBase::ECString detail = const_cast<ECBase::ECString &>(name).Left(13);
        detail.append(L"/1");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, &detail, 0);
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
        if ((*this)[i].w1c.ToLowerAscii() == name.ToLowerAscii())
        {
            if ((*this)[i].field15d)
            {
                (*this)[i].b16c = true;
                (*this)[i].field15d = false;
            }
            if (recurse == 1)
            {
                for (unsigned j = 0; j < GetCount(); ++j)
                {
                    for (unsigned k = 0; k < (*this)[j].v294.size(); ++k)
                    {
                        if ((*this)[j].v294[k].w00.ToLowerAscii() == name.ToLowerAscii())
                            Disable((*this)[j].w1c, 1, 1);
                    }
                }
            }
        }
    }
    if (!noApply)
        ApplyChanges();
    if (EclipseGame::Get())
    {
        ECBase::ECString detail = const_cast<ECBase::ECString &>(name).Left(13);
        detail.append(L"/0");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, &detail, 0);
    }
}

// FUNCTION: 0x005F65C0
bool AddInsManager::ParseAddInItem(TiXmlNode *node)
{
    bool result = false;
    if (node)
    {
        entry30.w2 = ReadLocalizedText(node->FirstChildElement("Title"));
        entry30.w3 = ReadLocalizedText(node->FirstChildElement("Description"));
        entry30.w5 = ReadLocalizedText(node->FirstChildElement("Rating"));
        entry30.w6 = ReadLocalizedText(node->FirstChildElement("RatingDescription"));
        entry30.w7 = ReadLocalizedText(node->FirstChildElement("URL"));
        entry30.w11 = ReadLocalizedText(node->FirstChildElement("Publisher"));
        TiXmlElement *title = node->FirstChildElement("Title");
        if (title)
        {
            TiXmlElement *child;
            child = title->FirstChildElement("en-us");
            if (child && child->ToElement())
            {
                entry30.w13.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("fr-fr");
            if (child && child->ToElement())
            {
                entry30.w14.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("it-it");
            if (child && child->ToElement())
            {
                entry30.w15.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("de-de");
            if (child && child->ToElement())
            {
                entry30.w16.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("es-es");
            if (child && child->ToElement())
            {
                entry30.w17.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("pl-pl");
            if (child && child->ToElement())
            {
                entry30.w18.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("ru-ru");
            if (child && child->ToElement())
            {
                entry30.w19.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("pseudo");
            if (child && child->ToElement())
            {
                entry30.w20.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("cs-cz");
            if (child && child->ToElement())
            {
                entry30.w21.AssignUtf8(child->ToElement()->GetText());
            }
            child = title->FirstChildElement("hu-hu");
            if (child && child->ToElement())
            {
                entry30.w22.AssignUtf8(child->ToElement()->GetText());
            }
        }
        TiXmlNode *child;
        child = node->FirstChild("Image");
        if (child && child->ToElement())
        {
            entry30.w4 = static_cast<const ECBase::ECString &>(child->ToElement()->GetText());
        }
        child = node->FirstChild("ReleaseDate");
        if (child && child->ToElement())
        {
            entry30.w8 = static_cast<const ECBase::ECString &>(child->ToElement()->GetText());
            Online::ParseReleaseDate(entry30.w8);
        }
        child = node->FirstChild("Version");
        if (child && child->ToElement())
        {
            entry30.w9 = static_cast<const ECBase::ECString &>(child->ToElement()->GetText());
        }
        child = node->FirstChild("GameVersion");
        if (child && child->ToElement())
        {
            entry30.w10 = static_cast<const ECBase::ECString &>(child->ToElement()->GetText());
        }
        child = node->FirstChild("Type");
        if (child && child->ToElement())
        {
            entry30.w12 = static_cast<const ECBase::ECString &>(child->ToElement()->GetText());
        }
        TiXmlElement *list = node->FirstChildElement("PrereqList");
        if (list)
        {
            for (TiXmlElement *item = list->FirstChildElement("PrereqItem"); item;
                 item = item->NextSiblingElement("PrereqItem"))
            {
                const char *value = item->value.rep;
                NXU::TiXmlAttribute *attr = item->FirstAttribute();
                value += 8;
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
bool AddInsManager::ParseAddInItemWithStrref(TiXmlNode *node)
{
    bool result = false;
    if (node)
    {
        ECBase::ECString unused;
        TiXmlElement *e;
        TiXmlNode *n;

        e = node->FirstChildElement("Title");
        if (e && e->Attribute("strref"))
        {
            entry30.titleStrref = atol(e->Attribute("strref"));
        }
        n = node->FirstChild("Title");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w2 = temp;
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
            entry30.w3 = temp;
        }

        n = node->FirstChild("Image");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w4 = temp;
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
            entry30.w5 = temp;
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
            entry30.w6 = temp;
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
            entry30.w7 = temp;
        }

        n = node->FirstChild("ReleaseDate");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w8 = temp;
        }

        n = node->FirstChild("Version");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w9 = temp;
        }

        n = node->FirstChild("GameVersion");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w10 = temp;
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
            entry30.w11 = temp;
        }

        n = node->FirstChild("Type");
        if (n && n->ToElement())
        {
            ECBase::ECString temp(n->ToElement()->GetText());
            entry30.w12 = temp;
        }

        e = node->FirstChildElement("PrereqList");
        if (e)
        {
            for (e = e->FirstChildElement("PrereqItem"); e; e = e->NextSiblingElement("PrereqItem"))
            {
                NXU::TiXmlAttribute *attr = e->FirstAttribute();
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

// FUNCTION: 0x005F8D50
template <> void ECBase::ECDynArray<AddInRecord>::Clear(bool freeStorage)
{
    if (freeStorage)
    {
        erase(begin(), end());
        std::vector<AddInRecord> tmp;
        tmp.swap(*this);
    }
    else
    {
        if (!empty())
        {
            resize(0);
        }
    }
}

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
        locale = *g_ClientOptions->attr118.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2)
        {
            texQuality = "medium";
        }
    }

    for (int i = (int)InlineSize() - 1; i >= 0; --i)
    {
        ReleaseFolderSource((*this)[i].w1c);
        if ((*this)[i].field15d && ((*this)[i].pad150 == 2 || (*this)[i].pad150 == 1))
        {
            ECBase::ECString tlkName = (*this)[i].w1c.ToLowerAscii();
            ReplaceAllStr(tlkName, " ", "");
            g_tlkTable->UnloadFile(tlkName);

            if ((*this)[i].b175)
            {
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

            if ((*this)[i].b176)
            {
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
    CloseHandle(addInsXmlMutex);
}

// FUNCTION: 0x005FA090
bool AddInsManager::SaveAddInsXml()
{
    using ECBase::ECString;
    bool result = false;
    ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECString &>(L"OPTIONS")) + L"AddIns.xml";
    TiXmlDocument doc;
    FILE *file = _wfopen(path.c_str(), L"rb");
    if (file)
    {
        result = doc.LoadFile(file, 0);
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
                    TiXmlElement *element = node->vf14();
                    if (element)
                    {
                        ECString uid(element->Attribute("UID"));
                        if (uid == entries20[i].w0)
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
                TiXmlElement *element = root->vf14();
                if (element)
                {
                    ECString uid(element->Attribute("UID"));
                    for (unsigned i = 0; i < GetCount(); ++i)
                    {
                        if (uid == (*this)[i].w1c)
                        {
                            if ((*this)[i].field15d)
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
    FindAddInFolder(entry30.w0, &flagA, &flagB, &flagC);
    if (!flagA)
    {
        entries20.push_back(entry30);
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    if (!flagB)
    {
        rec.field15d = false;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *game = EclipseGame::Get();
        OnlineFeatures *of = game->GetOnlineFeatures();
        if (of->offerMgr != 0)
        {
            ECBase::ECDynArray<Offer> *list =
                reinterpret_cast<ECBase::ECDynArray<Offer> *>(of->offerMgr->GetOfferList());
            if (list != 0)
            {
                unsigned int i = 0;
                if (list->size() > 0)
                {
                    do
                    {
                        if (reinterpret_cast<ECBase::ECString *>(list->At(i))->EqualsNoCase(&rec.w1c))
                        {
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

// FUNCTION: 0x005EF460
int AddInsManager::MountResources(const ECBase::ECString &moduleName, bool mount)
{
    int count = 0;
    ECBase::ECString module(L"module");
    int priority = 9000;
    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    for (int i = (int)InlineSize() - 1; i >= 0; --i)
    {
        if ((*this)[i].field15d && (*this)[i].b177 && (*this)[i].w00.ToLowerAscii() == moduleName.ToLowerAscii() &&
            (((*this)[i].b15e && static_cast<AddInRecord *>(At(i))->b15f) || !(*this)[i].b15e))
        {
            ECBase::ECString lower = (*this)[i].w1c.ToLowerAscii();
            ReplaceAllStr(lower, " ", "");
            if (mount)
            {
                ++(*this)[i].i164;
                if ((*this)[i].i164 <= 1 && !(*this)[i].b176)
                {
                    bool ok = true;
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module, priority, false);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module + FindAlias("CAMP_DATA"),
                                          priority, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module + FindAlias("CAMP_ENV"),
                                          priority, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c,
                                          module + FindAlias("CAMP_AUDIO_SOUND"), priority - 1, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module + FindAlias("CAMP_AUDIO_VO"),
                                          priority - 2, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c,
                                          module + FindAlias("CAMP_LOCALE") + locale + L"\\", priority - 4, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module + FindAlias("CAMP_PATCH"),
                                          priority - 5, true);
                    ok &= AddFolderSource(static_cast<AddInRecord *>(At(i))->w1c, module + FindAlias("CAMP_OVERRIDE"),
                                          priority - 6, true);
                    static_cast<AddInRecord *>(At(i))->b176 = true;
                    g_tlkTable->LoadTables(lower);
                    if (ok)
                        ++count;
                    ECResMan::Manager()->LoadRim(&(lower + "_dscripts.rim"), false, 0, 0, -1, -1, -1);
                }
            }
            else
            {
                --(*this)[i].i164;
                if ((*this)[i].i164 <= 0 && (*this)[i].b176)
                {
                    ECResMan::Manager()->ReleaseRim(lower + "_dscripts.rim");
                    static_cast<AddInRecord *>(At(i))->i164 = 0;
                    g_tlkTable->UnloadFile(lower);
                    module = (static_cast<AddInRecord *>(At(i))->w1c + L"\\") + "module";
                    ReleaseFolderSource(module + FindAlias("CAMP_OVERRIDE"));
                    ReleaseFolderSource(module + FindAlias("CAMP_PATCH"));
                    ReleaseFolderSource(module + FindAlias("CAMP_LOCALE") + locale + L"\\");
                    ReleaseFolderSource(module + FindAlias("CAMP_AUDIO_VO"));
                    ReleaseFolderSource(module + FindAlias("CAMP_AUDIO_SOUND"));
                    ReleaseFolderSource(module + FindAlias("CAMP_ENV"));
                    ReleaseFolderSource(module + FindAlias("CAMP_DATA"));
                    ReleaseFolderSource(module + L"\\");
                    static_cast<AddInRecord *>(At(i))->b176 = false;
                }
            }
        }
        priority -= 7;
    }
    ECBase::ECString scripts = moduleName + "_dscripts.rim";
    ReplaceAllStr(scripts, " ", "");
    if (mount)
        ECResMan::Manager()->LoadRim(&scripts, false, 0, 0, -1, -1, -1);
    else
        ECResMan::Manager()->ReleaseRim(scripts);
    return count;
}

#include "LocString.h"
extern const wchar_t DAT_00aec320[];

// FUNCTION: 0x005F3AB0
void AddInsManager::ToAddInRecord(AddInRecord *out_record)
{
    out_record->w1c = entry30.w0.Trim(DAT_00aec320);
    ECBase::ECString *name = &out_record->w1c;
    out_record->sortKey = entry30.priority;
    if (!entry30.xmlFormat)
    {
        SetModuleTalkTable(name, out_record->sortKey, true);
        ECBase::ECString text;
        if (static_cast<unsigned int>(entry30.titleStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.titleStrref)).GetText();
            if (!text.empty())
                entry30.w2 = text;
        }
        if (static_cast<unsigned int>(entry30.descriptionStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.descriptionStrref)).GetText();
            if (!text.empty())
                entry30.w3 = text;
        }
        if (static_cast<unsigned int>(entry30.ratingStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.ratingStrref)).GetText();
            if (!text.empty())
                entry30.w5 = text;
        }
        if (static_cast<unsigned int>(entry30.ratingDescriptionStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.ratingDescriptionStrref)).GetText();
            if (!text.empty())
                entry30.w6 = text;
        }
        if (static_cast<unsigned int>(entry30.urlStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.urlStrref)).GetText();
            if (!text.empty())
                entry30.w7 = text;
        }
        if (static_cast<unsigned int>(entry30.publisherStrref) > 0)
        {
            text = *LocString(static_cast<unsigned int>(entry30.publisherStrref)).GetText();
            if (!text.empty())
                entry30.w11 = text;
        }
    }
    if (entry30.w4.empty())
        out_record->w70.Assign(L"DefaultAddIn");
    else
        out_record->w70 = entry30.w4.Trim(DAT_00aec320);
    out_record->w00 = entry30.w1.Trim(DAT_00aec320);
    out_record->w38 = entry30.w2.Trim(DAT_00aec320);
    out_record->w54 = entry30.w3.Trim(DAT_00aec320);
    out_record->w8c = entry30.w5.Trim(DAT_00aec320);
    out_record->wa8 = entry30.w6.Trim(DAT_00aec320);
    out_record->wc4 = entry30.w7.Trim(DAT_00aec320);
    out_record->we0 = entry30.w8.Trim(DAT_00aec320);
    out_record->wfc = entry30.w9;
    out_record->w118 = entry30.w10;
    out_record->w134 = entry30.w11;
    out_record->pad150 = entry30.w12.WideToLongSigned();
    out_record->field15d = entry30.enabled;
    out_record->pad170 = entry30.addInState;
    out_record->b15c = entry30.isBioWare;
    out_record->b15e = entry30.requiresAuthorization;
    out_record->w17c = entry30.w13;
    out_record->w198 = entry30.w14;
    out_record->w1b4 = entry30.w15;
    out_record->w1d0 = entry30.w16;
    out_record->w1ec = entry30.w17;
    out_record->w208 = entry30.w18;
    out_record->w224 = entry30.w19;
    out_record->w240 = entry30.w20;
    out_record->w25c = entry30.w21;
    out_record->w278 = entry30.w22;
    for (unsigned i = 0; i < entry30.prereqs.size(); ++i)
        out_record->v294.push_back(entry30.prereqs[i]);
    if (!entry30.xmlFormat)
        SetModuleTalkTable(name, out_record->sortKey, false);
}

// FUNCTION: 0x005EE150
bool AddInsManager::IsComplete()
{
    if (!entry30.w0.empty() && entry30.w12.WideToLongSigned() != -1 && entry30.priority != -1)
        return true;
    return false;
}
