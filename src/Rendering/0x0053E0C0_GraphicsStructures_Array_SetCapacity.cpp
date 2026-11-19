void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace GraphicsStructures {
struct Elem3 {
    float a, b, c;
};

class Array {
public:
    void SetCapacity(unsigned int n);
private:
    Elem3* data;
    unsigned int count;
    unsigned int capacity;
};
}

// FUNCTION: 0x0053E0C0
void GraphicsStructures::Array::SetCapacity(unsigned int n)
{
    Elem3* old = data;
    capacity = n;
    data = new Elem3[n];
    for (unsigned int i = 0; i < count; ++i) {
        Elem3* d = &data[i];
        Elem3* s = &old[i];
        d->a = s->a;
        d->b = s->b;
        d->c = s->c;
    }
    if (old != 0) {
        operator_delete(old);
    }
}
