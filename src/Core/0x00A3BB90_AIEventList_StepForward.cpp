class PooledList {
public:
    int StepForward(int);
};

class AIEventList {
public:
    PooledList* p;
    int StepForward(int a0);
};
// FUNCTION: 0x00A3BB90
int AIEventList::StepForward(int a0)
{
    return p->StepForward(a0);
}
