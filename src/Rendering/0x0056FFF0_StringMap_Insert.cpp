namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class A, class B> struct pair
{
    int pad[27];
    pair(void *key, void *value);
    ~pair();
};
} // namespace std

template <class T> struct StringMap
{
    int pad0[0x11];
    void *FUN_0056F450(int *out, void *p);
    unsigned char Insert(void *key, void *value);
};

// FUNCTION: 0x0056FFF0
template <class T> unsigned char StringMap<T>::Insert(void *key, void *value)
{
    int out[3];
    unsigned char r = ((unsigned char *)FUN_0056F450(out, &std::pair<std::wstring, void *>(key, value)))[8];
    return r;
}

template unsigned char StringMap<int>::Insert(void *key, void *value);
