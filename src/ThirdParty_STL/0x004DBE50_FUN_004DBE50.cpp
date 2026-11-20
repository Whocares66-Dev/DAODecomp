namespace std {
template<class T> struct vector {
    int storage[4];
    void* operator=(vector* other);
};
}
namespace Gff4 {
struct Template {
    int a, b, c, d;
    std::vector<Template> items;
};
}
// FUNCTION: 0x004DBE50
void FUN_004DBE50(Gff4::Template* first, Gff4::Template* end, Gff4::Template* source)
{
    if (first != end) {
        do {
            first->a = source->a;
            first->b = source->b;
            first->c = source->c;
            first->d = source->d;
            first->items = &source->items;
            ++first;
        } while (first != end);
    }
}
