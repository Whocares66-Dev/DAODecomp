namespace DirtySDK {
int TelemApiStatus(int id, unsigned tag, int a, int b);
void TelemApiEvent(int id, int a, int b, int c);
}

struct FUN_0041E560 {
    int pad0[3];
    int id;
    int Invoke(int a, int b, int c);
};

// FUNCTION: 0x0041E560
int FUN_0041E560::Invoke(int a, int b, int c)
{
    if (DirtySDK::TelemApiStatus(id, 0x68616c74, 0, 0) == 0) {
        DirtySDK::TelemApiEvent(id, a, b, c);
        return 0;
    }
    return -0x44d;
}
