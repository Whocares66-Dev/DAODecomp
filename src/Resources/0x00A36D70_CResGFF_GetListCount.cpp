class CResGFF {
public:
    unsigned int FindFieldIndex(unsigned int*, char*);
    void* GetStructField(unsigned int*, unsigned int);
    void* GetListIndicesPtr(void*, int*);
    unsigned int GetListCount(void* volatile list);
};
__forceinline unsigned int Count(unsigned int* handle, CResGFF* self, void** bytes) {
    if (handle) {
        int* field = (int*)self->GetStructField(handle, self->FindFieldIndex(handle, (char*)handle + 4));
        if (field && *field == 15) {
            unsigned int* p = (unsigned int*)self->GetListIndicesPtr(field, (int*)bytes);
            if (p && (unsigned int)*bytes >= 4) return *p;
        }
    }
    return 0;
}
// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void* volatile list) {
    return Count((unsigned int*)list, this, (void**)&list);
}

