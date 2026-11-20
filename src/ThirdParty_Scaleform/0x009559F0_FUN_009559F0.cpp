struct GArrayDataBase { void* data; unsigned int size; void Resize(unsigned int newSize); };
struct Item { char pad0[0x34]; unsigned int sequence; };
struct ScaleformObject {
    char pad0[0xAA4];
    GArrayDataBase entries;
    unsigned int unkAAC;
    unsigned int counter;
    unsigned int Add(Item* param_1);
};
// FUNCTION: 0x009559F0
unsigned int ScaleformObject::Add(Item* param_1) {
    counter++;
    GArrayDataBase* array = &entries;
    param_1->sequence = counter;
    unsigned int newSize = array->size + 1;
    array->Resize(newSize);
    ((Item**)array->data)[newSize - 1] = param_1;
    return counter;
}
