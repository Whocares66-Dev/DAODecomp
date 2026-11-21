struct Buffer {
    int values[3];
    int& FUN_008D91A0(int, int);
};
extern Buffer** DAT_00C3EC30;
// Copies edge-associated values between three indexed pairs.
// FUNCTION: 0x008DA780
void FUN_008DA780(Buffer* param_1, Buffer* param_2) {
    
    
    for (int i = 0; i < 3; ++i) {
        int a = param_1->values[(i + 1) % 3];
        int b = param_1->values[(i + 2) % 3];
        DAT_00C3EC30[param_1->FUN_008D91A0(a, b)]->FUN_008D91A0(b, a) = param_2->FUN_008D91A0(b, a);
        DAT_00C3EC30[param_2->FUN_008D91A0(b, a)]->FUN_008D91A0(a, b) = param_1->FUN_008D91A0(a, b);
    }
}


