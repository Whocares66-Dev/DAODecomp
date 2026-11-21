// Selects a handler from a table according to the message type.
// FUNCTION: 0x004252C0
int __stdcall FUN_004252C0(int* table, int* message)
{
    switch (message[6]) {
    case 0x61636869: return table[0x70/4];
    case 0x61636374: return table[0x6c/4];
    case 0x6173736f: return table[0x74/4];
    case 0x626c6f62: return table[0x78/4];
    case 0x63686e6b: return table[0x7c/4];
    case 0x636c7562: return table[0x80/4];
    case 0x6664626b: return table[0x8c/4];
    case 0x66696c74: return table[0xa8/4];
    case 0x66706c61: return table[0x90/4];
    case 0x66737973: return table[0x84/4];
    case 0x6773756d: return table[0x94/4];
    case 0x706e6f77: return table[0xa0/4];
    case 0x70726573: return table[0xa4/4];
    case 0x72616e6b: return table[0xac/4];
    case 0x72656370: return table[0xb0/4];
    case 0x786d7367: return table[0x88/4];
    default: return 0;
    }
}
