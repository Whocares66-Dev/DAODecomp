class GASObject {
public:
    virtual bool vfunction4(const void*);
};

// FUNCTION: 0x00A0DC30
bool GASObject::vfunction4(const void* p2)
{
    return this == p2;
}
