#include "GASObjectInterface.h"
class GASLoadVarsObject; class Ctx;
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw() {} int pad[3]; };
struct ObjectMembers { bool FUN_009202F0(Ctx*, const char*, void*, void*) throw(); };
template<class T, class U> class GASPrototype : public GRefCountBase<T>, public GASObjectInterface { public: GASPrototype(Ctx*, int, const int&); virtual ~GASPrototype() throw() {} };
extern int DAT_00B525F0[];
void FUN_009BCC40();
struct FunctionValue : GASValue { FunctionValue(void (*)()) throw(); void FUN_00983360() throw(); };
class GASLoadVarsProto : public GASPrototype<GASLoadVarsObject,GASEnvironment> { public: virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); GASLoadVarsProto(Ctx*, int, const int&); void FUN_009AC430(Ctx*, int*, int) throw(); };
// FUNCTION: 0x009BD0D0
GASLoadVarsProto::GASLoadVarsProto(Ctx* ctx, int p2, const int& p3) : GASPrototype<GASLoadVarsObject,GASEnvironment>(ctx,p2,p3) {
 FUN_009AC430(ctx,DAT_00B525F0,p2);
 char flags = 1;
 FunctionValue value(FUN_009BCC40);
 ((ObjectMembers*)(GASObjectInterface*)this)->FUN_009202F0(ctx,"onData",&value,&flags);
 if (value.type >= 5) value.FUN_00983360();
}


