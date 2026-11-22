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
