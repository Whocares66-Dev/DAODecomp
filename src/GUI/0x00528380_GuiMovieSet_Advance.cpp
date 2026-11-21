class GuiMovieSet;
namespace std {
template<class T> class _Tree {
public:
 struct const_iterator {
  GuiMovieSet* owner;
  int* node;
  unsigned char valid;
  void _Inc();
 };
};
}
void __cdecl _invalid_parameter_noinfo();
class GuiMovieSet {
public:
 void* unk0;
 int* head;
 void* unk8;
 void* unkC;
 void* Advance(void* iterator);
};
// FUNCTION: 0x00528380
void* GuiMovieSet::Advance(void* iterator)
{
 std::_Tree<int>::const_iterator* it = (std::_Tree<int>::const_iterator*)iterator;
 if (it->valid != 0) {
  it->_Inc();
  int* h = head;
  if (it->owner == 0 || it->owner != this) _invalid_parameter_noinfo();
  if (it->node == h) {
   it->valid = 0;
  } else {
   if (it->owner == 0) _invalid_parameter_noinfo();
   if (it->node == it->owner->head) _invalid_parameter_noinfo();
   return (char*)it->node + 0xc;
  }
 }
 return unkC;
}
