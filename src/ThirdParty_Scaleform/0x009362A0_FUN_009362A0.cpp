struct GArrayDataBase {
    unsigned int* data;
    unsigned int size;
    unsigned int capacity;
    void Resize(unsigned int newSize);
    GArrayDataBase* CopyFrom(const GArrayDataBase* other);
};
// FUNCTION: 0x009362A0
GArrayDataBase* GArrayDataBase::CopyFrom(const GArrayDataBase* other) {
    data = 0;
    size = 0;
    capacity = 0;
    Resize(other->size);
    for (unsigned int i = 0; i < size; ++i)
        data[i] = other->data[i];
    return this;
}
