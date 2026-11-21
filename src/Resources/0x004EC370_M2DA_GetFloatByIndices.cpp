#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Gff4 {

class StructReader { public: TemplateView GetTemplateView(); float ReadFloatById(unsigned int, float*); int pad[4]; };
}
namespace std {
template<class T> class vector {
public:
 unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
 bool empty() const { return _Myfirst == 0 || size() == 0; }
 T& _At(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(_Myfirst + n); }
 T& operator[](unsigned int n) { if (n < size()) return _At(n); return s_default2; }
 T& at(unsigned int index);
 static T s_default2;
 int _Alval; T* _Myfirst; T* _Mylast; T* _Myend;
};
}
class M2DA { public: int pad[8]; std::vector<Gff4::StructReader> unk20; bool GetFloatByIndices(int rowIndex, int columnIndex, float* out); };
// FUNCTION: 0x004EC370
bool M2DA::GetFloatByIndices(int rowIndex, int columnIndex, float* out)
{
 if (!unk20.empty() && rowIndex < (int)unk20.size()) {
  if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
   float def = 0.0f;
   *out = unk20.at(rowIndex).ReadFloatById(columnIndex + 0x2715, &def);
   return true;
  }
 }
 return false;
}
