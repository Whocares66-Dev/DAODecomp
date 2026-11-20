struct GASStringContext;
struct GASObject;
struct RefVTable { void (__fastcall *unused)(void*, int); void (__fastcall *release)(void*, int); };
struct RefObject { int pad[2]; RefVTable* vtable; };
struct MemberVisitor {
    void* vtable;
    GASObject* object;
    GASStringContext* context;
    MemberVisitor(GASStringContext*, GASObject*);
};
struct ObjectInterface {
    virtual void f0();
    virtual void f4();
    virtual int f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28(GASStringContext*, MemberVisitor*, int);
};
struct GASObject {
    int pad[4];
    ObjectInterface iface;
    void vfunction16(GASStringContext*, GASObject*);
};
struct GASMovieClipObject {
    int unk0;
    GASObject* unk4;
    void FUN_0096A1D0(GASStringContext*, GASObject*);
};
// Updates the prototype and visits members when the new object has the required type.
// FUNCTION: 0x0096A1D0
void GASMovieClipObject::FUN_0096A1D0(GASStringContext* context, GASObject* object) {
    ((GASObject*)this)->GASObject::vfunction16(context, object);
    if (object && object->iface.f8() != 11) {
        MemberVisitor visitor(context, (GASObject*)((char*)this - 16));
        unk4->iface.f28(context, &visitor, 5);
        if (visitor.object) ((RefObject*)visitor.object)->vtable->release(visitor.object, 0);
    }
}

