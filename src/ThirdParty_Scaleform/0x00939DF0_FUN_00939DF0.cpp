class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int pad[7]; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); };
class GASStringContext;
struct RefVTable { void (__fastcall *unused)(void*, int); void (__fastcall *release)(void*, int); };
struct RefObject { int pad[2]; RefVTable* vtable; };
struct ClipState { int unk30, unk34; __forceinline ClipState() : unk30(0), unk34(0) {} };
class GASMovieClipObject : public GASObject {
public:
    virtual ~GASMovieClipObject() throw();
    ClipState state;
    GASMovieClipObject(GASStringContext*) throw();
    void vfunction16(GASStringContext*, GASObject*);
};
struct GASStringContext { int pad[30]; void* unk78; };
void __fastcall FUN_00965B00(void*);
void __fastcall FUN_00939640(void*, void*, GASObject**, int);
// Constructs an object and initializes its prototype from the string context.
// FUNCTION: 0x00939DF0
GASMovieClipObject::GASMovieClipObject(GASStringContext* context) throw() : GASObject(0) {

    FUN_00965B00(this);
    GASStringContext* p = (GASStringContext*)&context->unk78;
    ((void (__thiscall *)(void*, GASObject**, int))FUN_00939640)(context->unk78, (GASObject**)&context, 6);
    GASObject* object = (GASObject*)context;
    ((GASMovieClipObject*)((char*)this + 0x10))->GASMovieClipObject::vfunction16(p, object);
    if (object) ((RefObject*)object)->vtable->release(object, 0);
}



