struct Value { int pad[14]; unsigned char flag; };
struct Owner { int pad[9]; Value* value; };
// FUNCTION: 0x00917C60
void __fastcall FUN_00917C60(Owner* self) {
    self->value->flag = 1;
}
