void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
 T* first; T* last;
 static T s_default;
 __forceinline int size() const { return first == 0 ? 0 : last-first; }
 __forceinline T& operator[](unsigned int i) {
  if (first && i < (unsigned)size()) {
   if (!(i < (unsigned)size())) _invalid_parameter_noinfo();
   return first[i];
  }
  return s_default;
 }
};
}
class CCArea { public:
 int pad0[0x694/4]; ECBase::ECDynArray<unsigned int> objectIds; int pad1[(0x6B0-0x69C)/4]; int objectCursor;
 int GetNextObjectId(unsigned int* outId);
};
// FUNCTION: 0x0067CC80
int CCArea::GetNextObjectId(unsigned int* outId) {
 ++objectCursor;
 if (objectCursor < objectIds.size()) { *outId = objectIds[objectCursor]; return 1; }
 return 0;
}
