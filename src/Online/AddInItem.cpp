#include <stdio.h>
#include <time.h>
#include "ECBase/ECString.h"
#include "AddInItem.h"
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
typedef char StdOffset0_unk134[offsetof(StdLayoutClass0, unk134) == 0x134 ? 1 : -1];
typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, unk148) == 0x148 ? 1 : -1];
typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];
typedef char StdOffset0_unk1a0[offsetof(StdLayoutClass0, unk1a0) == 0x1A0 ? 1 : -1];
typedef char StdOffset0_unk1ac[offsetof(StdLayoutClass0, unk1ac) == 0x1AC ? 1 : -1];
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

// FUNCTION: 0x004844D0
AddInItem::~AddInItem()
{
}

// FUNCTION: 0x00485EF0
AddInItem::AddInItem()
    : w00(""), w1c(""), w38(""), w54(""), w70(""), w8c(""), wa8(""), wc4(""), we0(""), wfc(""), w118(""), unk134(-1),
      unk138(-1), unk13C(-1), unk140(0), unk141(0), unk144(-1), unk148(-1), w14c(""), w168(""), w184(""), unk1a0(0),
      unk1a4(0), unk1a5(0), unk1a6(0), unk1a7(0), unk1a8(0), unk1ac(0), v1b0(0), v1c0(0)
{
}

// FUNCTION: 0x00497560
bool AddInItem::HasFlag(unsigned int mask) const
{
    if (unk134 & mask)
        return true;
    return false;
}

// FUNCTION: 0x00497570
bool AddInItem::CheckGameVersion()
{
    unk1a8 = true;
    EclipseGame *eg = EclipseGame::Get();
    ECBase::ECString s = eg->platform->GetExecutableVersion();
    int i = s.find(L'.', 0) + 1;
    unsigned j = s.find(L'.', i);
    s = s.Left(j);
    double a = w8c.WideToFloat();
    int ok = a <= (double)s.WideToFloat();
    unk1a8 = unk1a8 & ok;
    return unk1a8;
}

// FUNCTION: 0x00498D90
bool AddInItem::IsComplete()
{
    _ReadWriteBarrier();
    if (w38.size() != 0)
    {
        if (unk134 != -1 && unk138 != -1 && unk13C != -1 && unk144 != -1)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0049CDA0
void *AddInItem::operator=(void *other)
{
    AddInItem *o = (AddInItem *)other;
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
    unk134 = o->unk134;
    unk138 = o->unk138;
    unk13C = o->unk13C;
    unk140 = o->unk140;
    unk141 = o->unk141;
    unk144 = o->unk144;
    unk148 = o->unk148;
    w14c = o->w14c;
    w168 = o->w168;
    w184 = o->w184;
    unk1a0 = o->unk1a0;
    unk1a4 = o->unk1a4;
    unk1a5 = o->unk1a5;
    unk1a6 = o->unk1a6;
    unk1a7 = o->unk1a7;
    unk1a8 = o->unk1a8;
    unk1ac = o->unk1ac;
    v1b0 = o->v1b0;
    v1c0 = o->v1c0;
    return this;
}

// FUNCTION: 0x0049D330
AddInItem::AddInItem(const AddInItem &other)
    : w00(other.w00), w1c(other.w1c), w38(other.w38), w54(other.w54), w70(other.w70), w8c(other.w8c), wa8(other.wa8),
      wc4(other.wc4), we0(other.we0), wfc(other.wfc), w118(other.w118), unk134(other.unk134), unk138(other.unk138),
      unk13C(other.unk13C), unk140(other.unk140), unk141(other.unk141), unk144(other.unk144), unk148(other.unk148),
      w14c(other.w14c), w168(other.w168), w184(other.w184), unk1a0(other.unk1a0), unk1a4(other.unk1a4),
      unk1a5(other.unk1a5), unk1a6(other.unk1a6), unk1a7(other.unk1a7), unk1a8(other.unk1a8), unk1ac(other.unk1ac),
      v1b0(other.v1b0), v1c0(other.v1c0)
{
}

// FUNCTION: 0x0049E130
void AddInItem::ParsePRCItem(NXU::TiXmlAttribute *element)
{
    PRCItem item;
    int flags = 0;
    if (element)
    {
        do
        {
            const char *name = element->name.data();
            const char *text = element->value.data();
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
void AddInItem::ParsePrereqItem(NXU::TiXmlAttribute *element, TiXmlElement *context)
{
    PrereqItem info;
    int state = 0;
    if (element)
    {
        do
        {
            const char *name = element->name.data();
            const char *text = element->value.data();
            if (!strcmp(name, "ProductID"))
            {
                info.unk1c = atol(text);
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
        TiXmlNode *node = root->FirstChild("Image");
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
            unk144 = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        node = root->FirstChild("Type");
        if (node && node->ToElement())
            unk138 = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        TiXmlElement *list = root->FirstChildElement("PRCList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PRCItem"); item;
                 item = item->NextSiblingElement("PRCItem"))
            {
                NXU::TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && !strcmp(value, "PRCItem"))
                    ParsePRCItem(attr);
            }
        list = root->FirstChildElement("PrereqList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PrereqItem"); item;
                 item = item->NextSiblingElement("PrereqItem"))
            {
                NXU::TiXmlAttribute *attr = item->FirstAttribute();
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
            unk13C = pr.WideToLongSigned();
        }
        pr = element->Attribute("Presentation");
        if (pr.size() != 0)
        {
            unk134 = pr.WideToLongSigned();
        }
        pr = element->Attribute("BioWare");
        if (pr.size() != 0)
        {
            unk141 = pr.WideToLongSigned() != 0;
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
