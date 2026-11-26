#include "ECBase/ECString.h"

void __cdecl ECMemory_Free(void* p);

namespace ECFileAccess {
    struct AliasNode {
        ECBase::ECString key;
        std::wstring value;
        AliasNode* next;
        ~AliasNode();
    };

    class Aliases {
    public:
        AliasNode* head;
        bool Remove(void* name);
    };
}

namespace ECFileAccess {
class JPGFileAccess {
public:
    bool ReadExifSoftwareTag(void* p, unsigned int a, unsigned int b);
    bool ReadExifMakerNote(void* p, unsigned int a, unsigned int b);
    bool ReadExifIfd(void* p, int offset);
};
}

// From src/Resources/0x004CA710_ECFileAccess_Aliases_Remove.cpp
// FUNCTION: 0x004CA710
bool ECFileAccess::Aliases::Remove(void* name)
{
    bool result = false;
    unsigned int len = *(unsigned int*)((char*)name + 0x14);
    if (len > 0) {
        ECFileAccess::AliasNode* prev = 0;
        ECFileAccess::AliasNode* node = head;
        while (node != 0) {
            if (node->key == *(const ECBase::ECString*)name) {
                if (prev != 0) {
                    prev->next = node->next;
                } else {
                    head = node->next;
                }
                node->~AliasNode();
                ECMemory_Free(node);
                result = true;
                break;
            }
            prev = node;
            node = node->next;
        }
    }
    return result;
}

// From src/Resources/0x004E3590_ECFileAccess_JPGFileAccess_ReadExifIfd.cpp
// FUNCTION: 0x004E3590
bool ECFileAccess::JPGFileAccess::ReadExifIfd(void* p, int offset)
{
    char* base = (char*)p;
    bool ok = true;
    unsigned short raw = *(unsigned short*)(base + offset);
    unsigned char* entry = (unsigned char*)(base + offset + 2);
    if (raw > 0) {
        unsigned int count = raw;
        do {
            unsigned int tag = *(unsigned short*)entry;
            bool r;
            switch (tag) {
            case 0x131:
                r = ReadExifSoftwareTag(p, *(unsigned int*)(entry + 8), *(unsigned int*)(entry + 4));
                break;
            case 0x8769:
                r = ReadExifIfd(p, *(int*)(entry + 8));
                break;
            case 0x927c:
                r = ReadExifMakerNote(p, *(unsigned int*)(entry + 8), *(unsigned int*)(entry + 4));
                break;
            default:
                entry += 12;
                continue;
            }
            ok = ok & r;
            entry += 12;
        } while (--count != 0);
    }
    return ok;
}
