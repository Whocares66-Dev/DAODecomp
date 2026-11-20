struct Inner930 { int pad[0x290 / 4]; int unk290; };
struct Scaleform930 {
 int pad[0x78 / 4]; Inner930* volatile unk78;
 void FUN_0093ACF0(int, int, int, int);
 void FUN_0093BD20(int a, int b, int c);
};
// Forwards three arguments and the nested value to the helper.
// FUNCTION: 0x0093BD20
void Scaleform930::FUN_0093BD20(int a, int b, int c) {
 int last = c;
 int value = unk78->unk290;
 FUN_0093ACF0(value, a, b, last);
}
