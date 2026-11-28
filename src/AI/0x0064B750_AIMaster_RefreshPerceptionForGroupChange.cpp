extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector;
template <class T> class _Vector_iterator
{
  public:
    const vector<T> *container;
    T *ptr;
    __forceinline _Vector_iterator(T *p, const vector<T> *v) : ptr(p), container(v)
    {
    }
    __forceinline _Vector_iterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline _Vector_iterator operator+(int n) const
    {
        _Vector_iterator t = *this;
        return t += n;
    }
    __forceinline T &operator*() const
    {
        return *ptr;
    }
};
template <class T> class vector
{
  public:
    unsigned int size() const;
    __forceinline unsigned int Count() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (!(i < Count()))
            _invalid_parameter_noinfo();
        return *(begin() + i);
    }
    __forceinline _Vector_iterator<T> begin()
    {
        return _Vector_iterator<T>(first, this);
    }
    int unk0;
    T *first;
    T *last;
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    __forceinline T &operator[](unsigned int i)
    {
        if (i < this->Count())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
} // namespace ECBase

class CCCreature
{
  public:
    int pad0[0x254 / 4];
    unsigned int areaId;
    int pad258[(0x3c0 - 0x258) / 4];
    unsigned int group;
    void QueuePerceivedOfGroup(unsigned int g);
};

class CArea
{
  public:
    int pad0[0x680 / 4];
    ECBase::ECDynArray<unsigned int> unk680;
};

class CClientExoApp
{
  public:
    CCCreature *GetControlledCreature();
    CArea *GetAreaById(unsigned int id);
    CCCreature *GetCreatureById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class AIMaster
{
  public:
    void RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB);
};

// FUNCTION: 0x0064B750
void AIMaster::RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB)
{
    if (g_clientExoApp->GetControlledCreature() != 0)
    {
        CArea *area = g_clientExoApp->GetAreaById(g_clientExoApp->GetControlledCreature()->areaId);
        if (area != 0)
        {
            ECBase::ECDynArray<unsigned int> *v = &area->unk680;
            unsigned int i = 0;
            if (v->size() > 0)
            {
                do
                {
                    CCCreature *c = g_clientExoApp->GetCreatureById((*v)[i]);
                    if (c != 0)
                    {
                        if (c->group == groupA)
                        {
                            c->QueuePerceivedOfGroup(groupB);
                        }
                        else if (c->group == groupB)
                        {
                            c->QueuePerceivedOfGroup(groupA);
                        }
                    }
                    ++i;
                } while (i < v->size());
            }
        }
    }
}
