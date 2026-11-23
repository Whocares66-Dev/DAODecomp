#include "../../include/AddInItem.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class String {
public:
    float WideToFloat();
long WideToLongSigned();
};

class GameObj {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual std::wstring GetVersion() const;
};

class EclipseGame {
public:
    int pad0[0xc8 / 4];
    GameObj* unkC8;
    static EclipseGame* Get();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
}

namespace ECBase {
struct PRCItem { int pad[7]; };
struct PrereqItem { int pad[7]; };
}

struct PRCItemDummy;
class OfferManager { public: static std::wstring GetOfferXmlText(TiXmlElement*); };

namespace Online {
void __cdecl ParseReleaseDate(std::wstring&);
}

namespace DateTimeLocalization {
bool __cdecl FormatNumber(std::wstring*,ECBase::ECString*,int);
}

#include <stddef.h>
namespace {
typedef AddInItem StdLayoutClass0;
typedef char StdOffset0_w00[offsetof(StdLayoutClass0, w00) == 0x0 ? 1 : -1];
typedef char StdOffset0_w1c[offsetof(StdLayoutClass0, w1c) == 0x1C ? 1 : -1];
typedef char StdOffset0_w38[offsetof(StdLayoutClass0, w38) == 0x38 ? 1 : -1];
typedef char StdOffset0_w54[offsetof(StdLayoutClass0, w54) == 0x54 ? 1 : -1];
typedef char StdOffset0_w70[offsetof(StdLayoutClass0, w70) == 0x70 ? 1 : -1];
typedef char StdOffset0_w8c[offsetof(StdLayoutClass0, w8c) == 0x8C ? 1 : -1];
typedef char StdOffset0_wa8[offsetof(StdLayoutClass0, wa8) == 0xA8 ? 1 : -1];
typedef char StdOffset0_wc4[offsetof(StdLayoutClass0, wc4) == 0xC4 ? 1 : -1];
typedef char StdOffset0_we0[offsetof(StdLayoutClass0, we0) == 0xE0 ? 1 : -1];
typedef char StdOffset0_wfc[offsetof(StdLayoutClass0, wfc) == 0xFC ? 1 : -1];
typedef char StdOffset0_w118[offsetof(StdLayoutClass0, w118) == 0x118 ? 1 : -1];
typedef char StdOffset0_unk134[offsetof(StdLayoutClass0, unk134) == 0x134 ? 1 : -1];
typedef char StdOffset0_unk138[offsetof(StdLayoutClass0, unk138) == 0x138 ? 1 : -1];
typedef char StdOffset0_unk13C[offsetof(StdLayoutClass0, unk13C) == 0x13C ? 1 : -1];
typedef char StdOffset0_unk140[offsetof(StdLayoutClass0, unk140) == 0x140 ? 1 : -1];
typedef char StdOffset0_unk141[offsetof(StdLayoutClass0, unk141) == 0x141 ? 1 : -1];
typedef char StdOffset0_unk144[offsetof(StdLayoutClass0, unk144) == 0x144 ? 1 : -1];
typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, unk148) == 0x148 ? 1 : -1];
typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];
typedef char StdOffset0_w168[offsetof(StdLayoutClass0, w168) == 0x168 ? 1 : -1];
typedef char StdOffset0_w184[offsetof(StdLayoutClass0, w184) == 0x184 ? 1 : -1];
typedef char StdOffset0_unk1a0[offsetof(StdLayoutClass0, unk1a0) == 0x1A0 ? 1 : -1];
typedef char StdOffset0_unk1a4[offsetof(StdLayoutClass0, unk1a4) == 0x1A4 ? 1 : -1];
typedef char StdOffset0_unk1a5[offsetof(StdLayoutClass0, unk1a5) == 0x1A5 ? 1 : -1];
typedef char StdOffset0_unk1a6[offsetof(StdLayoutClass0, unk1a6) == 0x1A6 ? 1 : -1];
typedef char StdOffset0_unk1a7[offsetof(StdLayoutClass0, unk1a7) == 0x1A7 ? 1 : -1];
typedef char StdOffset0_unk1a8[offsetof(StdLayoutClass0, unk1a8) == 0x1A8 ? 1 : -1];
typedef char StdOffset0_unk1ac[offsetof(StdLayoutClass0, unk1ac) == 0x1AC ? 1 : -1];
typedef char StdOffset0_v1b0[offsetof(StdLayoutClass0, v1b0) == 0x1B0 ? 1 : -1];
typedef char StdOffset0_v1c0[offsetof(StdLayoutClass0, v1c0) == 0x1C0 ? 1 : -1];
}

// From src/Online/0x004844D0_AddInItem_AddInItem.cpp
// FUNCTION: 0x004844D0
AddInItem::~AddInItem() {}

