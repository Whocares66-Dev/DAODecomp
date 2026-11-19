namespace Gff4 {

struct FlatRef {
    void* GetDataPtr();
    void* GetFieldPtr(void* field);
};

}

// FUNCTION: 0x00A2AA10
void* Gff4::FlatRef::GetFieldPtr(void* field) {
    int off = *(int*)((char*)field + 8);
    return (char*)GetDataPtr() + off;
}
