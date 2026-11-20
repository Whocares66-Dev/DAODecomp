extern char DAT_00AE5504[];
namespace Physics { struct MemoryReadStream { int unk0; void vfunction8(const char*); }; }
struct FixedPool {
 int mpHead; Physics::MemoryReadStream stream; char* mpBufferBegin; char* mpBufferEnd; int nodeSize;
 void FUN_00421070(char*, int, int, int, int);
};
struct Params { FixedPool pool; };
struct Obj {
 char pad0[0x2c]; char buffer[0x4b0];
 Obj(Params*);
 Obj* FUN_00439420();
};
// Initializes the object using a fixed pool backed by its internal buffer.
// FUNCTION: 0x00439420
Obj* Obj::FUN_00439420() {
 char* base = buffer;
 Params p;
 p.pool.mpHead = 0;
 p.pool.stream.vfunction8(DAT_00AE5504);
 p.pool.FUN_00421070(base, 0x4b0, 0x18, 4, 0);
 p.pool.mpBufferBegin = base;
 p.pool.mpBufferEnd = base + 0x4b0;
 p.pool.nodeSize = 0x18;
 this->Obj::Obj(&p);
 return this;
}


