struct ENCODING;
extern const ENCODING internal_little2_encoding;

// FUNCTION: 0x00863510
const ENCODING *XmlGetUtf16InternalEncoding(void)
{
    return &internal_little2_encoding;
}
