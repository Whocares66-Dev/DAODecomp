extern char* DAT_00BF1628;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3600[];
extern const char DAT_00AE3810[];

struct Object {
    void FUN_0041FE20();
    void FUN_00424690(const char*, char*);
    void FUN_00425F90(Object*, int, unsigned, const char*);
    void FUN_00424580(const char*, int);
    void FUN_00426080(Object*, int, unsigned, int);
};

// FUNCTION: 0x00426080
void Object::FUN_00426080(Object* param_1, int param_2, unsigned param_3, int param_4) {
    char* p = DAT_00BF1628;
    param_1->FUN_0041FE20();
    *(int*)((char*)param_1 + 0x18) = 0x61636869;
    param_1->FUN_00424690(DAT_00AE31D8, p);
    FUN_00425F90(param_1, param_2, param_3, DAT_00AE3810);
    param_1->FUN_00424580(DAT_00AE3600, param_4);
}
