#include "OfferManager.h"
#include "TiXmlDocument.h"
#include "Offer.h"
#include "AddInsManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Stub.h"
#include "DateTimeLocalization.h"
#include <string.h>
#include <stdlib.h>

template <> void *ECBase::ECDynArray<Offer>::At(unsigned int);
template <> void std::vector<Offer>::push_back(const Offer &);

__forceinline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        ::operator delete(rep_);
    }
}

__forceinline TiXmlDocument::~TiXmlDocument()
{
}

static __forceinline void AuthorizeInstalledAddIn(ECBase::ECString &contentId)
{
    if (EclipseGame::Get())
    {
        ECBase::ECDynArray<AddInRecord> *addins = EclipseGame::Get()->GetAddInManager();
        for (unsigned j = 0; j < addins->GetCount(); ++j)
        {
            if ((*addins)[j].w1c.EqualsNoCase(&contentId))
                (*addins)[j].b15f = true;
        }
    }
}

static __forceinline void ReadEntitlementStatus(TiXmlElement *root, int &status)
{
    TiXmlElement *head = root->FirstChildElement("head");
    if (head && !strcmp(head->Value(), "head"))
    {
        TiXmlNode *title = head->FirstChild("title");
        if (title && title->ToElement())
        {
            ECBase::ECString value(title->ToElement()->GetText());
            status = value.WideToLongSigned();
        }
    }
}

static __forceinline void ReadOptionalEntitlementText(TiXmlElement *parent, const char *tag, ECBase::ECString &dest)
{
    TiXmlNode *child = parent->FirstChild(tag);
    if (child && child->ToElement())
        dest = child->ToElement()->GetText();
}

