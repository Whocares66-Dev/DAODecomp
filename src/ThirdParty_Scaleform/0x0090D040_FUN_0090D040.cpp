class GImageInfo {
public:
    int pad0[6];
    int* data;
    int unk1C;
    int value;
    int vfunction3();
};
// FUNCTION: 0x0090D040
int GImageInfo::vfunction3() {
    if (value != 0)
        return value;
    GImageInfo* data = (GImageInfo*)this->data;
    if (data != 0)
        return *(int*)((char*)data + 0x18);
    return 0;
}
