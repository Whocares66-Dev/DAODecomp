#include <list>
#include <utility>

namespace ECBase
{
template <class T> class ECList
{
  public:
    typedef std::list<T> List;
    typedef std::pair<typename List::iterator, bool> iterator;
    List values;
    int unkC;
    T defaultValue;
    T &front(iterator &out);
};
} // namespace ECBase

// The address-library label names std::list::front, but callers use this
// ECList operation together with ECBase::ECList::GetNext on the same object.
// Returns the first element and starts iteration, or returns the default.
// FUNCTION: 0x005D7080 ECBase::ECList<int>::front
template <class T> T &ECBase::ECList<T>::front(iterator &out)
{
    if (values.empty())
    {
        out.second = false;
        return defaultValue;
    }
    out.first = values.begin();
    out.second = true;
    return *out.first;
}
template int &ECBase::ECList<int>::front(iterator &);
