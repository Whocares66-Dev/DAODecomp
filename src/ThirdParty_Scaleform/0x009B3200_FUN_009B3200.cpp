class GASObject {
public:
    void FUN_009B2FF0(void* value, int count);
};

class GASNumberObject {
public:
    void vfunction2(int unused);
};

// FUNCTION: 0x009B3200
void GASNumberObject::vfunction2(int unused)
{
    void* value = (char*)this + 0x28;
    ((GASObject*)((char*)this - 0x10))->FUN_009B2FF0(value, 10);
}

