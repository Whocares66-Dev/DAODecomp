void __cdecl _invalid_parameter_noinfo();

namespace SmartData {

struct KV { int first; int second; };
struct TNode { void* left; void* parent; void* right; KV val; };
struct TTree { int unk0; TNode* head; };

class MapMemberIteratorImpl {
public:
    int unk0;
    int* map;
    TTree* owner;
    TNode* node;
    unsigned char valid;
    void* GetValue();
};

}

// FUNCTION: 0x00406840
void* SmartData::MapMemberIteratorImpl::GetValue()
{
    int* m = map;
    if (valid != 0) {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == owner->head) {
            _invalid_parameter_noinfo();
        }
        KV* p = &node->val;
        int r = p->first;
        __assume(p != 0);
        return (void*)r;
    }
    return *(void**)((char*)m + 0x2c);
}
