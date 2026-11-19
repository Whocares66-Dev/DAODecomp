class Resources {
public:
    int Size();
    int unk0;
};

namespace GUI {
class ScaleformResourceFile {
public:
    int pad0[11];
    Resources GFile_data;
    int GetLength();
};
}

// FUNCTION: 0x00523140
int GUI::ScaleformResourceFile::GetLength() {
    if (GFile_data.unk0 != 0) {
        return GFile_data.Size();
    }
    return 0;
}
