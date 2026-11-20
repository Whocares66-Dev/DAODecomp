struct GMatrix2D { void Format(char*); };
void FUN_00910540(void* a, void* b);
struct Wrapper { void Run(void* param); };
// FUNCTION: 0x009167F0
void Wrapper::Run(void* param) {
    char buffer[512];
    ((GMatrix2D*)param)->Format(buffer);
    FUN_00910540(this, buffer);
}
