void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> struct vector
{
    struct iterator
    {
        void *cont;
        void *ptr;
    };
    iterator erase(iterator first, iterator last);
    int unk0;
    void *first;
    void *last;
};

struct RemoveIter
{
    void *cont;
    void *ptr;
};

RemoveIter *__cdecl remove(RemoveIter *result, void *firstContainer, void *first, void *lastContainer, void *last,
                           const void *value);
} // namespace std

struct AbilityHeader;

class MinimizedAbilityHeaderList : public std::vector<AbilityHeader>
{
  public:
    void Remove(const void *value);
};

// FUNCTION: 0x006AFF00
void MinimizedAbilityHeaderList::Remove(const void *value)
{
    std::RemoveIter tmp;
    void *pvVar1 = last;
    if (first > last)
    {
        _invalid_parameter_noinfo();
    }
    void *lastL = last;
    if (first > lastL)
    {
        _invalid_parameter_noinfo();
    }
    void *firstL = first;
    if (firstL > last)
    {
        _invalid_parameter_noinfo();
    }
    std::RemoveIter *r = std::remove(&tmp, this, firstL, this, lastL, value);
    std::vector<AbilityHeader>::iterator b;
    b.cont = this;
    b.ptr = pvVar1;
    erase(*(std::vector<AbilityHeader>::iterator *)r, b);
}
