#include <windows.h>

namespace Multithreading
{

class AtomicInt
{
  public:
    int PostDecrement();
    void Exchange(LONG v);
    LONG volatile value;
};

class Task
{
  public:
    virtual ~Task();
    virtual void RunInline();
    virtual int Execute(float dt);
};

extern Task *DAT_00C2C098;

} // namespace Multithreading

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> class vector
{
  public:
    unsigned int size() const
    {
        return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (i >= size())
            _invalid_parameter_noinfo();
        return *(_Myfirst + i);
    }
    __forceinline T &get(unsigned i, T &fallback)
    {
        return i < size() ? (*this)[i] : fallback;
    }
    int _Alval;
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
};
} // namespace std

namespace Multithreading
{

class TaskGroup
{
  public:
    virtual ~TaskGroup();
    virtual void RunInline();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned int GetTaskCount();
    void RunNextTask();
    int pad4[6];
    AtomicInt atomicA;
    AtomicInt atomicB;
    std::vector<Task *> tasks;
};

} // namespace Multithreading

// FUNCTION: 0x004D7C40
void Multithreading::TaskGroup::RunNextTask()
{
    int idx = atomicA.PostDecrement();
    if (idx >= 0)
    {
        Task *&t = tasks.get(idx, DAT_00C2C098);
        t->Execute(1.0f);
        atomicB.PostDecrement();
    }
    else
    {
        atomicA.Exchange(-1);
    }
}
