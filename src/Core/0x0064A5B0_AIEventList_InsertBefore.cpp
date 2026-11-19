class PooledList {
public:
    int InsertBefore(int, int);
};

class AIEventList {
public:
    PooledList* p;
    int InsertBefore(int a0, int a1);
};
// FUNCTION: 0x0064A5B0
int AIEventList::InsertBefore(int a0, int a1)
{
    return p->InsertBefore(a0, a1);
}
