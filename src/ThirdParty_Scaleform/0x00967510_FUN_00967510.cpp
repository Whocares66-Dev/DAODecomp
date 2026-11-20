struct Holder;
void FUN_00966E90(Holder*, const char*, ...);
class MovieImpl;
class MovieImpl {
public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
 virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C();
 virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5C();
 virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6C();
 virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7C();
 virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8C();
 virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9C();
 virtual void fA0(); virtual void fA4(); virtual void fA8(); virtual void fAC();
 virtual void fB0(); virtual void fB4(); virtual void fB8(); virtual void fBC();
 virtual void fC0(); virtual void fC4(); virtual void fC8(); virtual void fCC();
 virtual void fD0(); virtual void fD4(); virtual void fD8(); virtual void fDC();
 virtual void fE0(); virtual void fE4(); virtual void fE8(); virtual void fEC();
 virtual void fF0(); virtual void fF4(); virtual void fF8(); virtual void fFC();
 virtual void f100(); virtual void f104(); virtual void f108(int);
 char pad04[0x94]; struct {
public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual bool f30(const char*, int*, int);
} *lookup;

 bool GotoLabeledFrame(const char* label, int offset);
};
// Resolves a label and advances to the corresponding frame, or logs an error.
// FUNCTION: 0x00967510
bool MovieImpl::GotoLabeledFrame(const char* label, int offset) {
 int frame = -1;
 if (lookup->f30(label, &frame, 0)) {
  f108(frame + offset);
  return true;
 }
 FUN_00966E90((Holder*)((char*)this + 0x10), "Error: MovieImpl::GotoLabeledFrame('%s') unknown label\n", label);
 return false;
}

