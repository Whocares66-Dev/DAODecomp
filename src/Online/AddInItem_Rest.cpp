#include <stdio.h>
#include <time.h>
#include "ECBase/ECString.h"
#include "AddInItem.h"
#include <tinyxml.h>
#include "AddInItemPriorityLess.h"
#include "DateTimeLocalization.h"
#include "EclipseGame.h"
#include "OfferManager.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &);
}

#include <stddef.h>
namespace
{
typedef AddInItem StdLayoutClass0;
typedef char StdOffset0_w00[offsetof(StdLayoutClass0, w00) == 0x0 ? 1 : -1];
typedef char StdOffset0_w1c[offsetof(StdLayoutClass0, w1c) == 0x1C ? 1 : -1];
typedef char StdOffset0_w118[offsetof(StdLayoutClass0, w118) == 0x118 ? 1 : -1];
typedef char StdOffset0_presentationFlags[offsetof(StdLayoutClass0, presentationFlags) == 0x134 ? 1 : -1];
typedef char StdOffset0_value148[offsetof(StdLayoutClass0, value148) == 0x148 ? 1 : -1];
typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];
typedef char StdOffset0_itemFlags[offsetof(StdLayoutClass0, itemFlags) == 0x1A0 ? 1 : -1];
typedef char StdOffset0_textureQuality[offsetof(StdLayoutClass0, textureQuality) == 0x1AC ? 1 : -1];
typedef char StdOffset0_v1b0[offsetof(StdLayoutClass0, v1b0) == 0x1B0 ? 1 : -1];
typedef char StdOffset0_v1c0[offsetof(StdLayoutClass0, v1c0) == 0x1C0 ? 1 : -1];
typedef char StdSize0[sizeof(StdLayoutClass0) == 0x1D0 ? 1 : -1];
typedef char StdSizePrereq[sizeof(PrereqItem) == 0x40 ? 1 : -1];
typedef char StdSizePRC[sizeof(PRCItem) == 0x20 ? 1 : -1];
} // namespace

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned long long time, ECBase::ECString &outString);
}

// FUNCTION: 0x00485EF0
AddInItem::AddInItem()
    : w00(""), w1c(""), w38(""), w54(""), w70(""), w8c(""), wa8(""), wc4(""), we0(""), wfc(""), w118(""),
      presentationFlags(-1), offerType(-1), priority(-1), flag140(0), isBioWare(0), price(-1), value148(-1), w14c(""),
      w168(""), w184(""), itemFlags(0), hasBeenSeen(0), coreMounted(0), moduleMounted(0), offerSourceMounted(0),
      isGameVersionCompatible(0), textureQuality(0), v1b0(0), v1c0(0)
{
}

// FUNCTION: 0x00497560
bool AddInItem::HasFlag(unsigned int mask) const
{
    if (presentationFlags & mask)
        return true;
    return false;
}

// FUNCTION: 0x00497570
bool AddInItem::CheckGameVersion()
{
    isGameVersionCompatible = true;
    EclipseGame *eg = EclipseGame::Get();
    ECBase::ECString s = eg->platform->GetExecutableVersion();
    int i = s.find(L'.', 0) + 1;
    unsigned j = s.find(L'.', i);
    s = s.Left(j);
    double a = w8c.WideToFloat();
    int ok = a <= (double)s.WideToFloat();
    isGameVersionCompatible = isGameVersionCompatible & ok;
    return isGameVersionCompatible;
}

