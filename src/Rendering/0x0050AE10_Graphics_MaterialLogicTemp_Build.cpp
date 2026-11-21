#include "Graphics/MaterialTechnique.h"
namespace Graphics {
class MaterialLogicBlock {
public:
 int pad0[8];
 MaterialLogicBlock();
 void SetName(const std::wstring&);
 void SetTestFlags(unsigned int);
 void SetTechnique(void*);
 void AddChild(unsigned int);
};
// Only the virtual layout and fields needed by Build are represented here.
class MaterialLogicTemp {
public:
 virtual ~MaterialLogicTemp();
 virtual void Build();
 virtual void ReadAttributes();
 virtual void vf0C();
 virtual void vf10();
 virtual void* vf14();
 int pad4[9];
 ECBase::ECDynArray<MaterialLogicTemp*> data;
 MaterialLogicTemp** vcap;
 unsigned int unk34;
 MaterialLogicBlock* unk38;
 MaterialLogicTemp* technique;
 __forceinline unsigned size() const { return data.size(); }
};
}
// FUNCTION: 0x0050AE10
void Graphics::MaterialLogicTemp::Build() {
 unk38 = new MaterialLogicBlock();
 unk38->SetName(*(const std::wstring*)((char*)this+8));
 unk38->SetTestFlags(unk34);
 unsigned n = size();
 for (unsigned i=0; i<n; ++i) {
  void* child = (*data.At(i))->vf14();
  unk38->AddChild((unsigned)child);
 }
 if (technique) {
  MaterialTechnique* t = (MaterialTechnique*)technique->vf14();
  unk38->SetTechnique(t);
  t->Validate();
 }
}
