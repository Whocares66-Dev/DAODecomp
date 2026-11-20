class GASObject {
public:
    void vfunction10(void*, int, int);
    void vfunction5(int*, int, void*, void*);
};

class GASLoadVarsObject : public GASObject {
public:
    void vfunction5(int* param1, int param2, unsigned char* param3, int param4);
};

// FUNCTION: 0x009BC210
void GASLoadVarsObject::vfunction5(int* param1, int param2, unsigned char* param3, int param4)
{
    int* savedParam1 = param1;
    vfunction10((char*)param1 + 0x78, param2, 0);
    int local;
    *(unsigned char*)&local = 0;
    GASObject::vfunction5(savedParam1, param2, param3, (void*)&local);
}
