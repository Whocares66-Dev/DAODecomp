namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetByteField(void* fieldRef, const unsigned char* value);
};

}

// FUNCTION: 0x0057F700
void Gff4::FlatRef::SetByteField(void* fieldRef, const unsigned char* value) {
    if (fieldRef != 0) {
        unsigned char* p = (unsigned char*)GetFieldPtr(fieldRef);
        *p = *value;
    }
}
