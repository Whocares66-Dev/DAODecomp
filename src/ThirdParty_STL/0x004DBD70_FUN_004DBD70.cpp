struct Element { int a, b, c; };
void __cdecl FUN_004DB7B0(Element*, int, int, Element, int);
// Builds a heap over a range of 12-byte elements.
// FUNCTION: 0x004DBD70
void __cdecl FUN_004DBD70(Element* first, Element* last, int comp)
{
    int count = last - first;
    int parent = count / 2;
    if (parent > 0) {
        Element* p = first + parent;
        do {
            --parent;
            --p;
            FUN_004DB7B0(first, parent, count, *p, comp);
        } while (parent > 0);
    }
}
