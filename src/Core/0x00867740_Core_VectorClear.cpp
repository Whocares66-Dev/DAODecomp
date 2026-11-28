#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Elem12A
{
    int d[3];
    bool operator==(const Elem12A &o) const
    {
        return d[0] == o.d[0];
    }
    bool operator<(const Elem12A &o) const
    {
        return d[0] < o.d[0];
    }
};

class Core
{
  public:
    template <class T> void VectorClear(bool release);
};

// FUNCTION: 0x00867740
template <class T> void Core::VectorClear(bool release)
{
    std::vector<T> &v = *(std::vector<T> *)this;
    if (release)
    {
        v.erase(v.begin(), v.end());
        std::vector<T>().swap(v);
    }
    else
    {
        if (!v.empty())
        {
            v.resize(0);
        }
    }
}

template void Core::VectorClear<Elem12A>(bool);
