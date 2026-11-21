#include <vector>
namespace EC { namespace Cutscene { namespace Actor {
struct BlendGadRecord {
 int d[4]; float a,b,c,w; int e;
 BlendGadRecord() : a(0),b(0),c(0),w(1) {}
 BlendGadRecord(const BlendGadRecord& o) { for(int i=0;i<9;++i) ((int*)this)[i]=((const int*)&o)[i]; }
 BlendGadRecord& operator=(const BlendGadRecord& o) { for(int i=0;i<9;++i) ((int*)this)[i]=((const int*)&o)[i]; return *this; }
 bool operator==(const BlendGadRecord& o) const { return d[0]==o.d[0]; }
 bool operator<(const BlendGadRecord& o) const { return d[0]<o.d[0]; }
}; } } }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: void Clear(bool release);
};
}
// FUNCTION: 0x007D79C0
void ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear(bool release) {
 if(release) { clear(); std::vector<EC::Cutscene::Actor::BlendGadRecord>().swap(*this); }
 else if(!empty()) resize(0, EC::Cutscene::Actor::BlendGadRecord());
}

