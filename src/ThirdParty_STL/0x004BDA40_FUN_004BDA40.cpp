#include <map>
#include <deque>
namespace Multithreading { class Task; }
// Stand-in for the 20-byte mapped value; its original name is unknown.
struct Elem20 {
    std::deque<Multithreading::Task*> tasks;
    Elem20() {}
    Elem20(const Elem20& other) : tasks(other.tasks) {}
};
// Allocates a tree node and copies its key and task deque.
// FUNCTION: 0x004BDA40 std::_Tree::_Buynode
template class std::map<int, Elem20>;
