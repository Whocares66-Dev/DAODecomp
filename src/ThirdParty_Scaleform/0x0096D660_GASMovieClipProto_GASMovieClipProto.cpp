class GASEnvironment;
class GASObjectInterface { public: virtual void vf2(); };
class GASMovieClipObject : public GASObjectInterface { public: void vfunction13(int*, void*, void*, void*) throw(); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T, class E> class GASPrototype : public GRefCountBaseImpl, public T { public: GASPrototype(int*, int, int); virtual ~GASPrototype() throw(); };
class GASMovieClipProto : public GASPrototype<GASMovieClipObject,GASEnvironment> { public: GASMovieClipProto(int*, int, int); void FUN_0096A330(int*, void*, int) throw(); virtual void vf2(); };
extern int DAT_00B4D310;
class GASValue { public: unsigned char type; unsigned char pad1; unsigned short pad2; int data, other, extra; void FUN_00983360() throw(); };
// FUNCTION: 0x0096D660
GASMovieClipProto::GASMovieClipProto(int* env, int a, int b) : GASPrototype<GASMovieClipObject,GASEnvironment>(env,a,b) {
 FUN_0096A330(env,&DAT_00B4D310,a);
 GASValue value;
 *(char*)&b=3; value.type=2; *(char*)&value.data=1;
 GASMovieClipObject::vfunction13(env,(char*)*env+0x1d4,&value,&b);
 if (value.type>=5) value.FUN_00983360();
}



