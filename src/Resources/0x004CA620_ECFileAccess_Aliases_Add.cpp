namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    char FUN_004C1240(const ECString& other);
};
}

namespace ECFileAccess {
    struct AliasNode {
        std::wstring key;
        std::wstring value;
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
    if ((unsigned int)*(int*)((char*)name + 0x14) > 0) {
        ECFileAccess::AliasNode* cur = head;
        ECFileAccess::AliasNode* prev = 0;
        bool found = false;
        if (cur != 0) {
            do {
                if (found) {
                    goto done;
                }
                ECBase::ECString* k = (ECBase::ECString*)cur;
                if (k->operator==(*(ECBase::ECString*)name)) {
                    found = true;
                    cur = cur;
                } else {
                    if (k->FUN_004C1240(*(ECBase::ECString*)name) != 0) {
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
        n->key = *(std::wstring*)name;
        n->value = *(std::wstring*)path;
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
