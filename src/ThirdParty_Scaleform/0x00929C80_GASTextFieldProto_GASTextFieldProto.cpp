#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"
class GASStringContext;
class GASFunctionRef;
struct Pair;
extern Pair DAT_00C18170[];
extern Pair DAT_00B49470[];
struct Unnamed0091FE90 { int data[21]; };
Unnamed0091FE90* FUN_00998F20(Unnamed0091FE90*);
struct Ctx;
struct Obj { bool FUN_009202F0(GASStringContext*, const char*, GASValue*, unsigned char*); };
bool FUN_009A4170(GASStringContext*, Obj*);
void __fastcall FUN_009AC430(char*, void*, GASStringContext*, const Pair*, int);
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); int unk18[6]; };
class GASTextFieldObject : public GASObject { public: int unk30[3]; };
template<class T, class U> class GASPrototype : public T { public: int unk3c[7]; GASPrototype(GASStringContext*, GASObject*, GASFunctionRef*) throw(); };
class GASTextFieldProto : public GASPrototype<GASTextFieldObject,GASEnvironment> {
public:
 GASTextFieldProto(GASStringContext*, GASObject*, GASFunctionRef*) throw();
 void FUN_00924DD0(const Unnamed0091FE90&);
};
// FUNCTION: 0x00929C80
GASTextFieldProto::GASTextFieldProto(GASStringContext* context, GASObject* object, GASFunctionRef* function) throw() : GASPrototype<GASTextFieldObject,GASEnvironment>(context, object, function) {
 Obj* receiver = (Obj*)(GASObjectInterface*)this;
 FUN_009A4170(context, receiver);
 ((void (__thiscall *)(GASTextFieldProto*, GASStringContext*, const Pair*, int))FUN_009AC430)(this, context, DAT_00C18170, (int)object);
 GASValue value;
 unsigned char& flags = *(unsigned char*)&function;
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "scroll", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "hscroll", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "maxscroll", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "maxhscroll", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "background", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "backgroundColor", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "border", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "borderColor", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "bottomScroll", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 flags = 2; value.type = 10; receiver->FUN_009202F0(context, "mouseWheelEnabled", &value, &flags); if (value.type >= 5) value.FUN_00983360();
 ((void (__thiscall *)(GASTextFieldProto*, GASStringContext*, const Pair*, int))FUN_009AC430)(this, context, DAT_00B49470, 0);
 Unnamed0091FE90 data;
 FUN_00924DD0(*FUN_00998F20(&data));
}


