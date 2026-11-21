namespace Gff4 {
class TemplateView { public: void* FindFieldById(unsigned int fieldId); };
class StructReader { public:
 TemplateView* GetTemplateView(void* out);
 unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}
class Plots {
public:
 Gff4::StructReader* GetFlagAssistStruct(void* out, unsigned int plotIndex, int flagId, unsigned int index);
 int GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index);
};
// FUNCTION: 0x0075CA20
int Plots::GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index) {
 int structBuf[4];
 unsigned char defaultValue = 0;
 int viewBuf[4];
 Gff4::StructReader* reader = GetFlagAssistStruct(structBuf, plot, flag, index);
 void* field = reader->GetTemplateView(viewBuf)->FindFieldById(0x32dd);
 return reader->ReadByte(field, &defaultValue) != 0;
}
