#include "AddInsManager.h"
#include "AddInRecordPriorityLess.h"
#include "ECFileAccess/Aliases.h"
#include "TiXmlDocument.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Stub.h"
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using ECBase::ECString;

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
        ::operator delete(rep_);
}

inline TiXmlDocument::~TiXmlDocument()
{
}

static __forceinline void AssignXmlText(ECString &field, const ECString &text)
{
    field = text;
}

// FUNCTION: 0x005FA760
bool AddInsManager::LoadAddIns()
{
    bool result = false;
    ECBase::ECDynArray<AddInEntry> saved;
    for (unsigned i = 0; i < GetCount(); ++i)
    {
        AddInEntry entry;
        entry.uid = (*this)[i].w1c;
        entry.moduleMountRefCount = (*this)[i].i164;
        entry.rootSourceMountCount = (*this)[i].pad168;
        entry.textureQuality = (*this)[i].i178;
        entry.changed = (*this)[i].b16c;
        entry.coreMounted = (*this)[i].b175;
        entry.moduleMounted = (*this)[i].b176;
        entry.hasBeenSeen = (*this)[i].b174;
        saved.push_back(entry);
    }
    Clear(false);
    records10.Clear(false);
    entries20.Clear(false);

    ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECString &>(L"OPTIONS")) + L"AddIns.xml";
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
        for (TiXmlElement *item = root->FirstChildElement("AddInItem"); item;
             item = item->NextSiblingElement("AddInItem"))
        {
            ResetWorkingEntry();
            TiXmlElement *element = item->ToElement();
            if (element)
            {
                ECString value;
                AssignXmlText(entry30.w0, element->Attribute("UID"));
                AssignXmlText(value, element->Attribute("ExtendedModuleUID"));
                if (value.empty())
                {
                    AssignXmlText(value, element->Attribute("ExtendedModuleName"));
                    if (value.empty())
                        AssignXmlText(value, element->Attribute("ModuleName"));
                }
                entry30.w1 = value;
                AssignXmlText(value, element->Attribute("Priority"));
                if (!value.empty())
                    entry30.priority = atoi(value.ToNarrow().c_str());
                AssignXmlText(value, element->Attribute("Enabled"));
                if (!value.empty())
                {
                    int enabled = atoi(value.ToNarrow().c_str());
                    entry30.enabled = enabled != 0;
                }
                AssignXmlText(value, element->Attribute("State"));
                if (!value.empty())
                    entry30.addInState = atoi(value.ToNarrow().c_str());
                AssignXmlText(value, element->Attribute("BioWare"));
                if (!value.empty() && atoi(value.ToNarrow().c_str()) != 0)
                    entry30.isBioWare = true;
                AssignXmlText(value, element->Attribute("RequiresAuthorization"));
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
    else if (!Stub::ReturnFalse() && EngineServices::Get())
    {
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\AddInsManager.cpp", 0x4d9, 0x2e,
                   L"LoadAddIns() : Unable to read file '%s'!", path.c_str());
    }

    std::sort(begin(), end(), AddInRecordPriorityLess());
    int priority = 9000;
    for (int i = static_cast<int>(size()) - 1; i >= 0; --i)
    {
        for (int j = static_cast<int>(saved.size()) - 1; j >= 0; --j)
        {
            if ((*this)[i].w1c.EqualsNoCase(saved[j].uid))
            {
                (*this)[i].i164 = saved[j].moduleMountRefCount;
                (*this)[i].pad168 = saved[j].rootSourceMountCount;
                (*this)[i].b16c = saved[j].changed;
                (*this)[i].i178 = saved[j].textureQuality;
                (*this)[i].b175 = saved[j].coreMounted;
                (*this)[i].b176 = saved[j].moduleMounted;
                (*this)[i].b174 = saved[j].hasBeenSeen;
                saved.RemoveAt(j);
                break;
            }
        }
        if ((*this)[i].pad168 <= 0)
        {
            AddFolderSource((*this)[i].w1c, L"\\", priority, false);
            ++(*this)[i].pad168;
            ResolveAddInImageName(i);
        }
        priority -= 7;
        (*this)[i].CheckGameVersion();
        if (!(*this)[i].b177)
            (*this)[i].field15d = false;
    }
    hasCompletedAddInLoad = true;
    return result;
}
