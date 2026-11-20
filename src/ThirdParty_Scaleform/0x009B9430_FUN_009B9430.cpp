extern int DAT_009B92F0;

class GASCFunctionObject { public: virtual ~GASCFunctionObject(); int pad[3]; GASCFunctionObject(int*); };
class GASBooleanCtorFunction : public GASCFunctionObject { public: GASBooleanCtorFunction(int); virtual ~GASBooleanCtorFunction(); static int vftable_at_10; int* unk10; };
// FUNCTION: 0x009B9430
GASBooleanCtorFunction::GASBooleanCtorFunction(int) : GASCFunctionObject(&DAT_009B92F0) { unk10 = &GASBooleanCtorFunction::vftable_at_10; }

