// Pops two values from a value stack (top at +0, bottom at +4), releasing each.
struct Value {
    unsigned char type;
    char pad[15];
    void Release();
};
struct Stack {
    Value* top;
    Value* bottom;
    void Underflow();
    void Pop2();
};

static __forceinline void PopOne(Stack* s)
{
    if (s->top->type >= 5) s->top->Release();
    s->top--;
}

// FUNCTION: 0x009385D0
void Stack::Pop2()
{
    if (top - 2 < bottom) {
        for (int i = 2; i != 0; i--) {
            PopOne(this);
            if (top < bottom) Underflow();
        }
        return;
    }
    PopOne(this);
    PopOne(this);
}
