namespace OC3Ent { namespace Face {

void* FxAlloc(unsigned size);
void FxFree(void* ptr, unsigned size);

class FxClass;
class FxRefString {
public:
    virtual FxClass* GetClass() const;
    virtual void vf04();
    virtual ~FxRefString();

    unsigned refs;
    char* text;
    unsigned capacity;
    unsigned length;
};

struct FxName {
    FxRefString** entry;
    static FxName NullName;
};

} }

using namespace OC3Ent::Face;

struct FxState;
void __fastcall FUN_00A09850(FxState*);
extern FxState DAT_00C3FD30;
extern FxName DAT_00C4BD5C;
extern FxName DAT_00C4BD48;

struct FxListNode {
    FxRefString* value;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;
    unsigned count;

    __forceinline FxListNode* Head() {
        if (!head) {
            FxListNode* sentinel = static_cast<FxListNode*>(FxAlloc(sizeof(FxListNode)));
            head = sentinel;
            if (sentinel) {
                sentinel->next = 0;
                sentinel->prev = 0;
            }
            head->next = head;
            head->prev = head;
        }
        return head;
    }

    __declspec(noalias) FxListNode** FUN_00A0A2A0(FxListNode** __restrict result, FxRefString* const& key);
};

extern FxList* DAT_00C3FD28;

// Releases each distinct string once, clears duplicate references, and frees the name table.
// FUNCTION: 0x00A09BB0
void FUN_00A09BB0() {
    FUN_00A09850(&DAT_00C3FD30);
    FxListNode* node = DAT_00C3FD28->Head()->next;
    FxListNode* end = DAT_00C3FD28->Head();
    for (; node != end; node = node->next) {
        if (node->value) {
            FxRefString* key = node->value;
            key->~FxRefString();
            FxFree(node->value, sizeof(FxRefString));
            node->value = 0;
            FxListNode* result;
            FxListNode* found = *DAT_00C3FD28->FUN_00A0A2A0(&result, key);
            while (found != end) {
                found->value = 0;
                found = *DAT_00C3FD28->FUN_00A0A2A0(&result, key);
            }
        }
    }

    FxList* list = DAT_00C3FD28;
    FxListNode* head;
    if (DAT_00C3FD28 && (head = DAT_00C3FD28->head)) {
        node = head->next;
        if (node != head) {
            do {
                FxListNode* old = node;
                node = node->next;
                FxFree(old, sizeof(FxListNode));
            } while (node != list->head);
        }
        FxFree(list->head, sizeof(FxListNode));
        list->head = 0;
        list->count = 0;
    }
    FxFree(DAT_00C3FD28, sizeof(FxList));
    DAT_00C3FD28 = 0;
    FxName::NullName.entry = 0;
    DAT_00C4BD5C.entry = 0;
    DAT_00C4BD48.entry = 0;
}

