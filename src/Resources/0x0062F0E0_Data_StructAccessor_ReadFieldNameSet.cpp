namespace Data {
class StructAccessor;
}

class TlkString {
public:
    static void * __cdecl ReadFromStruct(void *out, void *reader, int offset);
};

namespace Data {
class StructAccessor {
public:
    static void * __cdecl ReadFieldNameSet(void *dst, void *accessor, int offset);
};
}

// FUNCTION: 0x0062F0E0
void * __cdecl Data::StructAccessor::ReadFieldNameSet(void *dst, void *accessor, int offset)
{
    volatile int flag = 0;
    TlkString::ReadFromStruct(dst, accessor, offset);
    return dst;
}
