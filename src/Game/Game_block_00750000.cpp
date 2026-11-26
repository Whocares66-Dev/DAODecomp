#include "ECBase/ECString.h"
#include "GUI/GUIManager.h"
#include <windows.h>
#include "CRules.h"

class CCObject {
public:
    int pad0[0x110];
    int itemContainer;
    void* GetItemContainer();
};

class CCPlaceable {
public:
    char pad0[0x590];
    int unk590;
    int* GetLocString_0x590();
};

class SmartIntAttr {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Slot21(int value);
};

class CCItem {
public:
    bool HandleMessage_RepairItemMessage(void* message);
    int pad0[0x5E0 / 4];
    SmartIntAttr damaged;
};

using ECBase::ECString;

// Out-of-line string operations used here but not declared by the recovered
// string header: reverse character search and copy assignment, respectively.
struct DisplayString : ECString {
    unsigned int FUN_004C1070(wchar_t c);
    ECString& FUN_004C2AB0(const ECString& other);
    DisplayString& operator=(const DisplayString& other) {
        FUN_004C2AB0(other);
        return *this;
    }
};

class LocString {
public:
    unsigned char resolved;
    unsigned char pad01[3];
    unsigned int stringId;
    DisplayString text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    LocString();
    ECString* GetText();
    LocString& operator=(const LocString& o) {
        resolved = o.resolved;
        stringId = o.stringId;
        text = o.text;
        tlkFlag = o.tlkFlag;
        hasText = o.hasText;
        isLiteral = o.isLiteral;
        return *this;
    }
};

extern CRules* g_rules;

class CResGFF {
public:
    virtual ~CResGFF();
    char pad4[0x5c - 4];
    int unk5C;
    char pad60[0xd8 - 0x60];
    int GetRootStruct(unsigned int* structHandle);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    ECString ReadFieldCExoString(void* structRef, char* label, int* success, void* defaultValue);
    LocString ReadFieldCExoLocString(void* structRef, char* label, int* success, const LocString& defaultValue);
};

class CExoGFF : public CResGFF {
public:
    CExoGFF(void* name, unsigned short resType);
};

namespace ItemTemplate {
void ReadDisplay(void*, ECString*, ECString*, ECString*, int*);
}

// From src/Game/0x00750EC0_CCObject_GetItemContainer.cpp
// FUNCTION: 0x00750EC0
void* CCObject::GetItemContainer()
{
    if (this != 0) {
        return &this->itemContainer;
    }
    return 0;
}

// From src/Game/0x00750EF0_CCPlaceable_GetLocString_0x590.cpp
// FUNCTION: 0x00750EF0
int* CCPlaceable::GetLocString_0x590()
{
    return &unk590;
}

// From src/Game/0x00752CD0_CCItem_HandleMessage_RepairItemMessage.cpp
// FUNCTION: 0x00752CD0
bool CCItem::HandleMessage_RepairItemMessage(void* message)
{
    {
        GUI::GUIManager::Get()->PlayGUISound(0x4d, L"Click");
    }
    damaged.Slot21(0);
    return true;
}

// From src/Game/0x007532E0_ItemTemplate_ReadDisplay.cpp
// FUNCTION: 0x007532E0
void ItemTemplate::ReadDisplay(void* param_1, ECString* param_2, ECString* param_3, ECString* param_4, int* param_5)
{
    DisplayString* p3 = (DisplayString*)param_3;
    DisplayString* p4 = (DisplayString*)param_4;
    DisplayString* p2 = (DisplayString*)param_2;
    int* p5 = param_5;
    CResGFF* self = new CExoGFF(param_1, 0x7e9);
    if (self->unk5C == 0 ? 0 : self->unk5C) {
        unsigned int root;
        self->GetRootStruct(&root);
        int success = 0;
        struct IconString : DisplayString { char gsBuffer[0]; } icon;
        icon.FUN_004C2AB0(self->ReadFieldCExoString(&root, "Icon", &success, &icon));
        if (success == 0 || icon.size() == 0) {
            unsigned int v = self->ReadFieldINT(&root, "BaseItem", &success, 0);
            g_rules->GetString(6, v, 0xa980657e, &icon);
        } else {
            unsigned int idx = icon.FUN_004C1070(L'.');
            icon.FUN_004C2AB0(icon.Left(idx));
        }
        p3->FUN_004C2AB0(icon);

        LocString ls;
        ls = self->ReadFieldCExoLocString(&root, "LocalizedName", &success, ls);
        if (success != 0) {
            p2->FUN_004C2AB0(*ls.GetText());
        }

        LocString ld;
        ld = self->ReadFieldCExoLocString(&root, "Description", &success, ld);
        if (success != 0) {
            p4->FUN_004C2AB0(*ld.GetText());
        }

        int id = self->ReadFieldINT(&root, "AbilityID", &success, 0);
        if (success != 0) {
            *p5 = id;
        }
    }
    delete self;
}
