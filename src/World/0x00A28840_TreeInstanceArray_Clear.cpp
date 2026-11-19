struct __declspec(align(16)) TreeInstance {
    int pad[20];
    ~TreeInstance();
};

class TreeInstanceArray {
public:
    TreeInstance* data;
    int count;
    void Clear();
};

// FUNCTION: 0x00A28840
void TreeInstanceArray::Clear()
{
    if (data) {
        delete[] data;
    }
    data = 0;
    count = 0;
}
