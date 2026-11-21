#include <stddef.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned size);
void __cdecl FxFree(void* p, unsigned size);

class FxObject {
public:
    virtual ~FxObject();
    __forceinline static void* operator new(size_t size) { return FxAlloc(size); }
    __forceinline static void operator delete(void* p, size_t size) { FxFree(p, size); }
};

class FxRefObject : public FxObject {
public:
    unsigned refs;
};

class FxString {
public:
    char* data;
    unsigned capacity;
    unsigned length;
};

class FxRefString : public FxRefObject {
public:
    FxString unk08;
    FxRefString(const char*);
};

} }

struct FxListNode {
    OC3Ent::Face::FxRefString* value;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;
    unsigned count;

    __forceinline void InitHead() {
        FxListNode* node = static_cast<FxListNode*>(OC3Ent::Face::FxAlloc(sizeof(FxListNode)));
        head = node;
        if (node) {
            node->next = 0;
            node->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }

    __forceinline FxListNode* End() {
        if (!head)
            InitHead();
        return head;
    }

    __forceinline FxListNode* Insert(FxListNode* pos, OC3Ent::Face::FxRefString* value) {
        FxListNode* node = static_cast<FxListNode*>(OC3Ent::Face::FxAlloc(sizeof(FxListNode)));
        FxListNode* prev = pos->prev;
        if (node) {
            node->value = value;
            node->next = pos;
            node->prev = prev;
        }
        node->prev->next = node;
        node->next->prev = node;
        ++count;
        return node;
    }
};

extern FxList* DAT_00C3FD28;

class FxTable {
public:
    bool FUN_00A09250(const char*, unsigned*);
    __declspec(noalias) bool FUN_00A09060(const char*, unsigned*);
};

extern FxTable DAT_00C3FD30;

namespace OC3Ent { namespace Face {
struct FxName {
    FxListNode* entry;
    void FUN_00A09490(const char*);
};
} }

// Replaces separators and quotes, interns the resulting name and retains its string.
// FUNCTION: 0x00A09490
void OC3Ent::Face::FxName::FUN_00A09490(const char* text) {
    char buffer[512];
    unsigned end = 0, i = 0;
    const char* src = text;
    char* dst = buffer;
    do {
        if (!*src) {
            end = i;
            break;
        }
        if (*src == '|')
            *dst = '_';
        else if (*src == '"')
            *dst = '\'';
        else
            *dst = *src;
        ++i;
        ++src;
        ++dst;
    } while (i < sizeof(buffer));

    buffer[end] = 0;
    unsigned found = 0;
    const unsigned char success = DAT_00C3FD30.FUN_00A09060(buffer, &found);
    if (success != 0U && found) {
        entry = reinterpret_cast<FxListNode*>(found);
    } else {
        FxRefString* value = new FxRefString(buffer);
        FxListNode* node = DAT_00C3FD28->Insert(DAT_00C3FD28->End(), value);
        entry = node;
        DAT_00C3FD30.FUN_00A09250(buffer, reinterpret_cast<unsigned*>(this));
    }
    ++entry->value->refs;
}

