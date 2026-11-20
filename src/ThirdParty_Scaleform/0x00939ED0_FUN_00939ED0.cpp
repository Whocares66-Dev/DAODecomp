void* __stdcall GMemory_Alloc(unsigned int size);

class GASMovieClipObject {
public:
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    GASMovieClipObject(int arg);
};

inline void* operator new(unsigned int, void* p) throw() { return p; }

class GASMovieClipCtorFunction {
public:
    GASMovieClipObject* vfunction13(int arg);
};

// FUNCTION: 0x00939ED0
GASMovieClipObject* GASMovieClipCtorFunction::vfunction13(int arg) {
    GASMovieClipObject* p = (GASMovieClipObject*)GMemory_Alloc(0x3c);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASMovieClipObject(arg);
    }
    return 0;
}
