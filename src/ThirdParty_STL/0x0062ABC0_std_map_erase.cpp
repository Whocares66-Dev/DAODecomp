#include <list>
#include <utility>
// The iterator/bool API and the CooldownManager callers identify an ECList
// wrapper.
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
    iterator erase(iterator *p);
};
} // namespace ECBase
template <> std::pair<std::list<void *>::iterator, bool>::pair();
template <> std::list<void *>::iterator std::list<void *>::erase(iterator);
// Erases the stored iterator and reports whether its successor is not the end.
// FUNCTION: 0x0062ABC0 ECBase::ECList<void*>::erase
template <class T> typename ECBase::ECList<T>::iterator ECBase::ECList<T>::erase(iterator *p)
{
    iterator result;
    if (p->second)
    {
        p->second = false;
        result.first = values.erase(p->first);
        if (result.first != values.end())
            result.second = true;
    }
    return result;
}
template ECBase::ECList<void *>::iterator ECBase::ECList<void *>::erase(iterator *);
