class FaceFXTriple {
public:
 int a,b,c;
 FaceFXTriple(void*);
 ~FaceFXTriple();
 FaceFXTriple& operator=(void*);
};
__forceinline void swapword(int& x, int& y) { int t=x; x=y; y=t; }
// Swaps three words with a temporary built from the argument.
// FUNCTION: 0x00A14F20
FaceFXTriple& FaceFXTriple::operator=(void* src) {
 FaceFXTriple tmp(src);
 swapword(a,tmp.a); swapword(b,tmp.b); swapword(c,tmp.c);
 return *this;
}
