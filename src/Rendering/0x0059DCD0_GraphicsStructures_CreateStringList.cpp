namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};
class FlatRef {
public:
    void SetStringElement(unsigned int index, void* text);
};
}

class Sub40 {
public:
    void FUN_00827140(void* out, void* pair);
};

class GraphicsStructures {
public:
    int CreateStringList(unsigned int count, void* strings);
};

struct FlatPair {
    void* a;
    void* b;
};

// FUNCTION: 0x0059DCD0
int GraphicsStructures::CreateStringList(unsigned int count, void* strings)
{
    unsigned int index = 0;
    if (count == 0)
        return -1;
    int result = (int)((Gff4::File*)this)->AppendData(4, 4, 0, true, count);
    int local_c[3];
    FlatPair p;
    p.a = (void*)result;
    p.b = (void*)0x8000000e;
    ((Sub40*)((char*)this + 0x40))->FUN_00827140(local_c, &p);
    if (strings != 0) {
        p.a = this;
        p.b = (void*)result;
        for (index = 0; index < count; ++index) {
            unsigned int* puVar2 = (unsigned int*)((char*)strings + 4 + index * 0x1c);
            void* text;
            if (puVar2[5] >= 8)
                text = *(void**)puVar2;
            else
                text = puVar2;
            ((Gff4::FlatRef*)&p)->SetStringElement(index, text);
        }
    }
    return result;
}
