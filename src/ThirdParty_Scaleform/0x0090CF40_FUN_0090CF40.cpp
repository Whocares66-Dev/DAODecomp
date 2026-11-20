namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GSysFile { char pad[20];
public:
    static __forceinline void* operator new(unsigned int size) throw() {
        void* p = GMemory::Alloc(size);
        if (p) { *(int*)((char*)p+4)=0x56471e89; *(unsigned*)((char*)p+8)=0x9fe1234a; }
        return p;
    }
    GSysFile(const char* path, int mode, int flags) throw();
};
class GFxFileOpener { public: virtual void vf0(); virtual void vf1(); virtual GSysFile* vfunction2(const char* path); };
// Opens a system file with fixed mode and flags.
// FUNCTION: 0x0090CF40
GSysFile* GFxFileOpener::vfunction2(const char* path) { return new GSysFile(path, 0x21, 0x1b6); }


