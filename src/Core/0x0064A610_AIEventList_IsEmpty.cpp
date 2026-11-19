// Candidate for 0x0064A610 AIEventList::IsEmpty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AIEventList {
public:
    int* firstEvent;
    int IsEmpty();
};

// FUNCTION: 0x0064A610
int AIEventList::IsEmpty()
{
    return *firstEvent == 0;
}
