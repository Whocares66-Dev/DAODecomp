namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned int size);

struct FxName {
    struct Entry;
    mutable Entry** entry;
    static Entry** NullName;

    __forceinline Entry** GetEntry() const
    {
        if (entry)
            return entry;
        entry = NullName;
        return entry;
    }

    __forceinline bool operator==(const FxName& other) const
    {
        if (entry)
            return *entry == *other.entry;
        return *GetEntry() == *other.entry;
    }
};

class FxActor {
public:
    int unk0;
    FxName name;

    static FxActor* FindActor(const FxName& name);
};

} }

using namespace OC3Ent::Face;

struct FxListNode {
    FxActor* actor;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;
};

extern FxList* DAT_00C4BD40;

__forceinline FxListNode* GetHead(FxList* list)
{
    if (!list->head) {
        FxListNode* node = static_cast<FxListNode*>(FxAlloc(sizeof(FxListNode)));
        list->head = node;
        if (node) {
            node->next = 0;
            node->prev = 0;
        }
        list->head->next = list->head;
        list->head->prev = list->head;
    }
    return list->head;
}

// FUNCTION: 0x00A0A6B0
FxActor* FxActor::FindActor(const FxName& name)
{
    if (DAT_00C4BD40) {
        FxListNode* it = GetHead(DAT_00C4BD40)->next;
        FxListNode* end = GetHead(DAT_00C4BD40);
        for (; it != end; it = it->next) {
            if (it != end && it->actor->name == name)
                return it->actor;
        }
    }
    return 0;
}
