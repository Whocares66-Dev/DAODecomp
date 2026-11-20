struct GFileConstants { char pad[0x48]; int unk48; int unk4C; };
class GZLibFile {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual void vf34(); virtual int vfunction15(int, int);
 int pad04[3]; GFileConstants* unk10;
 int FUN_00916B10();
};
// Returns the current position after seeking to the end and restoring the position.
// FUNCTION: 0x00916B10
int GZLibFile::FUN_00916B10() {
 if (!unk10) return 0;
 if (unk10->unk48) return 0;
 int pos = unk10->unk4C;
 int result = vfunction15(0, 2);
 vfunction15(pos, 0);
 return result;
}

