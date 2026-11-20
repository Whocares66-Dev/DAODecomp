struct SharedData {
    int unk0, unk4, unk8, refs;
    void FUN_009802B0();
};
struct Buffer {
    unsigned char unk0, unk1;
    void FUN_00983480(const Buffer* data);
    __forceinline Buffer& operator=(const Buffer& other) {
        FUN_00983480(&other);
        unk1 = other.unk1;
        return *this;
    }
};
struct Value {
    SharedData* data;
    Buffer buffer;
    Value& operator=(const Value& other);
};
// Copies a reference-counted value and its embedded buffer.
// FUNCTION: 0x0099B750
Value& Value::operator=(const Value& other) {
    SharedData* data = other.data;
    ++data->refs;
    SharedData* old = this->data;
    if (--old->refs == 0)
        old->FUN_009802B0();
    this->data = data;
    buffer = other.buffer;
    return *this;
}
