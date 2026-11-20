struct Object;
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
struct Object {
    void FUN_0091B670(Object* item);
    void FUN_0091AE40(Object* item, unsigned value);
};
// Forwards a masked value from the object's text to another helper.
// FUNCTION: 0x0091B670
void Object::FUN_0091B670(Object* item) {
    unsigned* data = *(unsigned**)item;
    unsigned length = data[0] & 0x7fffffff;
    unsigned char* __restrict text = (unsigned char*)data + 0xc;
    unsigned value = FUN_0090F100(text, length, 0x1505);
    FUN_0091AE40(item, value);
}
