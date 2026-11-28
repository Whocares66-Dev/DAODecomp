namespace std
{
template <class K, class V> struct map
{
    void *find(void *outIterator, int *key);
};
} // namespace std

void __cdecl _invalid_parameter_noinfo();

struct Map
{
    int unk0;
    int size;
    void *FindValue(int *key);
};

struct MapIter
{
    int first;
    int second;
};

// FUNCTION: 0x005D0AB0
void *Map::FindValue(int *key)
{
    MapIter it;
    MapIter *piVar4 = (MapIter *)reinterpret_cast<std::map<int, void *> *>(this)->find(&it, key);
    int pvVar1 = piVar4->first;
    int iVar2 = piVar4->second;
    int iVar3 = size;
    if (pvVar1 == 0 || pvVar1 != (int)this)
    {
        _invalid_parameter_noinfo();
    }
    if (iVar2 != iVar3)
    {
        if (pvVar1 == 0)
        {
            _invalid_parameter_noinfo();
        }
        if (iVar2 == *(int *)(pvVar1 + 4))
        {
            _invalid_parameter_noinfo();
        }
        return (void *)(iVar2 + 0x10);
    }
    return (void *)((int)this + 0x10);
}
