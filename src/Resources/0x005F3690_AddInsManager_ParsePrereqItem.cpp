#include <string.h>
#include <stdlib.h>

namespace std {
class wstring {
    int a;
public:
    wchar_t buf[8];
    int size;
    int cap;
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
    std::wstring microContentID;
    int productId;
    int strref;
    std::wstring title;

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

class TiXmlElement;
struct PrereqItem : Online::EntitlementInfo {};

class AddInsManager {
public:
    int pad0[0xB3];
    std::vector<PrereqItem> prereqItems;
    __declspec(noalias) std::wstring ReadLocalizedText(TiXmlElement* node);
    void ParsePrereqItem(NXU::TiXmlAttribute* first_attribute, void* out_item);
};

// FUNCTION: 0x005F3690
void AddInsManager::ParsePrereqItem(NXU::TiXmlAttribute* first_attribute, void* out_item)
{
    Online::EntitlementInfo item;
    unsigned flags = 0;
    if (first_attribute != 0) {
        do {
            char* name = first_attribute->nameData + 8;
            char* text = first_attribute->valueData + 8;
            if (strcmp(name, "ProductID") == 0) {
                item.productId = atol(text);
                flags |= 1;
            } else if (strcmp(name, "microContentID") == 0) {
                {
                    std::wstring temp(text);
                    item.microContentID = temp;
                }
                flags |= 2;
            } else if (strcmp(name, "Title") == 0) {
                {
                    std::wstring temp(text);
                    item.title = temp;
                }
                std::wstring loc = ReadLocalizedText((TiXmlElement*)out_item);
                if (loc.size != 0) {
                    item.title = loc;
                }
                flags |= 4;
            } else {
                flags |= 0x10;
            }
            first_attribute = (NXU::TiXmlAttribute*)first_attribute->Next();
        } while (first_attribute != 0);
        if (flags == 7) {
            prereqItems.push_back(*(PrereqItem*)&item);
            return;
        }
    }
    std::wstring msg;
    ECBase::ECString::Format(&msg, (unsigned short*)L"AddIns.xml : Invalid attribute data found in PrereqItem");
}
