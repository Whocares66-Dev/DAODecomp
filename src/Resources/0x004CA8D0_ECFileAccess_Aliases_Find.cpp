namespace ECBase {
    class ECString {
    public:
        int pad0[5];
        unsigned int length;
        int pad1;
        bool operator==(const void* other);
    };
}

namespace ECFileAccess {
    struct AliasNode {
        ECBase::ECString key;
        ECBase::ECString value;
        AliasNode* next;
    };

    class Aliases {
    public:
        AliasNode* head;
        const void* Find(const void* name);
    };
}

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x004CA8D0
const void* ECFileAccess::Aliases::Find(const void* name)
{
    if (((const ECBase::ECString*)name)->length > 0) {
        for (AliasNode* node = head; node != 0; node = node->next) {
            if (node->key == name) {
                return &node->value;
            }
        }
    }
    return &g_emptyString;
}
