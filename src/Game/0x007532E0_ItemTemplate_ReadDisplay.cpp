#include <windows.h>
#include "CRules.h"

namespace std {
class wstring {
public:
    char pad0[0x14];
    int size;
    char pad1[4];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned int rfind(wchar_t c);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString Left(unsigned int count);
};
}

class LocString {
public:
    unsigned char resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    LocString();
    void* GetText();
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
    ECBase::ECString ReadFieldCExoString(void* structRef, char* label, int* success, void* defaultValue);
    LocString ReadFieldCExoLocString(void* structRef, char* label, int* success, const LocString& defaultValue);
};

class CExoGFF : public CResGFF {
public:
    CExoGFF(void* name, unsigned short resType);
};

class ItemTemplate {
public:
    static void ReadDisplay(void* param_1, std::wstring* param_2, std::wstring* param_3, std::wstring* param_4, int* param_5);
};

// FUNCTION: 0x007532E0
void ItemTemplate::ReadDisplay(void* param_1, std::wstring* param_2, std::wstring* param_3, std::wstring* param_4, int* param_5)
{
    std::wstring* p3 = param_3;
    std::wstring* p4 = param_4;
    std::wstring* p2 = param_2;
    int* p5 = param_5;
    CResGFF* self = new CExoGFF(param_1, 0x7e9);
    if (self->unk5C == 0 ? 0 : self->unk5C) {
        unsigned int root;
        self->GetRootStruct(&root);
        int success = 0;
        std::wstring icon;
        icon = self->ReadFieldCExoString(&root, "Icon", &success, &icon);
        if (success == 0 || icon.size == 0) {
            unsigned int v = self->ReadFieldINT(&root, "BaseItem", &success, 0);
            g_rules->GetString(6, v, 0xa980657e, &icon);
        } else {
            unsigned int idx = icon.rfind(L'.');
            icon = ((ECBase::ECString*)&icon)->Left(idx);
        }
        *p3 = icon;

        LocString ls;
        ls = self->ReadFieldCExoLocString(&root, "LocalizedName", &success, ls);
        if (success != 0) {
            *p2 = *(std::wstring*)ls.GetText();
        }

        LocString ld;
        ld = self->ReadFieldCExoLocString(&root, "Description", &success, ld);
        if (success != 0) {
            *p4 = *(std::wstring*)ld.GetText();
        }

        int id = self->ReadFieldINT(&root, "AbilityID", &success, 0);
        if (success != 0) {
            *p5 = id;
        }
    }
    delete self;
}


