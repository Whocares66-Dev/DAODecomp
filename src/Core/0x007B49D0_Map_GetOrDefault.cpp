void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> struct _Tree
{
    int unk0;
    int head;
    void *find(void *outIterator, const unsigned int *key);
};
} // namespace std

struct Map : std::_Tree<unsigned int>
{
    void *GetOrDefault(unsigned int *key);
};

struct TreeIterStub
{
    int node;
    int second;
};

// FUNCTION: 0x007B49D0
void *Map::GetOrDefault(unsigned int *key)
{
    TreeIterStub it;
    TreeIterStub *p = (TreeIterStub *)find(&it, key);
    int first = p->node;
    int second = p->second;
    int h = head;
    if (first == 0 || first != (int)this)
        _invalid_parameter_noinfo();
    if (second != h)
    {
        if (first == 0)
            _invalid_parameter_noinfo();
        if (second == *(int *)(first + 4))
            _invalid_parameter_noinfo();
        return (void *)(second + 0x10);
    }
    return (void *)((int)this + 0x10);
}
