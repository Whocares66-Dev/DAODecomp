#include <list>
#include <string>

template <> std::list<std::wstring>::~list();
template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);
template <> std::basic_string<wchar_t>::~basic_string();
namespace Core
{
template <class T> class ListQueue : public std::list<T>
{
  public:
    T defaultValue;
    T PopFront();
};
} // namespace Core
// FUNCTION: 0x00616E50
template <> std::wstring Core::ListQueue<std::wstring>::PopFront()
{
    if (!empty())
    {
        std::wstring value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}
