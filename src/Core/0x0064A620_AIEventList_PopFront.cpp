class PooledList {
public:
    int PopFront();
};

class AIEventList {
public:
    PooledList* p;
    int PopFront();
};
// FUNCTION: 0x0064A620
int AIEventList::PopFront()
{
    return p->PopFront();
}
