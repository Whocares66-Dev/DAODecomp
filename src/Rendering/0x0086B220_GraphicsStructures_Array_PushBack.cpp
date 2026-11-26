namespace GraphicsStructures {
class Array {
public:
    class Inner {
    public:
        int unk0, unk4, unk8;
        void* operator=(void* src);
    };
    Inner* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int capacity);
    void* PushBack(void* value);
};
}

// FUNCTION: 0x0086B220
void* GraphicsStructures::Array::PushBack(void* value) {
    if (size == capacity) {
        unsigned int cap = capacity;
        double d;
        if (cap != 0) {
            float f = (float)cap;
            d = f * 1.414f;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Inner* p = data + size;
    size = size + 1;
    return p->operator=(value);
}
