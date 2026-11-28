void __cdecl _invalid_parameter_noinfo();

namespace Multithreading
{
class Task;

class TaskDeque
{
  public:
    bool Remove(Task *&task);
};
} // namespace Multithreading

namespace std
{
template <class T> struct greater;
template <class T> struct deque;

template <class K, class V, class C> struct map
{
    struct Pair
    {
        void *cont;
        void *node;
    };
    Pair *find(Pair *result, const K *key);
    void *unk0;
    void *end;
};
} // namespace std

namespace Multithreading
{
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task *>, std::greater<unsigned int> >
{
  public:
    struct Node
    {
        int pad0[4];
        TaskDeque deque;
    };

    bool Remove(Task *&task);
};
} // namespace Multithreading

struct Stub
{
    unsigned int GetDword_0x4_OfArg(Multithreading::Task *arg);
};

// FUNCTION: 0x004BCC80
bool Multithreading::TaskPriorityMap::Remove(Task *&task)
{
    bool flag = false;
    unsigned int key = ((Stub *)&flag)->GetDword_0x4_OfArg(task);
    std::map<unsigned int, std::deque<Task *>, std::greater<unsigned int> >::Pair result;
    std::map<unsigned int, std::deque<Task *>, std::greater<unsigned int> >::Pair *p = find(&result, &key);
    TaskPriorityMap *cont = (TaskPriorityMap *)p->cont;
    Node *node = (Node *)p->node;
    void *e = end;
    if (cont == 0 || cont != this)
    {
        _invalid_parameter_noinfo();
    }
    if (node != e)
    {
        if (cont == 0)
        {
            _invalid_parameter_noinfo();
        }
        if (node == cont->end)
        {
            _invalid_parameter_noinfo();
        }
        return node->deque.Remove(task);
    }
    return false;
}
