namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct FxData { int pad[2]; void* data; unsigned count; unsigned unk10; void Clear(); };
// FUNCTION: 0x00A1A8F0
void FxData::Clear() { OC3Ent::Face::FxFree(data, count * 4); data = 0; unk10 = 0; count = 0; }
