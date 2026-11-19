namespace Gff4 {
class BlockRef {
public:
    void GetReferenceField(void* out, int fieldId);
    void SetReferenceNull();
    void GetStructListField(void* out, unsigned int id);
    void ResizeList(int count);
};
}

class CurrentActionQueue {
public:
    static void WriteBlank(void* structRef);
};

// FUNCTION: 0x00743D80
void CurrentActionQueue::WriteBlank(void* structRef)
{
    int local_18[3];
    int local_c[3];
    Gff4::BlockRef* ref = (Gff4::BlockRef*)structRef;
    ref->GetReferenceField(local_c, 0x4150);
    ((Gff4::BlockRef*)local_c)->SetReferenceNull();
    ref->GetStructListField(local_18, 0x415a);
    if (local_18[0] != 0) {
        ((Gff4::BlockRef*)local_18)->ResizeList(0);
    }
}
