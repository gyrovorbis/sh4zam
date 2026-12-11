# IE64 maths timing

`run_bench.sh` times a maths workload on the headless engine, with the JIT and
with the interpreter. Set `IE64_SDK` and `IE64_ENGINE`, then run it with a
POSIX shell and Python 3. The argument is the number of runs per mode
(default 5).

```sh
test/ie64/timing/run_bench.sh
EXTRA_CFLAGS='-DBENCH_ITERATIONS=512' test/ie64/timing/run_bench.sh 3
```

Settings:

- `OPT` sets the optimisation level (default `-O2`).
- `EXTRA_CFLAGS` and `BENCH_CPPFLAGS` add compiler arguments, separated by
  spaces, to the archive and the images.
- `-DBENCH_MULT` in `EXTRA_CFLAGS` times only `shz_mat4x4_mult` and
  `shz_mat4x4_apply`.
- `BENCH_MAX_NATIVE_DELTA` and `BENCH_MAX_HELPER_EXITS` fail the run if the
  retired-instruction or helper exit difference of any JIT run is above
  them, and report a lower one.

Each run times a benchmark image and a control image that skips only the
timed loop, so the difference is the cost of the workload. Both images hash
their results into a checksum, and the runner stops if the checksums differ
between the images or between the JIT and the interpreter.

Each `RUN` line gives the benchmark and control times and, with the JIT, the
difference in natively retired instructions and helper exits. `clock=rtc_us`
means microseconds from the engine's monotonic counter. Each `BENCH_SUMMARY`
line is a JSON object with the median, minimum and maximum of each time.
Unlike the times, the retired-instruction difference does not depend on the
host's load, so with the same engine a change in it points to a change in
the generated code.

To compare two builds, or a build with a speed baseline, run the harness for
each on the same host with the same SDK, engine and arguments, and compare
the `BENCH_SUMMARY` lines. For the FIPR and FTRV instructions:

```sh
EXTRA_CFLAGS=-mno-fpvec test/ie64/timing/run_bench.sh 5
EXTRA_CFLAGS=-mfpvec test/ie64/timing/run_bench.sh 5
```

Builds that compute the same results report the same checksum.
