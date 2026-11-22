#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class GASBooleanObject : public GASObject {
public:
    char pad0[0x18];
    unsigned char value;
    GASBooleanObject(int arg) throw();
    void FUN_009B93E0(int arg);
};
// FUNCTION: 0x009B9450
GASBooleanObject::GASBooleanObject(int arg) throw() : GASObject(0) {
    value = 0;
    FUN_009B93E0(arg);
}

