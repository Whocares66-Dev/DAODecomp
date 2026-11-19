class PooledList {
public:
    int PushBack(int);
};

class AIEventList {
public:
    PooledList* p;
    int PushBack(int a0);
};
// FUNCTION: 0x0064A590
int AIEventList::PushBack(int a0)
{
    return p->PushBack(a0);
}
