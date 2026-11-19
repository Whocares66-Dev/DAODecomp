class PooledList {
public:
    int InsertAfter(int, int);
};

class AIEventList {
public:
    PooledList* p;
    int InsertAfter(int a0, int a1);
};
// FUNCTION: 0x0064A5A0
int AIEventList::InsertAfter(int a0, int a1)
{
    return p->InsertAfter(a0, a1);
}
