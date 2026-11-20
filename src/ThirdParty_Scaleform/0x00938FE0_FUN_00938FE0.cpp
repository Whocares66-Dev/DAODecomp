struct Wrapped { void FUN(int, int, int, int, int); };
namespace GASKeyAsObject { class KeyListener { public: int pad[4]; Wrapped* unk10; void vfunction3(int a, int b, int c, int d); }; }
// FUNCTION: 0x00938FE0
void GASKeyAsObject::KeyListener::vfunction3(int a, int b, int c, int d) { unk10->FUN(a, b, c, d, 0x80); }
