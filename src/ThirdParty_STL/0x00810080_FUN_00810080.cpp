// Candidate for 0x00501CC0 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::_Tidy

struct Map;

struct TreeIter {
    Map* tree;
    void* node;
    TreeIter(Map* t, void* n) : tree(t), node(n) {}
};

struct Map {
    int unk0;
    void* head;
    int size;
    TreeIter erase(TreeIter first, TreeIter last);
    void _Tidy();
};

void __cdecl operator_delete(void* p);

// FUNCTION: 0x00810080
void Map::_Tidy()
{
    erase(TreeIter(this, *(void**)head), TreeIter(this, head));
    operator_delete(head);
    head = 0;
    size = 0;
}
