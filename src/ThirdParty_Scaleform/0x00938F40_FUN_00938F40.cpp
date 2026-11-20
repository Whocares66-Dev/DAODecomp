class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); ~Value() throw() { if (type >= 5) FUN_00983360(); } };
struct Entry { int pad[4]; void FUN_0099E960(); };
struct Object { int pad[2]; void **vtable; };
struct Container { int unk0; Object *p; int unk8; void FUN_00924F90(); };
class GASLocalFrame : public GRefCountBaseImpl { public: Container container; Entry entry; int a[4], b[4]; ~GASLocalFrame() throw(); };
// Destroys the local frame and its contained values.
// FUNCTION: 0x00938F40
GASLocalFrame::~GASLocalFrame() throw() {
 ((Value*)b)->~Value();
 ((Value*)a)->~Value();
 entry.FUN_0099E960();
 Object *q = container.p;
 if (q) ((void (__fastcall *)(Object *, int))q->vtable[1])(q, 0);
 container.FUN_00924F90();
}

