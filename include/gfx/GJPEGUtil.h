#ifndef INC_GJPEGUTIL_H
#define INC_GJPEGUTIL_H

#include "GTypes.h"
#include "GMemory.h"

class GJPEGInput;
class GJPEGOutput;

class GFile;

class GJPEGInput : public GNewOverrideBase {
public:
  static GJPEGInput *GSTDCALL Create(GFile *pin);

  static GJPEGInput *GSTDCALL CreateSwfJpeg2HeaderOnly(GFile *pin);
  static GJPEGInput *GSTDCALL CreateSwfJpeg2HeaderOnly(const UByte *pbuffer,
                                                       size_t bufSize);
  virtual ~GJPEGInput();

  virtual void DiscardPartialBuffer() = 0;
  virtual int StartImage() = 0;
  virtual int StartRawImage() = 0;
  virtual int FinishImage() = 0;

  virtual UInt GetHeight() const = 0;
  virtual UInt GetWidth() const = 0;
  virtual int ReadScanline(unsigned char *prgbData) = 0;
  virtual int ReadRawData(void **pprawData) = 0;

  virtual void *GetCInfo() = 0;

  virtual bool IsErrorOccurred() const = 0;
};

class GJPEGOutput : public GNewOverrideBase {
public:
  static GJPEGOutput *GSTDCALL Create(GFile *pout, int width, int height,
                                      int quality);
  static GJPEGOutput *GSTDCALL Create(GFile *pout);

  virtual ~GJPEGOutput();

  virtual void WriteScanline(unsigned char *prgbData) = 0;
  virtual void WriteRawData(const void *prawData) = 0;
  virtual void CopyCriticalParams(void *pSrcDecompressInfo) = 0;
  virtual void *GetCInfo() = 0;
};

#endif
