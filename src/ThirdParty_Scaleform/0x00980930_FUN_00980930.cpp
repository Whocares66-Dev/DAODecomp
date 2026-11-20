struct Node { int value; };
struct Object { int unk00, unk04, unk08, unk0C, unk10; Node node; Object* unk18; Node* unk1C; int unk20; unsigned unk24; int unk28; volatile int unk2C; int unk30; void FUN_00980080(Node**, unsigned); Object(); };
int** __fastcall FUN_0090F280(int** p);
unsigned FUN_0097FCD0(int a, int b);
Object::Object() {
    unk00 = 0; unk2C = 0; FUN_0090F280((int**)&unk30);
    unk08 = 0; unk04 = 0; unk0C = 0; unk10 = 0; unk20 = 1; unk28 = 0;
    unk24 = FUN_0097FCD0(0x00ADFF52, 0) | 0xc0000000;
    Node* local; node.value = 0x00ADFF52; unk18 = this; unk1C = &node; local = &node;
    FUN_00980080(&local, *(unsigned*)((char*)local + 0x10));
}
// FUNCTION: 0x00980930 Object::Object



