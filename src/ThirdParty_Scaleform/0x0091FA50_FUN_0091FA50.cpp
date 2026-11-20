struct Data { unsigned flags; int pad[2]; int value; };
struct Cache { int* FUN_009803E0(int*, unsigned); };
struct CacheHolder { int pad[0x23c / 4]; Cache cache; };
struct Owner {
    int pad0[0x78 / 4];
    CacheHolder* holder;
    int** FUN_0091FA50(int** out, Data** input);
};
// Forwards a masked value and payload to the cache, then stores the returned pointer.
// FUNCTION: 0x0091FA50
int** Owner::FUN_0091FA50(int** out, Data** input) {
    CacheHolder* h = holder;
    Data* data = *input;
    unsigned flags = data->flags & 0x7fffffff;
    int* result = h->cache.FUN_009803E0(&data->value, flags);
    ++result[3];
    *out = result;
    return out;
}
