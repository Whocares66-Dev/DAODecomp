namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
struct Node { unsigned char* data; int unk4; unsigned char first, count; short unkA; Node* next; };
struct Pool { unsigned size; unsigned char count; char pad[3]; Node* head; };
extern unsigned char DAT_00C3FC54;
extern void (__cdecl *DAT_00C3FC60)(void*, unsigned);
extern Pool DAT_00C3FC68[];
// FUNCTION: 0x00A085C0
void __cdecl OC3Ent::Face::FxFree(void* p, unsigned size) {
 if (p) {
  if (DAT_00C3FC54) {
   unsigned i;
   i=0; do { if (DAT_00C3FC68[i].size >= size) goto found; ++i; } while (i<16); goto fallback; found:
   {
    Pool* pool = &DAT_00C3FC68[i];
    unsigned unit = pool->size;
    unsigned span = pool->count * unit;
    Node* node = pool->head;
    while (node) {
     if ((unsigned char*)p >= node->data && (unsigned char*)p < node->data + span) goto foundnode;
     node = node->next;
    }
    node = 0;
    foundnode:
    *(unsigned char*)p = node->first;
    unsigned index = ((unsigned char*)p - node->data) / unit;
    ++node->count;
    node->first = index;
    return;
   }
  }
  fallback: DAT_00C3FC60(p,size);
 }
}



