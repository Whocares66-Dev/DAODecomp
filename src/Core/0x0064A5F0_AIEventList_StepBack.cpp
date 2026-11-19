class PooledList {
public:
    int StepBack(int);
};

class AIEventList {
public:
    PooledList* p;
    int StepBack(int a0);
};
// FUNCTION: 0x0064A5F0
int AIEventList::StepBack(int a0)
{
    return p->StepBack(a0);
}
