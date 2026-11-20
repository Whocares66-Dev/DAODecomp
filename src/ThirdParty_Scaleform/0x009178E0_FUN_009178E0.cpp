class GRefCountBaseImpl {
public:
 GRefCountBaseImpl();
 bool SetRefCountMode(unsigned int);
 virtual ~GRefCountBaseImpl() throw() {}
 int unk4, unk8, unkC;
};
struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };
struct RefObject { int unk0, unk4; RefOps* ops; };
struct KeyString { int* p; KeyString() throw(); void FUN_0090F6E0(char*); };
class GFxMovieDataDefFileKeyData : public GRefCountBaseImpl {
public:
 KeyString key;
 RefObject* unk14;
 int unk18, unk1C;
 RefObject* unk20;
 RefObject* unk24;
 virtual ~GFxMovieDataDefFileKeyData() throw();
 GFxMovieDataDefFileKeyData(char*, int, int, RefObject*, RefObject*, RefObject*) throw();
};
// Initializes a movie data file key and retains its referenced objects.
// FUNCTION: 0x009178E0
GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(char* s, int a, int b, RefObject* p, RefObject* q, RefObject* r) throw() {
 *(RefObject* volatile*)&unk14 = 0; *(RefObject* volatile*)&unk20 = 0; *(RefObject* volatile*)&unk24 = 0;
 SetRefCountMode(1);
 key.FUN_0090F6E0(s);
 unk18 = a; unk1C = b;
 if (p) p->ops->add(p);
 if (unk14) unk14->ops->release(unk14, 0);
 unk14 = p;
 if (q) q->ops->add(q);
 if (unk20) unk20->ops->release(unk20, 0);
 unk20 = q;
 if (r) r->ops->add(r);
 if (unk24) unk24->ops->release(unk24, 0);
 unk24 = r;
}






