void* operator_new(unsigned int size);

struct Inner {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    Inner() { b = 0; a = 0; c = 0; }
};

class Container12 {
public:
    Container12();
    Inner* data;
};

// FUNCTION: 0x0067A850
Container12::Container12()
{
    data = new Inner();
}
