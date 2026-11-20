#include <intrin.h>
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); virtual void vf2(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); };
class GASBitmapData : public GASObject {
public:
    int pad[7]; int unk30;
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


