struct ListenerData
{
    int pad0[18];
    int value48;
    unsigned char value4C;
    int value50;
};

struct GASKeyAsObject
{
    class KeyListener
    {
        int pad0[4];
        ListenerData* data;
    public:
        void vfunction4(int a, bool b, int c);
    };
};

// FUNCTION: 0x009341E0
void GASKeyAsObject::KeyListener::vfunction4(int a, bool b, int c)
{
    ListenerData* target = data;
    target->value48 = a;
    target->value4C = b;
    target->value50 = c;
}
