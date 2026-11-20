struct Link { Link* next; Link* prev; };
struct Item { int pad[3]; Link* link; };
struct Owner { int pad[11]; Link head; void FUN_00972E00(Item* item); };
// FUNCTION: 0x00972E00
void Owner::FUN_00972E00(Item* item) {
    Link* node = item->link;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    Link* sentinel = &head;
    node->next = sentinel->next;
    node->prev = sentinel;
    sentinel->next->prev = node;
    sentinel->next = node;
}
