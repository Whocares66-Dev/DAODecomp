void __cdecl _invalid_parameter_noinfo();

struct Map;

struct TreeIter {
    Map* tree;
    void* node;
    bool valid;
};

struct Map {
    int unk0;
    void* head;
    int size;
    int pad0[1];
    int defaultValue;
    void* ValueOrDefault(const TreeIter& found) const;
};

// FUNCTION: 0x0050B4D0
void* Map::ValueOrDefault(const TreeIter& found) const
{
    if (found.valid)
    {
        if (found.tree == 0)
            _invalid_parameter_noinfo();
        if (found.node == found.tree->head)
            _invalid_parameter_noinfo();
        return (char*)found.node + 0x10;
    }
    return (char*)this + 0x10;
}
