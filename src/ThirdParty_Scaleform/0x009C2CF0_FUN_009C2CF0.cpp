#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class GASDate : public GASObject { public: GASDate(int); void FUN_009C2C90(int); };
// FUNCTION: 0x009C2CF0
GASDate::GASDate(int arg) throw() : GASObject(0)
{
    FUN_009C2C90(arg);
}