// From src/Online/0x00485EF0_AddInItem_AddInItem.cpp
// FUNCTION: 0x00485EF0
AddInItem::AddInItem() : w00(L""), w1c(L""), w38(L""), w54(L""), w70(L""), w8c(L""), wa8(L""), wc4(L""), we0(L""), wfc(L""), w118(L""),
    unk134(-1), unk138(-1), unk13C(-1), unk140(0), unk141(0), unk144(-1), unk148(-1),
    w14c(L""), w168(L""), w184(L""), unk1a0(0), unk1a4(0), unk1a5(0), unk1a6(0), unk1a7(0), unk1a8(0), unk1ac(0),
    v1b0(0), v1c0(0)
{
}

// From src/Online/0x00497560_AddInItem_HasFlag.cpp
// FUNCTION: 0x00497560
bool AddInItem::HasFlag(unsigned int mask) const
{
    if (unk134 & mask)
        return true;
    return false;
}

// From src/Online/0x00497570_AddInItem_CheckGameVersion.cpp
// FUNCTION: 0x00497570
bool AddInItem::CheckGameVersion()
{
    unk1a8 = true;
    EclipseGame* eg = EclipseGame::Get();
    std::wstring s = eg->unkC8->GetVersion();
    int i = s.find(0x2e, 0) + 1;
    unsigned j = s.find(0x2e, i);
    s = ((ECBase::ECString*)&s)->Left(j);
    double a = ((String*)((char*)this + 0x8c))->WideToFloat();
    int ok = a <= (double)((String*)&s)->WideToFloat();
    unk1a8 = unk1a8 & ok;
    return unk1a8;
}

// From src/Online/0x0049CDA0_AddInItem_operator.cpp
// FUNCTION: 0x0049CDA0
void* AddInItem::operator=(void* other)
{
    AddInItem* o = (AddInItem*)other;
    w00.operator=(o->w00);
    w1c.operator=(o->w1c);
    w38.operator=(o->w38);
    w54.operator=(o->w54);
    w70.operator=(o->w70);
    w8c.operator=(o->w8c);
    wa8.operator=(o->wa8);
    wc4.operator=(o->wc4);
    we0.operator=(o->we0);
    wfc.operator=(o->wfc);
    w118.operator=(o->w118);
    unk134 = o->unk134;
    unk138 = o->unk138;
    unk13C = o->unk13C;
    unk140 = o->unk140;
    unk141 = o->unk141;
    unk144 = o->unk144;
    unk148 = o->unk148;
    w14c.operator=(o->w14c);
    w168.operator=(o->w168);
    w184.operator=(o->w184);
    unk1a0 = o->unk1a0;
    unk1a4 = o->unk1a4;
    unk1a5 = o->unk1a5;
    unk1a6 = o->unk1a6;
    unk1a7 = o->unk1a7;
    unk1a8 = o->unk1a8;
    unk1ac = o->unk1ac;
    ((ECBase::ECDynArray<ECBase::PrereqItem>*)&v1b0)->operator=(&o->v1b0);
    ((ECBase::ECDynArray<ECBase::PRCItem>*)&v1c0)->operator=(&o->v1c0);
    return this;
}

// From src/Online/0x0049D330_AddInItem_AddInItem_constAddInItem.cpp
// FUNCTION: 0x0049D330
AddInItem::AddInItem(const AddInItem& other)
    : w00(other.w00), w1c(other.w1c), w38(other.w38), w54(other.w54), w70(other.w70),
      w8c(other.w8c), wa8(other.wa8), wc4(other.wc4), we0(other.we0), wfc(other.wfc),
      w118(other.w118), unk134(other.unk134), unk138(other.unk138), unk13C(other.unk13C),
      unk140(other.unk140), unk141(other.unk141), unk144(other.unk144), unk148(other.unk148),
      w14c(other.w14c), w168(other.w168), w184(other.w184), unk1a0(other.unk1a0),
      unk1a4(other.unk1a4), unk1a5(other.unk1a5), unk1a6(other.unk1a6), unk1a7(other.unk1a7),
      unk1a8(other.unk1a8), unk1ac(other.unk1ac), v1b0(other.v1b0), v1c0(other.v1c0)
{
}

// From src/Online/0x0049E130_AddInItem_ParsePRCItem.cpp
// FUNCTION: 0x0049E130
void AddInItem::ParsePRCItem(NXU::TiXmlAttribute* element) {
 PRCItem item; int flags = 0;
 if (element) {
  do {
   const char* name = element->name.data(); const char* text = element->value.data();
   if (!strcmp(name, "ProductID")) { item.id = atol(text); flags |= 1; }
   else if (!strcmp(name, "microContentID")) { item.name = text; flags |= 2; }
   element = element->Next();
  } while (element);
  if (flags == 3) { ((std::vector<PRCItem>*)&v1c0)->push_back(item); return; }
 }
 ECBase::ECString::Format(&ECBase::ECString(), (unsigned short*)L"Offers.xml : Invalid attribute data found in PRCItem");
}

