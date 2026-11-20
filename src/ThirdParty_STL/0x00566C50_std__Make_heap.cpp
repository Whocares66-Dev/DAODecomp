struct Element { int a, b, c; };
namespace std {
void _Adjust_heap(Element* first, int hole, int bottom, Element value, int comp);
// Builds a heap over a range of 12-byte elements.
// FUNCTION: 0x00566C50 std::_Make_heap
void _Make_heap(Element* first, Element* last, int comp)
{
    int bottom = last - first;
    int hole = bottom / 2;
    if (hole > 0) {
        Element* p = first + hole;
        do {
            --hole;
            --p;
            _Adjust_heap(first, hole, bottom, *p, comp);
        } while (hole > 0);
    }
}
}
