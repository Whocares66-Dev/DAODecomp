#include "OfferManager.h"
#include "AddInItemPriorityLess.h"
#include "TiXmlDocument.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ResMan.h"
#include "Stub.h"
#include <algorithm>
#include <stdio.h>
#include <string.h>

__forceinline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_) {
        ::operator delete(rep_);
    }
}

__forceinline TiXmlDocument::~TiXmlDocument()
{
}

struct OfferTag {
    ECBase::ECString name;
    unsigned char unk1C;
    unsigned char unk1D;
    unsigned char unk1E;
    unsigned char unk1F;
    int unk20;
    OfferTag() : unk1C(0), unk1D(0), unk1E(0), unk1F(0), unk20(0) {}
};

template<> void std::vector<AddInItem>::push_back(const AddInItem& value);
template<> void std::vector<OfferTag>::push_back(const OfferTag& value);
template<> void std::vector<OfferTag>::_Tidy();
template<> __forceinline ECBase::ECDynArray<OfferTag>::~ECDynArray() {}
template<> std::vector<OfferTag>::vector(unsigned int count);
template<> __forceinline ECBase::ECDynArray<OfferTag>::ECDynArray(unsigned int count) : std::vector<OfferTag>(count) {}
template<> void ECBase::ECDynArray<OfferTag>::RemoveAt(unsigned int index);
template<> unsigned int ECBase::ECDynArray<AddInItem>::GetCount();

static __forceinline const ECBase::ECString& AliasFind(ECFileAccess::Aliases* aliases, const ECBase::ECString& name)
{
    return *static_cast<const ECBase::ECString*>(aliases->Find(&name));
}

// FUNCTION: 0x004A3D40
bool OfferManager::LoadOffers()
{
    bool loaded = false;
    unk99 = 0;
    ECBase::ECDynArray<OfferTag> tags(0);
    for (unsigned int i = 0; i < addIns0.GetCount(); ++i) {
        OfferTag tag;
        tag.name = addIns0[i].w38;
        tag.unk1C = addIns0[i].unk1a5;
        tag.unk1D = addIns0[i].unk1a6;
        tag.unk1E = addIns0[i].unk1a7;
        tag.unk1F = addIns0[i].unk1a4;
        tag.unk20 = addIns0[i].unk1ac;
        tags.push_back(tag);
    }

    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"OPTIONS")) + L"offers.xml";
    TiXmlDocument doc;
    FILE* fp = _wfopen(path.c_str(), L"rb");
    if (fp != 0) {
        loaded = doc.LoadFile(fp, 0);
        fclose(fp);
    }

    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures();
    }

    if (loaded) {
        TiXmlElement* root = doc.FirstChildElement();
        if (root == 0 || strcmp(root->Value(), "OfferList") != 0) {
            ECBase::ECString err(L"LoadOffers() not a valid Offers.xml file. Must begin with OfferList element.");
            return false;
        }
            ECBase::ECString unusedStr;
            TiXmlElement* elem = root->FirstChildElement("OfferItem");
            typedef bool (AddInItem::*ParseXmlFn)(TiXmlElement*);
            while (elem != 0) {
                AddInItem item;
                if ((item.*reinterpret_cast<ParseXmlFn>(&AddInItem::ParseXml))(elem->ToElement())) {
                    addIns0.push_back(item);
                } else {
                    addIns2.push_back(item);
                }
                elem = static_cast<TiXmlElement*>(elem->NextSiblingElement("OfferItem"));
            }
    } else {
        if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
            ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x3aa, 0x2e,
                L"LoadOffers() : Unable to read file '%s'!", path.c_str());
        }
    }

    std::sort(addIns0.begin(), addIns0.end(), AddInItemPriorityLess());

    int priority = 200000;
    for (int i = static_cast<int>(addIns0.InlineSize()) - 1; i >= 0; --i) {
        for (int j = static_cast<int>(tags.InlineSize()) - 1; j >= 0; --j) {
            if (addIns0[i].w38.EqualsNoCase(&tags[j].name)) {
                addIns0[i].unk1a5 = tags[j].unk1C;
                addIns0[i].unk1a6 = tags[j].unk1D;
                addIns0[i].unk1a7 = tags[j].unk1E;
                addIns0[i].unk1a4 = tags[j].unk1F;
                addIns0[i].unk1ac = tags[j].unk20;
                tags.RemoveAt(j);
                break;
            }
        }
        if (addIns0[i].unk1a7 == 0) {
            if (!ECResMan::Manager()->AddSource(&(ECBase::ECString(L"OFFERS:") + addIns0[i].w38 + L"\\"), 0,
                    reinterpret_cast<void*>(priority), 0, 0, 0, 0)) {
                ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_OFFERS:") + addIns0[i].w38 + L"\\"), 0,
                    reinterpret_cast<void*>(priority), 0, 0, 0, 0);
            }
            addIns0[i].unk1a7 = 1;
            ResolveAddInImage(i);
        }
        priority -= 7;
        addIns0[i].CheckGameVersion();
    }

    BuildPresentationLists();
    RegisterAddInSources();
    unk99 = 1;
    return loaded;
}
