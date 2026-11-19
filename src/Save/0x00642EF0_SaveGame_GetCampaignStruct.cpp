namespace Gff4 {
struct Ref {
    int unk0;
    int unk4;
    int unk8;
};

class BlockRef : public Ref {
public:
    Ref GetStructField(unsigned int id);
};

class File {
public:
    BlockRef GetRootRef();
};

class RootedFile : public File {
};
}

class SaveGame {
public:
    void GetCampaignStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00642EF0
void SaveGame::GetCampaignStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.unk0 != 0) {
            Gff4::Ref s = root.GetStructField(0x3e80);
            if (s.unk0 != 0) {
                *(Gff4::Ref*)outHandle = s;
                return;
            }
        }
    }
    Gff4::Ref* out = (Gff4::Ref*)outHandle;
    out->unk0 = 0;
    out->unk4 = 0;
    out->unk8 = 0;
}
