#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
void __cdecl _invalid_parameter_noinfo();



inline void InitImageView(Gff4::ImageView& view, void* data, unsigned int size)
{
    view.unk0 = (unsigned int)data;
    view.unk4 = size;
}

struct StructReader {
    int f[4];
};

class ScriptVariableTable {
public:
    int pad0[0xD4 / 4];
    void ReadFromListField17000(StructReader* r, int a, bool b);
};

class CCModule {
public:
    char pad0[0x394];
    ScriptVariableTable variableTable;
    char pad1[0x470 - 0x394 - 0xD4];
    ECBase::ECDynArray<Resources> cifs;
    void ReadScriptVariablesFromCifs();
};

// FUNCTION: 0x005FF010
void CCModule::ReadScriptVariablesFromCifs()
{
    int count = cifs.size();
    if (count > 0) {
        for (int i = count - 1; i >= 0; --i) {
            unsigned int image[2];
            Gff4::ImageView& v = *(Gff4::ImageView*)image;
            InitImageView(v, cifs[i].Data(), cifs[i].Size());
            if (v.unk0 != 0 && v.unk4 > 0x1c && *(unsigned int*)v.unk0 == 0x20464647 &&
                ((unsigned int*)v.unk0)[1] == 0x302e3456) {
                StructReader reader;
                v.GetRootStructReader(&reader);
                variableTable.ReadFromListField17000(&reader, 1, false);
            }
        }
    }
}
