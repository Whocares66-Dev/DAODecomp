int __cdecl FUN_0090B0D0(char* dst, unsigned int size, const char* format, ...);

struct MatrixLike {
    float values[8];
    void FUN_00979020(char* dst);
};

// Formats the eight stored floats as a four by two matrix.
// FUNCTION: 0x00979020
void MatrixLike::FUN_00979020(char* dst) {
    FUN_0090B0D0(dst, 0x200,
        "    *         +\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n",
        (double)values[0], (double)values[1],
        (double)values[2], (double)values[3],
        (double)values[4], (double)values[5],
        (double)values[6], (double)values[7]);
}
