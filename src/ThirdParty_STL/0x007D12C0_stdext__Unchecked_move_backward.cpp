#include <vector>
struct Elem24 {
    int d[6];
    Elem24& operator=(const Elem24&);
};
// FUNCTION: 0x007D12C0 stdext::_Unchecked_move_backward<Elem24*,Elem24*>
Elem24* (*g_move_backward)(Elem24*, Elem24*, Elem24*) =
    &stdext::_Unchecked_move_backward<Elem24*, Elem24*>;
