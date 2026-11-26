struct __declspec(align(16)) TreeInstance {
    int pad[20];
    TreeInstance();
    ~TreeInstance();
};

class TreeInstanceArray {
public:
    TreeInstance* data;
    int count;
    TreeInstanceArray(unsigned int n);
    void Clear();
};

// FUNCTION: 0x00A287A0
TreeInstanceArray::TreeInstanceArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0) {
        data = new TreeInstance[n];
    }
}
