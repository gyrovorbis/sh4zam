"""Scan IE64 code for the FIPR (0x7D) and FTRV (0x7E) opcodes, and for the
FP extension's FRSQRT (0xA0), FMIN (0xA1), FMAX (0xA2) and FSINCOS (0xA3).

Usage: scan_fpvec.py FPVEC FPEXT ARCHIVE.a [IMAGE.ie64 ...]
where FPVEC and FPEXT are each absent or present.

Archive members are read from the ar format directly, one file per member
whatever its name or suffix, so members that share a name are all scanned.
Each member's .text section is taken with 'objcopy -I elf64-little -O binary
-j .text', because plain objcopy does not recognise the IE64 architecture.
Each image is scanned only over its text range, taken from __text_start,
__text_end and __image_start in the ie64ld map beside it (IMAGE.map). Opcodes
are checked at 8-byte instruction boundaries.

With FPVEC 'absent', any FIPR or FTRV fails. With 'present', both must occur
somewhere in the scanned code, and FTRV must occur in the archive itself, so
that inline uses in the images cannot stand in for it. FPEXT works the same
way for FRSQRT, FMIN, FMAX and FSINCOS, all of which must occur somewhere,
and FRSQRT and FSINCOS must occur in the archive itself.
"""

import subprocess
import sys
import tempfile
from pathlib import Path

FPVEC = {0x7D: "FIPR", 0x7E: "FTRV"}
FPEXT = {0xA0: "FRSQRT", 0xA1: "FMIN", 0xA2: "FMAX", 0xA3: "FSINCOS"}
OPCODES = {**FPVEC, **FPEXT}


def hits(data):
    return [off for off in range(0, len(data) - len(data) % 8, 8) if data[off] in OPCODES]


def ar_members(path):
    """Yield (name, bytes) for each regular member of a System V/GNU archive."""
    data = Path(path).read_bytes()
    if data[:8] != b"!<arch>\n":
        raise SystemExit(f"{path}: not an ar archive")
    pos, names = 8, b""
    while pos + 60 <= len(data):
        header = data[pos:pos + 60]
        name = header[:16].decode("ascii", "replace").rstrip()
        size = int(header[48:58].decode("ascii").strip())
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name in ("/", "/SYM64/"):
            continue
        if name == "//":
            names = body
            continue
        if name.startswith("/") and name[1:].isdigit():
            start = int(name[1:])
            name = names[start:names.index(b"/\n", start)].decode("ascii", "replace")
        elif name.startswith("#1/") and name[3:].isdigit():
            # BSD long name, stored at the start of the member, as ie64-ar writes it.
            length = int(name[3:])
            name = body[:length].rstrip(b"\0").decode("ascii", "replace")
            body = body[length:]
        if name.startswith("__.SYMDEF"):
            continue  # BSD symbol index, not an object file
        yield name.rstrip("/"), body


def archive_texts(archive):
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        for index, (name, body) in enumerate(ar_members(archive)):
            member = tmp / f"{index}.member"
            out = tmp / f"{index}.text"
            member.write_bytes(body)
            subprocess.run(["objcopy", "-I", "elf64-little", "-O", "binary",
                            "-j", ".text", str(member), str(out)], check=True)
            yield f"{archive}:{name}#{index}", out.read_bytes()


def image_text(image):
    image = Path(image)
    symbols = {}
    for line in image.with_suffix(".map").read_text().splitlines():
        fields = line.split()
        if len(fields) == 2 and fields[0].startswith("0x"):
            symbols[fields[1]] = int(fields[0], 16)
    data = image.read_bytes()
    start = symbols["__text_start"] - symbols["__image_start"]
    end = symbols["__text_end"] - symbols["__image_start"]
    if not 0 <= start < end <= len(data):
        raise SystemExit(f"{image}: bad text range {start}..{end} for {len(data)} bytes")
    return data[start:end]


def main(argv):
    modes = ("absent", "present")
    if len(argv) < 4 or argv[1] not in modes or argv[2] not in modes:
        raise SystemExit(__doc__)
    expect = {**dict.fromkeys(FPVEC, argv[1]), **dict.fromkeys(FPEXT, argv[2])}
    archive, images = argv[3], argv[4:]
    seen, archive_seen = set(), set()
    members = list(archive_texts(archive))
    units = members + [(img, image_text(img)) for img in images]
    for index, (label, data) in enumerate(units):
        found = hits(data)
        ops = {data[off] for off in found}
        seen |= ops
        if index < len(members):
            archive_seen |= ops
        print(f"{label}: text={len(data)} fpvec={sum(data[o] in FPVEC for o in found)} "
              f"fpext={sum(data[o] in FPEXT for o in found)}")
        unexpected = sorted(OPCODES[op] for op in ops if expect[op] == "absent")
        if unexpected:
            print(f"{label}: unexpected {', '.join(unexpected)}", file=sys.stderr)
            return 1
    missing = [name for op, name in OPCODES.items() if expect[op] == "present" and op not in seen]
    if missing:
        print(f"missing from the build: {', '.join(missing)}", file=sys.stderr)
        return 1
    archive_needs = {0x7E} if argv[1] == "present" else set()
    if argv[2] == "present":
        archive_needs |= {0xA0, 0xA3}
    missing = [OPCODES[op] for op in sorted(archive_needs - archive_seen)]
    if missing:
        print(f"{archive}: {', '.join(missing)} missing from the archive", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
