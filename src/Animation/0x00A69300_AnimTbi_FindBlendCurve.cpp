namespace std
{
template <class A, class B> struct pair
{
    A first;
    B second;
};
template <class K, class V> struct map
{
    V *FindValueAddress(const K *key);
};
} // namespace std

class AnimTbi
{
  public:
    char pad0[0x20];
    std::map<std::pair<const wchar_t *, const wchar_t *>, void *> blendCurves;
    void *FindBlendCurve(void *fromClip, void *toClip);
};

// FUNCTION: 0x00A69300
void *AnimTbi::FindBlendCurve(void *fromClip, void *toClip)
{
    std::pair<void *, void *> key;
    key.first = fromClip;
    key.second = toClip;
    void **p = (void **)blendCurves.FindValueAddress((const std::pair<const wchar_t *, const wchar_t *> *)&key);
    return *p;
}
