class PooledList {
public:
    int RemoveNode(int);
};

class AIEventList {
public:
    PooledList* p;
    int RemoveNode(int a0);
};
// FUNCTION: 0x00A3BBA0
int AIEventList::RemoveNode(int a0)
{
    return p->RemoveNode(a0);
}
