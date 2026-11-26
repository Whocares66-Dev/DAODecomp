class Stub {
public:
    int GetDword_0x0();
};

namespace Multithreading {

class TaskGroup {
public:
    void RunNextTask();
    void RunInline();
    char pad0[0x18];
    unsigned char flag18;
    unsigned char flag19;
    char pad1[2];
    Stub waiter;
};

}

// FUNCTION: 0x004D7CA0
void Multithreading::TaskGroup::RunInline()
{
    do {
        RunNextTask();
    } while (waiter.GetDword_0x0() >= 0);
    this->flag19 = 1;
    this->flag18 = 1;
}
