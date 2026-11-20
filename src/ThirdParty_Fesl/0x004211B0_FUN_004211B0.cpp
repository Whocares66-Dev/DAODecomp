struct Node {
    Node* next;
    Node* child;
    Node* parent;
};

// Detaches a node from its current parent and links it into another position.
// FUNCTION: 0x004211B0
Node* FUN_004211B0(Node* node, Node* other)
{
    Node* child = node->child;
    node->child = child->next;
    if (child->next != 0)
        child->next->parent = node;
    child->parent = node->parent;
    if (node == other) {
        child->next = node;
        node->parent = child;
        return child;
    }
    Node* parent = node->parent;
    if (node == parent->next) {
        parent->next = child;
        child->next = node;
        node->parent = child;
        return other;
    }
    parent->child = child;
    child->next = node;
    node->parent = child;
    return other;
}
