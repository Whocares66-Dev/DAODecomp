#include <map>
#include <string>
namespace Multithreading
{
class Task;
class TaskDeque
{
  public:
    int base0, base4, unk8, unkC, unk10;
    Task *PopFront();
};
class TaskPriorityMap : public std::map<unsigned int, TaskDeque, std::greater<unsigned int> >
{
  public:
    Task *PopFront();
    static Task *s_nullTask;
};
} // namespace Multithreading
// FUNCTION: 0x004BC540
Multithreading::Task *Multithreading::TaskPriorityMap::PopFront()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        if (it->second.unk10 != 0)
            return it->second.PopFront();
    }
    return s_nullTask;
}
