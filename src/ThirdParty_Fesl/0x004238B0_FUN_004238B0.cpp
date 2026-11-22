// Candidate for 0x004238B0 FUN_004238B0. Check: python tools/daocheck.py <this file>

extern unsigned char DAT_00c1da04;
extern int DAT_00bf13a8;
extern char DAT_00adff52;

struct FeslEntry {
    int a;
    void* b;
    unsigned int c;
};

extern FeslEntry DAT_00bf1b70[51];

// Initializes the 51-entry Fesl command table once.
// FUNCTION: 0x004238B0
void FUN_004238B0() {
    if (!DAT_00c1da04) {
        int v = DAT_00bf13a8;
        void* p = &DAT_00adff52;
        DAT_00bf1b70[0].a = v; DAT_00bf1b70[0].c = 0x434f4e4e; DAT_00bf1b70[0].b = p;
        DAT_00bf1b70[1].a = v; DAT_00bf1b70[1].c = 0x55534552; DAT_00bf1b70[1].b = p;
        DAT_00bf1b70[2].a = v; DAT_00bf1b70[2].c = 0x524c5354; DAT_00bf1b70[2].b = p;
        DAT_00bf1b70[3].a = v; DAT_00bf1b70[3].c = 0x52444154; DAT_00bf1b70[3].b = p;
        DAT_00bf1b70[4].a = v; DAT_00bf1b70[4].c = 0x4c4c5354; DAT_00bf1b70[4].b = p;
        DAT_00bf1b70[5].a = v; DAT_00bf1b70[5].c = 0x4c444154; DAT_00bf1b70[5].b = p;
        DAT_00bf1b70[6].a = v; DAT_00bf1b70[6].c = 0x474c5354; DAT_00bf1b70[6].b = p;
        DAT_00bf1b70[7].a = v; DAT_00bf1b70[7].c = 0x47444154; DAT_00bf1b70[7].b = p;
        DAT_00bf1b70[8].a = v; DAT_00bf1b70[8].c = 0x47444554; DAT_00bf1b70[8].b = p;
        DAT_00bf1b70[9].a = v; DAT_00bf1b70[9].c = 0x50444154; DAT_00bf1b70[9].b = p;
        DAT_00bf1b70[10].a = v; DAT_00bf1b70[10].c = 0x4347414d; DAT_00bf1b70[10].b = p;
        DAT_00bf1b70[11].a = v; DAT_00bf1b70[11].c = 0x5547414d; DAT_00bf1b70[11].b = p;
        DAT_00bf1b70[12].a = v; DAT_00bf1b70[12].c = 0x55474445; DAT_00bf1b70[12].b = p;
        DAT_00bf1b70[13].a = v; DAT_00bf1b70[13].c = 0x55504c41; DAT_00bf1b70[13].b = p;
        DAT_00bf1b70[14].a = v; DAT_00bf1b70[14].c = 0x55425241; DAT_00bf1b70[14].b = p;
        DAT_00bf1b70[15].a = v; DAT_00bf1b70[15].c = 0x4547414d; DAT_00bf1b70[15].b = p;
        DAT_00bf1b70[16].a = v; DAT_00bf1b70[16].c = 0x45474547; DAT_00bf1b70[16].b = p;
        DAT_00bf1b70[17].a = v; DAT_00bf1b70[17].c = 0x45434e4c; DAT_00bf1b70[17].b = p;
        DAT_00bf1b70[18].a = v; DAT_00bf1b70[18].c = 0x45475251; DAT_00bf1b70[18].b = p;
        DAT_00bf1b70[19].a = v; DAT_00bf1b70[19].c = 0x45475253; DAT_00bf1b70[19].b = p;
        DAT_00bf1b70[20].a = v; DAT_00bf1b70[20].c = 0x514c454e; DAT_00bf1b70[20].b = p;
        DAT_00bf1b70[21].a = v; DAT_00bf1b70[21].c = 0x50454e54; DAT_00bf1b70[21].b = p;
        DAT_00bf1b70[22].a = v; DAT_00bf1b70[22].c = 0x504c5654; DAT_00bf1b70[22].b = p;
        DAT_00bf1b70[23].a = v; DAT_00bf1b70[23].c = 0x5247414d; DAT_00bf1b70[23].b = p;
        DAT_00bf1b70[24].a = v; DAT_00bf1b70[24].c = 0x50494e47; DAT_00bf1b70[24].b = p;
        DAT_00bf1b70[25].a = v; DAT_00bf1b70[25].c = 0x484f4d47; DAT_00bf1b70[25].b = p;
        DAT_00bf1b70[26].a = v; DAT_00bf1b70[26].c = 0x484d5251; DAT_00bf1b70[26].b = p;
        DAT_00bf1b70[27].a = v; DAT_00bf1b70[27].c = 0x4b49434b; DAT_00bf1b70[27].b = p;
        DAT_00bf1b70[28].a = v; DAT_00bf1b70[28].c = 0x4752454d; DAT_00bf1b70[28].b = p;
        DAT_00bf1b70[29].a = v; DAT_00bf1b70[29].c = 0x4b47414d; DAT_00bf1b70[29].b = p;
        DAT_00bf1b70[30].a = v; DAT_00bf1b70[30].c = 0x41425553; DAT_00bf1b70[30].b = p;
        DAT_00bf1b70[31].a = v; DAT_00bf1b70[31].c = 0x44495343; DAT_00bf1b70[31].b = p;
        DAT_00bf1b70[32].a = v; DAT_00bf1b70[32].c = 0x52455356; DAT_00bf1b70[32].b = p;
        DAT_00bf1b70[33].a = v; DAT_00bf1b70[33].c = 0x4b454550; DAT_00bf1b70[33].b = p;
        DAT_00bf1b70[34].a = v; DAT_00bf1b70[34].c = 0x4847414d; DAT_00bf1b70[34].b = p;
        DAT_00bf1b70[35].a = v; DAT_00bf1b70[35].c = 0x47525354; DAT_00bf1b70[35].b = p;
        DAT_00bf1b70[36].a = v; DAT_00bf1b70[36].c = 0x52434c4d; DAT_00bf1b70[36].b = p;
        DAT_00bf1b70[37].a = v; DAT_00bf1b70[37].c = 0x50434e54; DAT_00bf1b70[37].b = p;
        DAT_00bf1b70[38].a = v; DAT_00bf1b70[38].c = 0x484c5354; DAT_00bf1b70[38].b = p;
        DAT_00bf1b70[39].a = v; DAT_00bf1b70[39].c = 0x4841434b; DAT_00bf1b70[39].b = p;
        DAT_00bf1b70[40].a = v; DAT_00bf1b70[40].c = 0x48584652; DAT_00bf1b70[40].b = p;
        DAT_00bf1b70[41].a = v; DAT_00bf1b70[41].c = 0x4854534e; DAT_00bf1b70[41].b = p;
        DAT_00bf1b70[42].a = v; DAT_00bf1b70[42].c = 0x48545253; DAT_00bf1b70[42].b = p;
        DAT_00bf1b70[43].a = v; DAT_00bf1b70[43].c = 0x4854464e; DAT_00bf1b70[43].b = p;
        DAT_00bf1b70[44].a = v; DAT_00bf1b70[44].c = 0x52535251; DAT_00bf1b70[44].b = p;
        DAT_00bf1b70[45].a = v; DAT_00bf1b70[45].c = 0x5253434c; DAT_00bf1b70[45].b = p;
        DAT_00bf1b70[46].a = v; DAT_00bf1b70[46].c = 0x51454e54; DAT_00bf1b70[46].b = p;
        DAT_00bf1b70[47].a = v; DAT_00bf1b70[47].c = 0x514c5654; DAT_00bf1b70[47].b = p;
        DAT_00bf1b70[48].a = v; DAT_00bf1b70[48].c = 0x44514547; DAT_00bf1b70[48].b = p;
        DAT_00bf1b70[49].a = v; DAT_00bf1b70[49].c = 0x514b434b; DAT_00bf1b70[49].b = p;
        DAT_00bf1b70[50].a = v; DAT_00bf1b70[50].c = 0x55515545; DAT_00bf1b70[50].b = p;
        DAT_00c1da04 = 1;
    }
}
