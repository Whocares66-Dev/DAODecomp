namespace OC3Ent { namespace Face {
void * __cdecl FxAlloc(unsigned int);
} }

struct FxListNode {
    int value;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;

    __forceinline FxListNode* Head() {
        if (head == 0) {
            FxListNode* n = (FxListNode*)OC3Ent::Face::FxAlloc(sizeof(FxListNode));
            head = n;
            if (n) {
                n->next = 0;
                n->prev = 0;
            }
            head->next = head;
            head->prev = head;
        }
        return head;
    }

    // Finds the first node whose value equals *val; *it is the result.
    FxListNode** FUN_00A0A2A0(FxListNode** __restrict it, const int* val);
};

// FUNCTION: 0x00A0A2A0
FxListNode** FxList::FUN_00A0A2A0(FxListNode** __restrict it, const int* val)
{
    FxListNode* b = Head()->next;
    *it = b;
    if (head == 0) {
        FxListNode* n = (FxListNode*)OC3Ent::Face::FxAlloc(sizeof(FxListNode));
        head = n;
        if (n) {
            n->next = 0;
            n->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }
    FxListNode* end = head;
    if (*it != end) {
        int v = *val;
        do {
            if ((*it)->value == v)
                return it;
            *it = (*it)->next;
        } while (*it != end);
    }
    return it;
}

