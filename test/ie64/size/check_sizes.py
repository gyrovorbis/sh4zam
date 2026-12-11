"""Check IE64 image sizes and the compiler's removal of unused SH4ZAM code."""

import subprocess
import sys
from pathlib import Path


def link_image(cc, image, *inputs):
    map_file = image.with_suffix(".map")
    image.unlink(missing_ok=True)
    map_file.unlink(missing_ok=True)
    result = subprocess.run([*cc, "--map", map_file, "-o", image, *inputs])
    if result.returncode:
        print(f"{image.name}: link failed (compiler exit {result.returncode})", flush=True)
        return None

    lines = map_file.read_text().splitlines()
    if not lines or lines[0] != "IE64 baremetal-low map":
        raise SystemExit(f"{map_file}: expected a baremetal-low link map")
    symbols = {}
    for line in lines:
        fields = line.split()
        if len(fields) == 2 and fields[1] in ("__text_start", "__text_end"):
            symbols[fields[1]] = int(fields[0], 16)
    return image.stat().st_size, symbols["__text_end"] - symbols["__text_start"]


def report_size(name, sizes, baseline):
    if sizes is None:
        return
    image, text = sizes
    comparison = ""
    if baseline is not None:
        comparison = f" vs empty: image {image - baseline[0]:+d}, text {text - baseline[1]:+d}"
    print(f"{name}.ie64: image={image} bytes, text={text} bytes{comparison}", flush=True)


def main():
    out, archive = map(Path, sys.argv[1:3])
    cc = sys.argv[3:]
    source = Path(__file__).parent
    out.mkdir(parents=True, exist_ok=True)

    empty = source / "empty.c"
    umbrella = ["-DSHZ_SIZE_UMBRELLA", empty]
    baseline = link_image(cc, out / "empty.ie64", empty)
    report_size("empty", baseline, baseline)
    included = link_image(cc, out / "umbrella.ie64", *umbrella)
    report_size("umbrella", included, baseline)
    consumer = link_image(cc, out / "consumer.ie64",
                          source / "consumer_main.c", source / "consumer_matrix.c", archive)
    report_size("consumer", consumer, baseline)

    assembly = out / "umbrella.s"
    subprocess.run([*cc, "-c", "-S", "-o", assembly, *umbrella], check=True)
    labels = subprocess.run(["grep", "-Ec", r"^[[:blank:]]*shz_[[:alnum:]_]*:", assembly],
                            capture_output=True, text=True)
    if labels.returncode > 1:
        raise SystemExit(labels.stderr)
    count = int(labels.stdout)
    print(f"{assembly.name}: {count} shz_ function labels (expected 0)", flush=True)

    if included is not None and baseline is not None and included != baseline:
        print("umbrella.ie64: image and text sizes must match empty.ie64", file=sys.stderr)
    return int(baseline is None or included != baseline or consumer is None or count != 0)


if __name__ == "__main__":
    sys.exit(main())
