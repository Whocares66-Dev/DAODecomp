struct Payload982C80 { void Init(int, int); };
struct Unknown982C80 { unsigned char type; char pad[3]; Payload982C80 payload; };
struct FUN_00982C80 {
    // Forwards initialization of the payload at +4.
    void* Run(int* param);
};
// FUNCTION: 0x00982C80
void* FUN_00982C80::Run(int* param) { ((Unknown982C80*)this)->type = 8; ((Unknown982C80*)this)->payload.Init((int)param, 0); return this; }
