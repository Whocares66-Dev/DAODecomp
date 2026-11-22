#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject(); };
class GASFunctionCtorFunction : public GASCFunctionObject {
public:
    GASFunctionCtorFunction(int*);
    virtual ~GASFunctionCtorFunction();
};
extern int FUN_00982560;
// FUNCTION: 0x009825B0
GASFunctionCtorFunction::GASFunctionCtorFunction(int*) : GASCFunctionObject(&FUN_00982560) {}
