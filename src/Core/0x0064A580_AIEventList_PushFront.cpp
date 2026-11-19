class PooledList {
public:
    int PushFront(int);
};

class AIEventList {
public:
    PooledList* p;
    int PushFront(int a0);
};
// FUNCTION: 0x0064A580
int AIEventList::PushFront(int a0)
{
    return p->PushFront(a0);
}