// FUNCTION: 0x0049E6D0
void OfferManager::ParseEntitlementListResponse(const ECBase::ECString *xmlText)
{
    using ECBase::ECString;
    ECString list;
    unk94 = 404;
    TiXmlDocument doc("EntitlementListResponse");
    doc.Parse(xmlText->ToNarrow().c_str(), 0, 0);
    TiXmlElement *root = doc.FirstChildElement();
    if (!root)
    {
        ECString error(L"ParseEntitlementListResponse() not a valid xml response.");
    }
    else
    {
        ReadEntitlementStatus(root, unk94);
        if (!strcmp(root->Value(), "microContentList"))
        {
            bool changed = false;
            unk94 = 200;
            ECString separator("::");
            TiXmlElement *item = root->FirstChildElement("microContent");
            if (item)
            {
                do
                {
                    ECString id;
                    ECString version;
                    ECString bioware;
                    ECString module;
                    ECString key;
                    ECString contentId;
                    ECString url;
                    ECString image;
                    ECString title;
                    ECString rating;
                    ECString publisher;
                    ECString date;
                    ECString description;
                    ECString grant;
                    ECString size;
                    ECString gameVersion;
                    ECString filename;
                    int email = 0;
                    ECString banned;
                    id = item->Attribute("id");
                    version = item->Attribute("version");
                    module = item->Attribute("moduleId");
                    key = item->Attribute("key");
                    grant = item->Attribute("grantDate");
                    item->Attribute("emailUsedForRequest", &email);
                    bool emailUsed = email != 0;
                    banned = item->Attribute("banned");
                    int pos = id.Find(separator.c_str(), 0);
                    if (pos > -1)
                        contentId = id.Right(id.size() - pos - 2);
                    url = GetOfferXmlText(item->FirstChildElement("downloadUrl"));
                    TiXmlNode *field = item->FirstChild("targetFileName");
                    if (field && field->ToElement())
                        filename = field->ToElement()->GetText();
                    else if (url.size())
                    {
                        ECString name;
                        name = url.CheckedSubstring(url.rfind(L"/") + 1, ECString::npos);
                        int query = name.Find(L"?", 0);
                        if (query > -1)
                            filename = name.CheckedSubstring(0u, query);
                        else
                            filename = name;
                    }
                    bool isBioWare = false;
                    TiXmlElement *addin = item->FirstChildElement("AddInItem");
                    if (addin)
                    {
                        bioware = addin->Attribute("BioWare");
                        if (bioware.size())
                        {
                            int numericValue = atoi(bioware.ToNarrow().c_str());
                            if (numericValue)
                                isBioWare = true;
                        }
                        title = GetOfferXmlText(addin->FirstChildElement("Title"));
                        description = GetOfferXmlText(addin->FirstChildElement("Description"));
                        rating = GetOfferXmlText(addin->FirstChildElement("Rating"));
                        publisher = GetOfferXmlText(addin->FirstChildElement("Publisher"));
                        size = GetOfferXmlText(addin->FirstChildElement("Size"));
                        DateTimeLocalization::FormatNumber(&size, &size, 2);
                        field = addin->FirstChild("Image");
                        if (field && field->ToElement())
                        {
                            image = field->ToElement()->GetText();
                            if (!image.size())
                                image.Assign(L"DefaultAddIn");
                        }
                        ReadOptionalEntitlementText(addin, "ReleaseDate", date);
                        ReadOptionalEntitlementText(addin, "GameVersion", gameVersion);
                    }
                    if (contentId.size() && version.size() && url.size() && filename.size())
                    {
                        Offer offer(contentId, version, url, &module, key, image, title, rating, publisher, date,
                                    description, grant, size, gameVersion, isBioWare, emailUsed, 1);
                        if (!list.size())
                            list = contentId;
                        else
                        {
                            list.append(", ");
                            list.append(contentId);
                        }
                        if (banned.size() && banned.WideToLongSigned())
                        {
                            if (EclipseGame::Get())
                                // The linker folded the banned-offer callback into Stub::NoOp_4.
                                reinterpret_cast<Stub *>(EclipseGame::Get()->GetOnlineFeatures())->NoOp_4(&offer);
                            item = item->NextSiblingElement("microContent");
                            changed = true;
                            continue;
                        }
                        bool found = false;
                        for (unsigned i = 0; i < offers.InlineSize(); ++i)
                        {
                            if (static_cast<Offer *>(offers.At(i))->contentId.EqualsNoCase(&contentId) &&
                                static_cast<Offer *>(offers.At(i))->moduleId == offer.moduleId)
                            {
                                static_cast<Offer *>(offers.At(i))->size = size;
                                static_cast<Offer *>(offers.At(i))->grantDate = grant;
                                found = true;
                                break;
                            }
                            if (static_cast<Offer *>(offers.At(i))->contentId.EqualsNoCase(&contentId))
                            {
                                static_cast<Offer *>(offers.At(i))->moduleId = module.WideToLongSigned();
                                static_cast<Offer *>(offers.At(i))->emailUsedForRequest = 0;
                                static_cast<Offer *>(offers.At(i))->key = key;
                                static_cast<Offer *>(offers.At(i))->size = size;
                                static_cast<Offer *>(offers.At(i))->grantDate = grant;
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                        {
                            changed = true;
                            offers.push_back(offer);
                        }
                        AuthorizeInstalledAddIn(contentId);
                    }
                    item = item->NextSiblingElement("microContent");
                } while (item);
                if (changed && EclipseGame::Get())
                    EclipseGame::Get()->GetOnlineFeatures()->LoadOrCreateProfile();
            }
        }
        if (EclipseGame::Get())
        {
            OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
            if (&online->dadm)
                online->dadm.RequestStoreOffersIfEnabled();
            online = EclipseGame::Get()->GetOnlineFeatures();
            if (online->contentManager)
                online->contentManager->RefreshPurchaseState();
        }
    }
    if (EclipseGame::Get())
    {
        ContentManager *content = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (content)
        {
            content->field_0x1AC.Set(false);
            content->MarkStatusDirty();
            content->Refresh(0, 1);
        }
    }
    if (EclipseGame::Get())
        EclipseGame::Get()->GetOnlineFeatures()->unk61 = true;
    if (!Stub::ReturnFalse() && EngineServices::Get())
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x8f8, 0x2e,
                   L"Entitlements received: %s.", list.c_str());
}
