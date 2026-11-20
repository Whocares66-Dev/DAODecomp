class GMemory { public: static void __stdcall Free(void*); };
template<class T> class GArrayDataBase { public: T* data; unsigned size; unsigned capacity; void Clear(); };
// Destroys the entries and frees their array and its storage.
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(GArrayDataBase<void*>** array) {
    if (*array) {
        unsigned count = (*array)->size;
        for (unsigned i = 0; i < count; ++i) {
            void* entry = (*array)->data[i];
            if (entry) {
                typedef void (__thiscall *Destroy)(void*, unsigned);
                (*(Destroy**)entry)[0](entry, 1);
            }
        }
        GArrayDataBase<void*>* p = *array;
        unsigned cap = p->capacity; unsigned flags = cap >> 30;
        p->size = 0;
        if (!(flags ? (((unsigned char)(flags >> 1) & 1) && ((cap & 0x3fffffff) > 0) || (flags & 1)) : false)) {
            p->capacity = cap & 0xc0000000;
            if (p->data) GMemory::Free(p->data);
            p->data = 0;
        }
        p = *array;
        if (p) { p->Clear(); GMemory::Free(p); }
        *array = 0;
    }
}
