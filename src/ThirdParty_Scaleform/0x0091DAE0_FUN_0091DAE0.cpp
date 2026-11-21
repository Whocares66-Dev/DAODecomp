class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw() {} char pad[12]; GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned) throw(); };
class GFxMovieDefBindStates : public GRefCountBaseImpl { public: virtual ~GFxMovieDefBindStates() throw(); void* volatile p0; void* volatile p1; void* volatile p2; void* volatile p3; void* volatile p4; void* volatile p5; void* volatile p6; void* volatile p7; GFxMovieDefBindStates(void*) throw(); };
extern int DAT_00B49208[];
typedef void (__fastcall *ReleaseFn)(void*, int) throw();
typedef void (__thiscall *GetFn)(void*, void**, int*, int) throw();
__forceinline void assign(void*& dst, void* src) { if(dst) (*(ReleaseFn**)((char*)dst+8))[1](dst,0); dst=src; }
// Initializes eight binding state references from the supplied state bag.
// FUNCTION: 0x0091DAE0
GFxMovieDefBindStates::GFxMovieDefBindStates(void* bag) throw() : p0(0),p1(0),p2(0),p3(0),p4(0),p5(0),p6(0),p7(0) {

 SetRefCountMode(1);
 void* states[8];
 GetFn fn = (*(GetFn**)bag)[4];
 states[0]=0; states[1]=0; states[2]=0; states[3]=0; states[4]=0; states[5]=0; states[6]=0; states[7]=0;
 fn(bag,states,DAT_00B49208,8);
 assign((void*&)p0,states[0]); assign((void*&)p1,states[1]); assign((void*&)p2,states[2]); assign((void*&)p3,states[3]);
 assign((void*&)p4,states[4]); assign((void*&)p5,states[5]); assign((void*&)p6,states[6]); assign((void*&)p7,states[7]);
}











