namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Field {
public:
    void StoreFloat(int offset, float* value);
};
class File {
public:
    void* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
    void* NewFloatValue(const float* value);
};
}

// FUNCTION: 0x007025E0
void* Gff4::File::NewFloatValue(const float* value) {
    Gff4::Field* f = (Gff4::Field*)NewBlockFwd(Gff4::TypeWord(8), 0, 0);
    f->StoreFloat(0, (float*)value);
    return f;
}
