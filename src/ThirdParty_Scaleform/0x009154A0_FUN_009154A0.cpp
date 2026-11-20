struct HashObject { int pad[4]; int value; };
struct HashNode { int next; int key; HashObject* object; };
struct HashTable {
    HashNode* entries;
    int Find(const int* value, int index);
};

// Walks a hash chain and returns the matching entry index.
// FUNCTION: 0x009154A0
int HashTable::Find(const int* value, int index) {
    int result = index;
    HashNode* node = (HashNode*)((char*)entries + 8) + index;
    if (node->next != -2 && node->key == index) {
        while (node->key != index || node->object->value != *value) {
            result = node->next;
            if (result == -1) return -1;
            node = (HashNode*)((char*)entries + 8) + result;
        }
        return result;
    }
    return -1;
}
