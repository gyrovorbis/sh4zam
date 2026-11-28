/* Makefile.ie64 preprocesses this file to find whether the compiler, with
   the given flags, uses FIPR and FTRV, and the FP extension. */
#ifdef __IE64_FPVEC__
int shz_fpvec_present;
#else
int shz_fpvec_absent;
#endif
#ifdef __IE64_FPEXT__
int shz_fpext_present;
#else
int shz_fpext_absent;
#endif
