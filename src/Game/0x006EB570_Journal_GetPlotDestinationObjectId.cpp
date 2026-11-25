#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class Attribute { public: unsigned int Get(); };
}
#include "Stub.h"
class PlotTip { public: int pad0[0x58/4]; SmartData::Attribute attr; };

class Journal { public: int pad0[0x16c/4]; Stub plotDestinations; unsigned int GetPlotDestinationObjectId(unsigned int index); };
// FUNCTION: 0x006EB570
unsigned int Journal::GetPlotDestinationObjectId(unsigned int index) {
 ECBase::ECDynArray<PlotTip*>* list = (ECBase::ECDynArray<PlotTip*>*)plotDestinations.GetAddress_0xC();
 return (*list)[index]->attr.Get();
}