// FUNCTION: 0x00498D90
bool AddInItem::IsComplete()
{
    _ReadWriteBarrier();
    if (w38.size() != 0)
    {
        if (presentationFlags != -1 && offerType != -1 && priority != -1 && price != -1)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0049CDA0
AddInItem &AddInItem::operator=(const AddInItem &other)
{
    const AddInItem *o = &other;
    w00 = o->w00;
    w1c = o->w1c;
    w38 = o->w38;
    w54 = o->w54;
    w70 = o->w70;
    w8c = o->w8c;
    wa8 = o->wa8;
    wc4 = o->wc4;
    we0 = o->we0;
    wfc = o->wfc;
    w118 = o->w118;
    presentationFlags = o->presentationFlags;
    offerType = o->offerType;
    priority = o->priority;
    flag140 = o->flag140;
    isBioWare = o->isBioWare;
    price = o->price;
    value148 = o->value148;
    w14c = o->w14c;
    w168 = o->w168;
    w184 = o->w184;
    itemFlags = o->itemFlags;
    hasBeenSeen = o->hasBeenSeen;
    coreMounted = o->coreMounted;
    moduleMounted = o->moduleMounted;
    offerSourceMounted = o->offerSourceMounted;
    isGameVersionCompatible = o->isGameVersionCompatible;
    textureQuality = o->textureQuality;
    v1b0 = o->v1b0;
    v1c0 = o->v1c0;
    return *this;
}

// FUNCTION: 0x0049D330
AddInItem::AddInItem(const AddInItem &other)
    : w00(other.w00), w1c(other.w1c), w38(other.w38), w54(other.w54), w70(other.w70), w8c(other.w8c), wa8(other.wa8),
      wc4(other.wc4), we0(other.we0), wfc(other.wfc), w118(other.w118), presentationFlags(other.presentationFlags),
      offerType(other.offerType), priority(other.priority), flag140(other.flag140), isBioWare(other.isBioWare),
      price(other.price), value148(other.value148), w14c(other.w14c), w168(other.w168), w184(other.w184),
      itemFlags(other.itemFlags), hasBeenSeen(other.hasBeenSeen), coreMounted(other.coreMounted),
      moduleMounted(other.moduleMounted), offerSourceMounted(other.offerSourceMounted),
      isGameVersionCompatible(other.isGameVersionCompatible), textureQuality(other.textureQuality), v1b0(other.v1b0),
      v1c0(other.v1c0)
{
}

// FUNCTION: 0x0049E130
void AddInItem::ParsePRCItem(TiXmlAttribute *element)
{
    PRCItem item;
    int flags = 0;
    if (element)
    {
        do
        {
            const char *name = element->Name();
            const char *text = element->Value();
            if (!strcmp(name, "ProductID"))
            {
                item.id = atol(text);
                flags |= 1;
            }
            else if (!strcmp(name, "microContentID"))
            {
                item.name = text;
                flags |= 2;
            }
            element = element->Next();
        } while (element);
        if (flags == 3)
        {
            v1c0.push_back(item);
            return;
        }
    }
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"Offers.xml : Invalid attribute data found in PRCItem");
    }
}

// FUNCTION: 0x0049E290
void AddInItem::ParsePrereqItem(TiXmlAttribute *element, TiXmlElement *context)
{
    PrereqItem info;
    int state = 0;
    if (element)
    {
        do
        {
            const char *name = element->Name();
            const char *text = element->Value();
            if (!strcmp(name, "ProductID"))
            {
                info.productId = atol(text);
                state |= 1;
            }
            else if (!strcmp(name, "microContentID"))
            {
                info.w00 = text;
                state |= 2;
            }
            else if (!strcmp(name, "Title"))
            {
                {
                    ECBase::ECString title(text);
                    info.w24 = title;
                }
                ECBase::ECString b = OfferManager::GetOfferXmlText(context);
                if (b.size())
                    info.w24 = b;
                state |= 4;
            }
            else
                state |= 0x10;
            element = element->Next();
        } while (element);
        if (state == 7)
        {
            v1b0.push_back(info);
            return;
        }
    }
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"Offers.xml : Invalid attribute data found in PrereqItem");
    }
}

// FUNCTION: 0x0049CFE0 AddInItemPriorityLess::operator()
#pragma inline_depth(0)
bool dao_emit_AddInItemPriorityLess(AddInItemPriorityLess *pred, const AddInItem *lhs, const AddInItem *rhs)
{
    return (*pred)(*lhs, *rhs);
}
#pragma inline_depth()

