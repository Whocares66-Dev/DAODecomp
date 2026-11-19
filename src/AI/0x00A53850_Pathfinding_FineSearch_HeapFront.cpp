void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
class FineSearch {
public:
    int HeapFront();
    int pad0[10];
    int* first;   // +0x28
    int* last;    // +0x2c
};
}

// FUNCTION: 0x00A53850
int Pathfinding::FineSearch::HeapFront()
{
    int* p = first;
    int n = p == 0 ? 0 : last - p;
    if (n == 0) {
        _invalid_parameter_noinfo();
        return *first;
    }
    return *p;
}
