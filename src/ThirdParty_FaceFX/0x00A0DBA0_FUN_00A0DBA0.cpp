struct FaceFXNode {
    int pad0[2];
    FaceFXNode* next;
    bool contains(FaceFXNode* target);
};

// FUNCTION: 0x00A0DBA0
bool FaceFXNode::contains(FaceFXNode* target) {
    FaceFXNode* node = this;
    while (node != 0) {
        if (node == target)
            return true;
        node = node->next;
    }
    return false;
}