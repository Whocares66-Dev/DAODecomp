class FUN_00916630_Stream {
public:
 char pad0[0x15];
 unsigned char unk15;
 int FUN_00916010();
 unsigned FUN_00915F70(int count);
 int FUN_00916080(unsigned count);
 void FUN_009163C0(float* out);
};
// Reads multiplier and additive color transform components from the stream.
// FUNCTION: 0x009163C0
void FUN_00916630_Stream::FUN_009163C0(float* out) {
 unk15 = 0;
 int add = FUN_00916010();
 int mul = FUN_00916010();
 unsigned bits = FUN_00915F70(4);
 if (mul) {
  out[0] = (float)(FUN_00916080(bits) * 0.00390625);
  out[2] = (float)(FUN_00916080(bits) * 0.00390625);
  out[4] = (float)(FUN_00916080(bits) * 0.00390625);
  out[6] = 1.0;
 } else {
  out[0] = 1.0; out[2] = 1.0; out[4] = 1.0; out[6] = 1.0;
 }
 if (add) {
  out[1] = (float)FUN_00916080(bits);
  out[3] = (float)FUN_00916080(bits);
  out[5] = (float)FUN_00916080(bits);
  out[7] = 1.0;
 } else {
  out[1] = 0.0; out[3] = 0.0; out[5] = 0.0; out[7] = 0.0;
 }
}




