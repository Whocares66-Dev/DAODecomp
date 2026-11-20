struct GMatrix2D { float m[6]; void SetIdentity(); };
class FUN_00916630_Stream {
 char pad0[0x15]; unsigned char unk15;
public:
 unsigned FUN_00915F70(int);
 int FUN_00916010();
 int FUN_00916080(int);
 void FUN_009162E0(GMatrix2D*);
};
// Reads a matrix from the stream.
// FUNCTION: 0x009162E0
void FUN_00916630_Stream::FUN_009162E0(GMatrix2D* m) {
 unk15 = 0;
 m->SetIdentity();
 if (FUN_00916010()) {
  int n = FUN_00915F70(5);
  m->m[0] = FUN_00916080(n) * 1.52587890625e-05;
  m->m[4] = FUN_00916080(n) * 1.52587890625e-05;
 }
 if (FUN_00916010()) {
  int n = FUN_00915F70(5);
  m->m[3] = FUN_00916080(n) * 1.52587890625e-05;
  m->m[1] = FUN_00916080(n) * 1.52587890625e-05;
 }
 int n = FUN_00915F70(5);
 if (n > 0) {
  m->m[2] = (float)FUN_00916080(n);
  m->m[5] = (float)FUN_00916080(n);
 }
}
