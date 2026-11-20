namespace GFxResourceData {
class DataInterface {
public:
    void FUN_009CED30(void* key);
};
}
// Invokes the first operation in the interface referenced by the key.
// FUNCTION: 0x009CED30
void GFxResourceData::DataInterface::FUN_009CED30(void* key) {
    typedef void (__thiscall *Operation)(void*);
    Operation* operations = *(Operation**)((char*)key + 8);
    operations[0](key);
}
