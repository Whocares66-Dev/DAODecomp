struct FaceNode { int unk0; FaceNode* prev; FaceNode* next; };
struct FaceList { FaceNode* head; int count; void Remove(FaceNode* node); };
namespace OC3Ent { namespace Face { void FxFree(void* p, int size); }}
// Unlinks a node from a circular list and frees its 12-byte allocation.
// FUNCTION: 0x00A0A8A0
void FaceList::Remove(FaceNode* node) {
    if (node != head) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        OC3Ent::Face::FxFree(node, 0xc);
        --count;
    }
}