// FUNCTION: 0x004A0010
bool AddInItem::ParseOfferFields(void *element)
{
    bool result = false;
    if (element)
    {
        TiXmlElement *root = (TiXmlElement *)element;
        w00 = OfferManager::GetOfferXmlText(root->FirstChildElement("Title")).Trim(s_trimChars);
        w1c = OfferManager::GetOfferXmlText(root->FirstChildElement("Description")).Trim(s_trimChars);
        wc4 = OfferManager::GetOfferXmlText(root->FirstChildElement("Rating")).Trim(s_trimChars);
        we0 = OfferManager::GetOfferXmlText(root->FirstChildElement("RatingDescription")).Trim(s_trimChars);
        wfc = OfferManager::GetOfferXmlText(root->FirstChildElement("URL")).Trim(s_trimChars);
        w168 = OfferManager::GetOfferXmlText(root->FirstChildElement("Publisher")).Trim(s_trimChars);
        w184 = OfferManager::GetOfferXmlText(root->FirstChildElement("Size")).Trim(s_trimChars);
        DateTimeLocalization::FormatNumber(&w184, &w184, 2);
        const TiXmlNode *node = root->FirstChild("Image");
        if (node && node->ToElement())
            w118 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        if (!w118.size())
            w118.Assign(L"DefaultAddIn");
        node = root->FirstChild("ReleaseDate");
        if (node && node->ToElement())
        {
            wa8 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
            Online::ParseReleaseDate(wa8);
        }
        node = root->FirstChild("Version");
        if (node && node->ToElement())
            w70 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        node = root->FirstChild("GameVersion");
        if (node && node->ToElement())
            w8c = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        node = root->FirstChild("Price");
        if (node && node->ToElement())
            price = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        node = root->FirstChild("Type");
        if (node && node->ToElement())
            offerType = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        TiXmlElement *list = root->FirstChildElement("PRCList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PRCItem"); item;
                 item = item->NextSiblingElement("PRCItem"))
            {
                TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && !strcmp(value, "PRCItem"))
                    ParsePRCItem(attr);
            }
        list = root->FirstChildElement("PrereqList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PrereqItem"); item;
                 item = item->NextSiblingElement("PrereqItem"))
            {
                TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && !strcmp(value, "PrereqItem"))
                    ParsePrereqItem(attr, item);
            }
        result = true;
    }
    return result;
}

// FUNCTION: 0x004A1080
bool AddInItem::ParseXml(TiXmlElement *element)
{
    // Keep the null path explicit to reproduce VC8's register allocation.
    if (element == 0)
    {
        element = 0;
    }
    else
    {
        w38 = ECBase::ECString(element->Attribute("UID")).Trim(s_trimChars);
        w54 = ECBase::ECString(element->Attribute("ExtendedModuleUID")).Trim(s_trimChars);

        if (w54.size() == 0)
        {
            w54 = ECBase::ECString(element->Attribute("ExtendedModuleName")).Trim(s_trimChars);
            if (w54.size() == 0)
            {
                w54 = "single player";
            }
        }

        ECBase::ECString pr(element->Attribute("Priority"));
        if (pr.size() != 0)
        {
            priority = pr.WideToLongSigned();
        }
        pr = element->Attribute("Presentation");
        if (pr.size() != 0)
        {
            presentationFlags = pr.WideToLongSigned();
        }
        pr = element->Attribute("BioWare");
        if (pr.size() != 0)
        {
            isBioWare = pr.WideToLongSigned() != 0;
        }
    }
    ParseOfferFields(element);
    bool complete = IsComplete();
    return complete;
}

// FUNCTION: 0x004AA890
void __cdecl Online::ParseReleaseDate(ECBase::ECString &dateText)
{
    int day;
    int month;
    int year;
    if (swscanf_s(dateText.c_str(), L"%d/%d/%d", &day, &month, &year) == 3)
    {
        tm t = {};
        t.tm_mon = month - 1;
        t.tm_mday = day;
        t.tm_year = year - 1900;
        __time64_t time = _mktime64(&t);
        if (time >= 0)
        {
            DateTimeLocalization::FormatDate(time, dateText);
        }
    }
}

wchar_t *AddInItem::s_trimChars = L"\t\n ";
