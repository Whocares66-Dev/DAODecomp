#include <vector>
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
struct Elem { int a, b; int c; volatile int d; std::vector<Gff4::Template> arr; };
// FUNCTION: 0x004DBEA0
Elem* FUN_004DBEA0(Elem* first, Elem* last, Elem* out) {
    if (first != last) {
        do {
            out->a = first->a;
            out->b = first->b;
            out->c = first->c;
            out->d = first->d;
            out->arr = first->arr;
            ++first;
            ++out;
        } while (first != last);
    }
    return out;
}

