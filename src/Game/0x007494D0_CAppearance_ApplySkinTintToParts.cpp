namespace std
{
struct wstring
{
    int pad[7];
    ~wstring();
};
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    unsigned int size();
    static T s_default;
};
} // namespace std
struct TintBlock
{
    std::wstring name;
    int unk1C[(0xbc - 0x1c) / 4];
    void CopySkinColor(TintBlock *dst, const TintBlock *src);
};
class CAppearance
{
  public:
    void ApplySkinTintToParts(TintBlock tint, std::vector<TintBlock> *parts);
};
// FUNCTION: 0x007494D0
void CAppearance::ApplySkinTintToParts(TintBlock tint, std::vector<TintBlock> *parts)
{
    unsigned int i = 0;
    int off = 0;
    if (parts->size() > 0)
    {
        do
        {
            TintBlock *dst;
            if (parts->first == 0 || i >= (unsigned int)(parts->last - parts->first))
                dst = &std::vector<TintBlock>::s_default;
            else
                dst = (TintBlock *)((char *)(TintBlock *volatile &)parts->first + off);
            ((TintBlock *)this)->CopySkinColor(dst, &tint);
            ++i;
            off += 0xbc;
        } while (i < parts->size());
    }
}
