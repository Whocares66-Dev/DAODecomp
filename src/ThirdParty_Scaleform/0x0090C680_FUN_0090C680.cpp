struct File { virtual void f0(); virtual const char* f1(); };
struct JPEG { virtual void f0(); virtual void f1(); virtual void* f2(File*); };
struct PNG { virtual void f0(); virtual void* f1(File*); };
struct Log { char pad[20]; };
void* __stdcall FUN_00419F80(File*, int);
void* __stdcall FUN_0041A660(File*);
void FUN_0090C4E0(char*, const char*, const char*);
// Loads an image using the selected decoder and reports failures.
// FUNCTION: 0x0090C680
void* FUN_0090C680(File* file, int type, int mode, Log* log, JPEG* jpeg, PNG* png) {
 void* result = 0;
 switch(type) {
 case 13: result = FUN_00419F80(file, mode == 3 ? 9 : 0); break;
 case 14: result = FUN_0041A660(file); break;
 case 10:
  if (!jpeg) { if (log) FUN_0090C4E0((char*)log + 20, "Unable to load JPEG at URL \"%s\" - libjpeg not included\n", file->f1()); }
  else result = jpeg->f2(file);
  break;
 case 11:
  if (!png) { if (log) FUN_0090C4E0((char*)log + 20, "Unable to load PNG at URL \"%s\" - GFxPNGState not set\n", file->f1()); }
  else result = png->f1(file);
  break;
 default:
  if (log) FUN_0090C4E0((char*)log + 20, "Default image loader failed to load '%s'", file->f1());
 }
 return result;
}
