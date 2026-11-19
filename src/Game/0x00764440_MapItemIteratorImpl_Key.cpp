void __cdecl _invalid_parameter_noinfo();

struct KV { int first; int second; };
struct TNode { void* left; void* parent; void* right; KV val; };
struct TTree { int unk0; TNode* head; };

struct TIter {
    TTree* owner;
    TNode* node;
    __forceinline KV& deref() const {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == owner->head) {
            _invalid_parameter_noinfo();
        }
        return node->val;
    }
    __forceinline KV* arrow() const { return &deref(); }
};

class MapItemIteratorImpl {
public:
    int Key();
    int unk0;
    int* map;
    TIter it;
    unsigned char valid;
};

// FUNCTION: 0x00764440
int MapItemIteratorImpl::Key() {
    int* m = map;
    if (valid) {
        KV* p = it.arrow();
        int r = p->first;
        __assume(p != 0);
        return r;
    }
    return m[3];
}
