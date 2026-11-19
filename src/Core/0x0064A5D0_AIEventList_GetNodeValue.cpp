class PooledList {
public:
    int GetNodeValue(int);
};

class AIEventList {
public:
    PooledList* p;
    int GetNodeValue(int a0);
};
// FUNCTION: 0x0064A5D0
int AIEventList::GetNodeValue(int a0)
{
    return p->GetNodeValue(a0);
}
