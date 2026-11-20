namespace OC3Ent {
namespace Face {
void FxFree(void*, int);
void* __cdecl FxAlloc(unsigned int);
class FxWString { public: FxWString(const char* ansi); };
class FxString {
public:
    void* data;
    int size;
    int unk8;
    FxWString* ToWide(FxWString* out);
};
}
}

// FUNCTION: 0x0084CA90
OC3Ent::Face::FxWString* OC3Ent::Face::FxString::ToWide(OC3Ent::Face::FxWString* out) {
    volatile int tmp = 0;
    if (data == 0) {
        void* p = OC3Ent::Face::FxAlloc(0x10);
        void* old = data;
        data = p;
        int oldSize = size;
        size = 0x10;
        *(volatile int*)&unk8 = 0;
        OC3Ent::Face::FxFree(old, oldSize);
    }
    ((char*)data)[unk8] = 0;
    ((OC3Ent::Face::FxWString*)out)->FxWString::FxWString((const char*)data);
    return out;
}






