extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class Attribute { public: unsigned int Get(); };
}
class Stub { public: void* GetAddress_0xC(); };
class PlotTip { public: int pad0[0x58/4]; SmartData::Attribute attr; };
namespace ECBase {
template<class T> class ECDynArray { public:
 int unk0; T* begin; T* end; static T s_default;
 unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end-begin); }
 T& vec_at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 T& operator[](unsigned int i) { if (i < size()) return vec_at(i); return s_default; }
}; }
class Journal { public: int pad0[0x16c/4]; Stub plotDestinations; unsigned int GetPlotDestinationObjectId(unsigned int index); };
// FUNCTION: 0x006EB570
unsigned int Journal::GetPlotDestinationObjectId(unsigned int index) {
 ECBase::ECDynArray<PlotTip*>* list = (ECBase::ECDynArray<PlotTip*>*)plotDestinations.GetAddress_0xC();
 return (*list)[index]->attr.Get();
}
