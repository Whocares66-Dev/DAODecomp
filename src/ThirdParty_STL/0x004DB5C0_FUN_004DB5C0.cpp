extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct Iterator { void* owner; void* node; };
struct Result { Iterator iter; bool valid; };
template<class K, class V> class map {
public:
 void* unk0; void* unk4;
 Iterator erase(Iterator);
 Result FUN_004DB5C0(Result* input);
};
// Erases a valid iterator and reports whether the next iterator is at the end.
// FUNCTION: 0x004DB5C0
template<class K, class V> Result map<K,V>::FUN_004DB5C0(Result* input) {
 Result result = { { 0, 0 }, false };
 if (input->valid) {
  input->valid = false;
  result.iter = erase(input->iter);
  void* end = unk4;
  if (!result.iter.owner || result.iter.owner != this) _invalid_parameter_noinfo();
  if (result.iter.node != end) result.valid = true;
 }
 return result;
}
template class map<int,int>;
}

