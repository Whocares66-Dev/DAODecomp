namespace Multithreading {

class TaskGroup {
public:
    int Execute(float dt);
    void RunNextTask();
    int pad0[6];
    unsigned char flag18;
    unsigned char flag19;
};

}

// FUNCTION: 0x004D7D40
int Multithreading::TaskGroup::Execute(float dt)
{
    RunNextTask();
    if (this->flag19 != 0) {
        this->flag18 = 1;
    }
    return 3;
}
