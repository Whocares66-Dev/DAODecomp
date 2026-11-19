class TreeClipCache {
public:
    ~TreeClipCache();
};

void __cdecl ECMemoryFree(void* p);

struct MapNode {
    int pad0;
    MapNode* next;
    char pad1[0x28 - 8];
    TreeClipCache* cache;
};

struct FindResult {
    MapNode* head;
    MapNode* node;
    bool found;
};

void __cdecl _invalid_parameter_noinfo();

class AnimBase {
public:
    void FUN_005B7C50(unsigned int* out, MapNode* head, MapNode* node);
    void EraseSharedTreeClipCache(FindResult* r);
};

// FUNCTION: 0x00A61FC0
void AnimBase::EraseSharedTreeClipCache(FindResult* r)
{
    unsigned int local[2];

    if (r->found) {
        if (r->head == 0) {
            _invalid_parameter_noinfo();
        }
        if (r->node == r->head->next) {
            _invalid_parameter_noinfo();
        }
        TreeClipCache* p = r->node->cache;
        if (p != 0) {
            p->~TreeClipCache();
            ECMemoryFree(p);
        }
        FUN_005B7C50(local, r->head, r->node);
        r->found = false;
    }
}
