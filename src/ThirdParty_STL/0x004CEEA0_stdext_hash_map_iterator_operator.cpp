void __cdecl _invalid_parameter_noinfo();

struct InsertResult {
    int first;
    int last;
    char flag;
};

class Core {
public:
    int pad0[11];
    void* InsertedValue(void* insertResult);
};

// FUNCTION: 0x004CEEA0
void* Core::InsertedValue(void* insertResult)
{
    InsertResult* r = (InsertResult*)insertResult;
    if (r->flag != 0) {
        if (r->first == 0) {
            _invalid_parameter_noinfo();
        }
        if (r->last == ((int*)r->first)[1]) {
            _invalid_parameter_noinfo();
        }
        return (void*)(r->last + 0x8);
    }
    return (void*)((char*)this + 0x10);
}
