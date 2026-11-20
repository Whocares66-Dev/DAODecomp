#include <vector>
template<> void std::vector<void*>::_Tidy();
template<> __forceinline std::vector<void*>::~vector() { _Tidy(); }
struct Elem14 { int unk0; std::vector<void*> unk4; };
// FUNCTION: 0x004E88C0 std::vector<Elem14>::erase
template class std::vector<Elem14>;
