struct StateBlock
{
    volatile unsigned v[26];
    StateBlock();
};

// Clears the 26-word state block and initializes three flags.
// FUNCTION: 0x0094E510
StateBlock::StateBlock()
{
    v[1] = 0;
    v[2] = 0;
    v[0] = 0;
    v[4] = 0;
    v[5] = 0;
    v[3] = 0;
    v[7] = 0;
    v[8] = 0;
    v[6] = 0;
    v[10] = 0;
    v[11] = 0;
    v[9] = 0;
    v[13] = 0;
    v[14] = 0;
    v[12] = 0;
    v[16] = 0;
    v[17] = 0;
    v[15] = 0;
    v[19] = 0;
    v[20] = 0;
    v[18] = 0;
    v[21] = 1;
    v[22] = 0;
    v[25] = 1;
    v[23] = 1;
    v[24] = 0;
}

