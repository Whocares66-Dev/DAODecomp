namespace Stub {
void NoOp(void *);
}
void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count,
                            void(__thiscall *dtor)(void *));

namespace GraphicsStructures {
class Array {
public:
  ~Array();

private:
  int unk0, unk4, unk8;
};
} // namespace GraphicsStructures

// FUNCTION: 0x00583310
GraphicsStructures::Array::~Array() {
  if (unk0 != 0) {
    char *hdr = (char *)unk0 - 0x10;
    __ehvec_dtor((void *)unk0, 0x60, *(int *)hdr,
                 (void(__thiscall *)(void *))Stub::NoOp);
    ::operator delete(hdr);
  }
}
