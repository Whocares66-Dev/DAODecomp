#include <list>
namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
    T defaultValue;
    T PopFront();
};
}
// FUNCTION: 0x005671E0
template<> unsigned int Core::ListQueue<unsigned int>::PopFront()
{
    if (!empty()) {
        unsigned int value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}
