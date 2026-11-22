// best attempt, score 4 (0 = match), openai:gpt-6.1-terra: NAME: 0x004DDDD0 std::uninitialized_fill_n<Gff4::Template *,unsigned int,Gff4::Template> cannot be right: real VC8 std::vector<Gff4::Template>::_Insert_n calls member _Ufill, and matched 0x004DDDD0 file instantiates std::vector<Gff4::Template>::_Ufill. 409 bytes match exactly; 7 checks.
#include <vector>
#define end end; vector(const vector&); void _Tidy() throw(); ~vector() throw() { _Tidy(); } vector& operator=(const vector&)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#undef end
template<> std::vector<Gff4::Template>::vector(const std::vector<Gff4::Template>&);
template<> void std::vector<Gff4::Template>::_Destroy(Gff4::Template*, Gff4::Template*) throw();
// FUNCTION: 0x004DE4E0 std::vector<Gff4::Template>::_Insert_n
template void std::vector<Gff4::Template>::_Insert_n(iterator, size_type, const Gff4::Template&);
