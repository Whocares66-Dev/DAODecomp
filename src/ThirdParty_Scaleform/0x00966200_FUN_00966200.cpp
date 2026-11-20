struct IndexMap {
    int* entries;
    int Find(int key);
};
struct Wrapper {
    int pad0[0x29];
    IndexMap map;
    int Get(int key);
};
// Forwards a key lookup to the embedded index map and returns the matching entry value.\n// FUNCTION: 0x00966200
int Wrapper::Get(int key)
{
    int i = map.Find(key);
    if (i == -1)
        return 0;
    return map.entries[i * 2 + 1];
}
