struct FUN_009F2750_Data
{
    int count;
    int unk4;
    int unk8;
    int** pages;
};

// Reverses the entries in the paged array.
// FUNCTION: 0x009F2750
void FUN_009F2750(FUN_009F2750_Data* data)
{
    unsigned right = data->count - 1;
    unsigned left = 0;
    if ((int)right > 0) {
        do {
            int* pRight = (int*)((char*)data->pages[right >> 6] + (right & 0x3f) * 4);
            int* pLeft = (int*)((char*)data->pages[left >> 6] + (left & 0x3f) * 4);
            int value = *pLeft;
            *pLeft = *pRight;
            *pRight = value;
            left++;
            right--;
        } while ((int)left < (int)right);
    }
}
