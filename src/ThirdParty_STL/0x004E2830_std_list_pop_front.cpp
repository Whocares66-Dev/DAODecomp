#include <list>
#include <string>
#include <utility>

template<> std::list<std::wstring>::~list();

namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
    T defaultValue;
    T PopFront();
};
}

typedef std::pair<std::wstring, std::pair<std::list<std::wstring>, std::wstring> > IniSection;

// Returns the first queued section, or the queue's default value when empty.
// Core::ListQueue is evidenced by identical PopFront specializations at 0x00616E50 and 0x005671E0.
// FUNCTION: 0x004E2830
template<> IniSection Core::ListQueue<IniSection>::PopFront()
{
    if (!empty()) {
        IniSection value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}
