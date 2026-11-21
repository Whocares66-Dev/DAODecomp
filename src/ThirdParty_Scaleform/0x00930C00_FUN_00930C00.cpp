// Saves the previous field value and replaces it.
struct Target { int pad[0x29]; int field; };
class Holder {
public:
    Target* target;
    int saved;
    Holder(Target* p, int v);
};
// FUNCTION: 0x00930C00
Holder::Holder(Target* p, int v) : target(p), saved(p->field)
{
    p->field = v;
}
