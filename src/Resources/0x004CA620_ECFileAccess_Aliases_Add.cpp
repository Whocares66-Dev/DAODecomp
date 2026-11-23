#include "ECBase/ECString.h"
class AliasString : public ECBase::ECString {
public:
    __declspec(noinline) AliasString& FUN_004C2AB0(const ECBase::ECString& other) {
        assign(other);
        return *this;
    }
    __declspec(noinline) bool Less(const ECBase::ECString* other) {
        return other->compare(0, other->size(), c_str(), size()) < 0;
    }
};

namespace ECFileAccess {
    struct AliasNode {
        AliasString key;
        AliasString value;
        AliasNode* next;
        ~AliasNode() {}
    };

    class Aliases {
    public:
        AliasNode* head;
        bool Add(void* name, void* path);
    };
}

// FUNCTION: 0x004CA620
bool ECFileAccess::Aliases::Add(void* name, void* path)
{
    bool result = false;
    if (((ECBase::ECString*)name)->size() > 0) {
        ECFileAccess::AliasNode* cur = head;
        ECFileAccess::AliasNode* prev = 0;
        bool found = false;
        if (cur != 0) {
            do {
                if (found) {
                    goto done;
                }
                if (cur->key.operator==(*(ECBase::ECString*)name)) {
                    found = true;
                } else {
                    if (cur->key.Less((ECBase::ECString*)name) != 0) {
                        break;
                    }
                    prev = cur;
                    cur = cur->next;
                }
            } while (cur != 0);
            if (found) {
                goto done;
            }
        }
        ECFileAccess::AliasNode* n = new ECFileAccess::AliasNode;
        n->key.FUN_004C2AB0(*(ECBase::ECString*)name);
        n->value.FUN_004C2AB0(*(ECBase::ECString*)path);
        n->next = cur;
        if (prev != 0) {
            prev->next = n;
        } else {
            head = n;
        }
        result = true;
    }
done:
    return result;
}
