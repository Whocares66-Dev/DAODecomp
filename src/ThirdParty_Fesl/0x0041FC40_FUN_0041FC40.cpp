namespace DirtySDK { int TagFieldFind(int*, const char*); }
struct TagFieldOwner { int* a; int pad[2]; int* fields; int pad2[8]; int* node;
int FUN_0041FC40(const char*); };
// Walks linked tag fields and returns the first matching field.
// FUNCTION: 0x0041FC40
int TagFieldOwner::FUN_0041FC40(const char* key)
{
    int result = 0;
    int* node = this->node;
    if (node == 0) {
        result = DirtySDK::TagFieldFind(this->fields, key);
        if (result != 0) return result;
    } else {
        do {
            int* next = (int*)node[2];
            result = DirtySDK::TagFieldFind(node + 3, key);
            if (result != 0) return result;
            node = next;
        } while (node != 0);
    }
    return 0;
}
