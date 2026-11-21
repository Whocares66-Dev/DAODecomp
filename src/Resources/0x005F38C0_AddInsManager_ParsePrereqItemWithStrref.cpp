// Candidate for 0x005F38C0 AddInsManager::ParsePrereqItemWithStrref.

#include <string.h>
#include <stdlib.h>

namespace std {
class wstring {
    int pad[7];
public:
    // No escaping references: lets VC8 reuse the temporary string storage.
    __declspec(noalias) wstring();
    __declspec(noalias) wstring(const char* s);
    __declspec(noalias) ~wstring();
    __declspec(noalias) wstring& operator=(const wstring& other);
};

template<class T> struct vector {
    int unk0, unk4, unk8;
    void push_back(const T& v);
};
}

namespace Online {
class EntitlementInfo {
public:
    char microContentID[28];
    int productId;
    int strref;
    int title[7];

    EntitlementInfo();
    ~EntitlementInfo();
};
}

namespace NXU {
class TiXmlAttribute {
public:
    int pad0[5];
    char* nameData;
    char* valueData;
    void* Next();
};
}

namespace ECBase {
class ECString {
public:
static __declspec(noalias) void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

struct PrereqItem : Online::EntitlementInfo {};

class AddInsManager {
public:
    int pad0[0xB3];
    std::vector<PrereqItem> prereqItems;
    void ParsePrereqItemWithStrref(NXU::TiXmlAttribute* first_attribute);
};

// FUNCTION: 0x005F38C0
void AddInsManager::ParsePrereqItemWithStrref(NXU::TiXmlAttribute* first_attribute)
{
    Online::EntitlementInfo item;
    unsigned flags = 0;
    NXU::TiXmlAttribute*& attr = first_attribute;
    if (first_attribute != 0) {
        do {
            char* name = attr->nameData + 8;
            char* text = attr->valueData + 8;
            if (strcmp(name, "ProductID") == 0) {
                item.productId = atol(text);
                flags |= 1;
            } else if (strcmp(name, "microContentID") == 0) {
                { std::wstring temp(text); *(std::wstring*)item.microContentID = temp; }
                flags |= 2;
            } else if (strcmp(name, "strref") == 0) {
                item.strref = atol(text);
                flags |= 4;
            } else if (strcmp(name, "Title") == 0) {
                { std::wstring temp(text); *(std::wstring*)item.title = temp; }
                flags |= 8;
            } else {
                flags |= 0x10;
            }
            attr = (NXU::TiXmlAttribute*)attr->Next();
        } while (attr != 0);
        if (flags == 0xf) {
            prereqItems.push_back(*(PrereqItem*)&item);
            return;
        }
    }
    std::wstring msg;
    ECBase::ECString::Format(&msg, (unsigned short*)L"AddIns.xml : Invalid attribute data found in PrereqItem");
}


