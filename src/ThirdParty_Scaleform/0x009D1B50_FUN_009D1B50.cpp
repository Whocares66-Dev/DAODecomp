template<class T> struct GArrayDataBase { T* data; unsigned size; void Resize(unsigned); };
struct GFxVertex { float x, y; };
struct GFxSource { char pad0[0x14]; GFxVertex** blocks; };
struct GFxEntry { GFxSource* source; unsigned count; unsigned start; char padC[8]; int unk14; };
struct GFxMesh { char pad0[0x28]; GFxEntry** blocks; };
struct GFxOutput {
 int unk0; struct Buffer { short* data; unsigned size; void FUN_009D1820(unsigned); } buffer;
 char padC[0xc]; GArrayDataBase<unsigned> indices;
 void FUN_009D1B50(GFxMesh*, unsigned, float);
};
// Appends scaled coordinate pairs and records their count.
// FUNCTION: 0x009D1B50
void GFxOutput::FUN_009D1B50(GFxMesh* mesh, unsigned index, float scale) {
 GFxEntry* entry = &mesh->blocks[index >> 6][index & 63];
 unsigned old = buffer.size;
 if (!old) unk0 = entry->unk14;
 unsigned count = entry->count;
 unsigned n = count * 2;
 buffer.FUN_009D1820(n + old);
 for (unsigned i = 0; i < count; ++i) {
  buffer.data[old + i * 2] = (short)(entry->source->blocks[(entry->start+i)>>8][(entry->start+i)&255].x * scale);
  buffer.data[old + i * 2 + 1] = (short)(entry->source->blocks[(entry->start+i)>>8][(entry->start+i)&255].y * scale);
 }
 GArrayDataBase<unsigned>* arr = &indices;
 unsigned size = arr->size + 1;
 arr->Resize(size);
 arr->data[size-1] = n;
}

