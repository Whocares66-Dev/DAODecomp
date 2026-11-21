#include <vector>
struct TintBlock { int data[47]; TintBlock& operator=(const TintBlock&); };
// FUNCTION: 0x006AD6F0 stdext::_Unchecked_move_backward<TintBlock*,TintBlock*>
TintBlock* (*g_move)(TintBlock*, TintBlock*, TintBlock*) = &stdext::_Unchecked_move_backward<TintBlock*, TintBlock*>;
