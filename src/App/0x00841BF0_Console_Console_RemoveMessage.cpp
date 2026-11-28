extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Console
{
class ConsoleString
{
  public:
    virtual ~ConsoleString();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual int GetId();
};
} // namespace Console

namespace std
{
template <class T> class vector
{
  public:
    static T s_default;
};
template <> class vector<Console::ConsoleString *>
{
  public:
    static Console::ConsoleString *s_default;
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    int unk0;
    T *begin;
    T *end;
    int unkC;
    __forceinline T &operator[](unsigned index)
    {
        if (!(index < Count()))
            _invalid_parameter_noinfo();
        return *(begin + index);
    }
    __forceinline T *At(unsigned index)
    {
        if (index < Count())
            return &(*this)[index];
        return &std::vector<T>::s_default;
    }
    __forceinline unsigned int Count()
    {
        return begin == 0 ? 0 : (unsigned)(((int)end - (int)begin) >> 2);
    }
    void RemoveAt(unsigned int index);
};
} // namespace ECBase

namespace ECMemory
{
}

namespace Console
{
class Console
{
  public:
    int pad0[0x58 / 4];
    ECBase::ECDynArray<ConsoleString *> msgs;
    ECBase::ECDynArray<unsigned int> ids;
    void RemoveMessage(int id);
};
} // namespace Console

// FUNCTION: 0x00841BF0
void Console::Console::RemoveMessage(int id)
{
    unsigned index = 0;
    for (; index < msgs.Count(); ++index)
    {
        if (msgs.At(index)[0]->GetId() != id)
            continue;
        ::operator delete(*(void **)ids.At(index));
        ConsoleString **t = msgs.At(index);
        if (*t != 0)
        {
            delete *t;
        }
        ids.RemoveAt(index);
        ((ECBase::ECDynArray<unsigned int> *)&msgs)->RemoveAt(index);
    }
}
