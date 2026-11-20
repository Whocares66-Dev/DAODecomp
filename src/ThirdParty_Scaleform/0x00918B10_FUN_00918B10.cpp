struct ScaleformObject {
    int pad[0x2c];
    int* head;
    int lookup(int key);
};
// Forwards a key lookup through a linked list and returns the associated value.
// FUNCTION: 0x00918B10
int ScaleformObject::lookup(int key) {
    int* node = head;
    while (node) {
        if (node[0] == key) return node[1];
        node = (int*)node[3];
    }
    return 0;
}
