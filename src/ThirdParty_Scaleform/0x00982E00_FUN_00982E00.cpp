class GFxHolder { public: void Forward(); };
class FUN_00982E00_type { public: int pad[6]; GFxHolder* holder; void Forward(); };
// Forwards to GFxHolder::Forward through the pointer at +0x18.
// FUNCTION: 0x00982E00
void FUN_00982E00_type::Forward()
{
    holder->Forward();
}
