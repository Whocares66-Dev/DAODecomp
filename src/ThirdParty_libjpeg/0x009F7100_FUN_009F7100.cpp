struct jpeg_compress_struct;
int jpeg_quality_scaling(int quality);
void jpeg_set_linear_quality(jpeg_compress_struct *cinfo, int scale_factor,
                             int force_baseline);

// Sets JPEG quality after converting the quality value to a scale factor.
// FUNCTION: 0x009F7100
void FUN_009F7100(jpeg_compress_struct *cinfo, int quality,
                  int force_baseline) {
  jpeg_set_linear_quality(cinfo, jpeg_quality_scaling(quality), force_baseline);
}
