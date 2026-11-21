#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {  }
namespace ECBase { template<class T> class ECDynArray { public:
 virtual void* At(unsigned int index);
 T* first; T* last; static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
}; }
// FUNCTION: 0x00544C60
void* ECBase::ECDynArray<GraphicsStructures::ExportValue>::At(unsigned int index) {
 if (index < size()) return &(*this)[index];
 return &s_default;
}
