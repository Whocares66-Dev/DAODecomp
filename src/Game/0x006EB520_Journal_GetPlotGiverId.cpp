#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class Attribute { public: unsigned int Get(); };
}
#include "Stub.h"
class PlotTip { public: int pad0[0x4/4]; SmartData::Attribute attr; };

class Journal { public: int pad0[0x150/4]; Stub plotDestinations; unsigned int GetPlotGiverId(unsigned int index); };
// FUNCTION: 0x006EB520
unsigned int Journal::GetPlotGiverId(unsigned int index) {
 ECBase::ECDynArray<PlotTip*>* list = (ECBase::ECDynArray<PlotTip*>*)plotDestinations.GetAddress_0xC();
 return (*list)[index]->attr.Get();
}
