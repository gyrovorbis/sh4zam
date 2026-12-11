# FIPR, FTRV and FP extension checks

`run.sh` checks the compiler's default, `-mfpvec`, `-mno-fpvec`, `-mfpext`
and `-mno-fpext` builds.
Run it from the repo root with `IE64_SDK` and `IE64_ENGINE` set:

```sh
IE64_SDK=/path/to/sdk IE64_ENGINE=/path/to/ie_headless sh test/ie64/fpvec/run.sh
```

At `-O0` and `-O2`, it:

1. runs `make check` with the compiler's default, so the scan must match the
   setting that the build detects;
2. runs `make check` with `EXTRA_CFLAGS=-mfpvec`, so every fixture must pass
   and the scan must find both instructions;
3. runs `make check` again with `EXTRA_CFLAGS=-mno-fpvec` in the same build
   directory, which must rebuild every object and leave neither instruction;
4. runs `make check` with `-mfpext` and then `-mno-fpext`, so the scan must
   find the FP extension instructions and then none of them;
5. builds `fpvec_check.c` with `-mfpvec` and with `-mno-fpvec`, which
   compares the vector routines with a reference that sums in the software
   order, bit for bit except that NaN results need only be NaN, and requires
   73 from it and 74 from its failing variant.

Every version check, fixture and `fpvec_check` image runs with the JIT and
with `-nojit`.
