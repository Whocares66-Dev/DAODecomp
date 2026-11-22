#include <intrin.h>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class GASBitmapData : public GASObject {
public:
    int pad[6]; int unk30;
    GASBitmapData(int) throw(); virtual ~GASBitmapData() throw();
    void FUN_009A4F00(int) throw();
};
// Initializes bitmap data from the supplied value.
// FUNCTION: 0x009A5350
GASBitmapData::GASBitmapData(int value) throw() : GASObject(0) {
    int v = (volatile int&)value;
    _ReadWriteBarrier();
    unk30 = 0;
    FUN_009A4F00(v);
}


