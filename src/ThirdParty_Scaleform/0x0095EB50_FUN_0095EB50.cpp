class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual void FUN_0095EB50(void* value);
    };
};
// Invokes the second entry in the interface stored at offset 8.
// FUNCTION: 0x0095EB50
void GFxResourceData::DataInterface::FUN_0095EB50(void* value) {
    typedef void (__fastcall *Callback)(void*, int);
    Callback* table = *(Callback**)((char*)value + 8);
    table[1](value, 0);
}