// From src/Online/0x0049E290_AddInItem_ParsePrereqItem.cpp
// FUNCTION: 0x0049E290
void AddInItem::ParsePrereqItem(NXU::TiXmlAttribute* element,TiXmlElement* context) {
 PrereqItem info; int state=0;
 if(element) {
  do {
   const char* name=element->name.data(); const char* text=element->value.data();
   if(!strcmp(name,"ProductID")) { info.unk1c=atol(text); state|=1; }
   else if(!strcmp(name,"microContentID")) { info.w00=text; state|=2; }
   else if(!strcmp(name,"Title")) {
    { std::wstring title(text); info.w24=title; }
    std::wstring b=OfferManager::GetOfferXmlText(context);
    if(b.size) info.w24=b;
    state|=4;
   } else state|=0x10;
   element=element->Next();
  } while(element);
  if(state==7) { v1b0.push_back(info); return; }
 }
 ECBase::ECString::Format(&ECBase::ECString(),(unsigned short*)L"Offers.xml : Invalid attribute data found in PrereqItem");
}

// From src/Online/0x004A0010_AddInItem_ParseOfferFields.cpp
// FUNCTION: 0x004A0010
bool AddInItem::ParseOfferFields(void* element) {
 bool result=false;
 if (element) {
 TiXmlElement* root=(TiXmlElement*)element;
 w00=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("Title")))->Trim(s_trimChars);
 w1c=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("Description")))->Trim(s_trimChars);
 wc4=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("Rating")))->Trim(s_trimChars);
 we0=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("RatingDescription")))->Trim(s_trimChars);
 wfc=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("URL")))->Trim(s_trimChars);
 w168=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("Publisher")))->Trim(s_trimChars);
 w184=((ECBase::ECString*)&OfferManager::GetOfferXmlText(root->FirstChildElement("Size")))->Trim(s_trimChars);
 DateTimeLocalization::FormatNumber(&w184,(ECBase::ECString*)&w184,2);
 TiXmlNode* node=root->FirstChild("Image");
 if(node && node->ToElement()) (std::wstring&)w118=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 if(!w118.size) ((ECBase::ECString*)&w118)->Assign(L"DefaultAddIn");
 node=root->FirstChild("ReleaseDate");
 if(node && node->ToElement()) { wa8=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars); Online::ParseReleaseDate(wa8); }
 node=root->FirstChild("Version");
 if(node && node->ToElement()) w70=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 node=root->FirstChild("GameVersion");
 if(node && node->ToElement()) w8c=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 node=root->FirstChild("Price");
 if(node && node->ToElement()) unk144=((String*)&std::wstring(node->ToElement()->GetText()))->WideToLongSigned();
 node=root->FirstChild("Type");
 if(node && node->ToElement()) unk138=((String*)&std::wstring(node->ToElement()->GetText()))->WideToLongSigned();
 TiXmlElement* list=root->FirstChildElement("PRCList");
 if(list) for(TiXmlElement* item=list->FirstChildElement("PRCItem");item;item=(TiXmlElement*)item->NextSiblingElement("PRCItem")) { NXU::TiXmlAttribute* attr = item->FirstAttribute(); const char* value = *(char**)((char*)item+0x20)+8; if(value && !strcmp(value,"PRCItem")) ParsePRCItem(attr); }
 list=root->FirstChildElement("PrereqList");
 if(list) for(TiXmlElement* item=list->FirstChildElement("PrereqItem");item;item=(TiXmlElement*)item->NextSiblingElement("PrereqItem")) { NXU::TiXmlAttribute* attr = item->FirstAttribute(); const char* value = *(char**)((char*)item+0x20)+8; if(value && !strcmp(value,"PrereqItem")) ParsePrereqItem(attr,item); }
 result=true;
 }
 return result;
}

// From src/Online/0x004A1080_AddInItem_ParseXml.cpp
// FUNCTION: 0x004A1080
void AddInItem::ParseXml(TiXmlElement* element)
{
    if (element) {
        w38 = ((ECBase::ECString*)&std::wstring(element->Attribute("UID")))->Trim(s_trimChars);
        w54 = ((ECBase::ECString*)&std::wstring(element->Attribute("ExtendedModuleUID")))->Trim(s_trimChars);

        if (w54.size == 0) {
            w54 = ((ECBase::ECString*)&std::wstring(element->Attribute("ExtendedModuleName")))->Trim(s_trimChars);
            if (w54.size == 0) {
                w54 = ECBase::ECString("single player");
            }
        }

        std::wstring pr(element->Attribute("Priority"));
        if (pr.size != 0) {
            unk13C = ((String*)&pr)->WideToLongSigned();
        }
        pr = ECBase::ECString(element->Attribute("Presentation"));
        if (pr.size != 0) {
            unk134 = ((String*)&pr)->WideToLongSigned();
        }
        pr = ECBase::ECString(element->Attribute("BioWare"));
        if (pr.size != 0) {
            unk141 = ((String*)&pr)->WideToLongSigned() != 0;
        }
    }
    ParseOfferFields(element);
    IsComplete();
}

// From src/Online/0x00498D90_AddInItem_IsComplete.cpp
// FUNCTION: 0x00498D90
bool AddInItem::IsComplete()
{
    _ReadWriteBarrier();
    if (*(int*)((char*)this + 0x4c) != 0) {
        if (unk134 != -1 && unk138 != -1 && unk13C != -1 && unk144 != -1) {
            return true;
        }
    }
    return false;
}

