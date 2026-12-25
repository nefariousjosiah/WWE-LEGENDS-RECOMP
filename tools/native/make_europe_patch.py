#!/usr/bin/env python3
"""Make generated/native/europe_patch.cpp: what turns the Europe disc's program into the USA one.

The Europe disc's files are the USA disc's, byte for byte, except default.xex: the same game compiled
again, with its functions, texts and tables at slightly different addresses. The port is recompiled
from the USA program, so src/disc_version.cpp rearranges the Europe one into it as it's loaded.

Both programs are needed, unpacked, as the port sees them. With each disc in turn:

    $env:SVR_DUMP_PROGRAM = "logs\\program_usa.bin"      (then logs\\program_europe.bin)
    legends.exe --game_data_root="<disc image>"

    python tools/native/make_europe_patch.py logs/program_usa.bin logs/program_europe.bin

The result is made from the game's program, so like everything in generated/ it isn't committed.

A dump is: u32 size of the XEX headers, the headers, the image at 0x82000000 (little-endian size).

The patch, before compression (little-endian): u32 number of steps, u32 size of the new bytes; the
steps, each {u32 from, u32 count, u32 fresh}: copy `count` words from word `from` of the Europe
program, then take `fresh` words from the new bytes; then what to add to each copied word (big-endian
words, only those that change: u32 count, words skipped, words to add); then the new bytes. The
program is the headers, padded to 64 KB, followed by the image.
"""
import array
import struct
import sys
import zlib
from pathlib import Path

HEADER_ROOM = 0x10000
BASE = 0x82000000


def load(path):
    raw = Path(path).read_bytes()
    size = struct.unpack_from("<I", raw)[0]
    if size > HEADER_ROOM:
        sys.exit(f"{path}: headers of {size} bytes")
    return size, raw[4:4 + size].ljust(HEADER_ROOM, b"\0") + raw[4 + size:]


def sections(prog):
    img = prog[HEADER_ROOM:]
    pe = struct.unpack_from("<I", img, 0x3C)[0]
    count, opt = struct.unpack_from("<H", img, pe + 6)[0], struct.unpack_from("<H", img, pe + 20)[0]
    out = []
    for i in range(count):
        at = pe + 24 + opt + 40 * i
        vsize, va = struct.unpack_from("<2I", img, at + 8)
        out.append((img[at:at + 8].rstrip(b"\0").decode(), va, vsize))
    return out


def words(data):
    a = array.array("I", data)
    a.byteswap()
    return a


def code_mask(w):
    """An instruction without the parts that move with addresses."""
    op = w >> 26
    if op == 18:
        return w & 0xFC000003  # b, bl
    if op == 16:
        return w & 0xFFFF0003  # bc
    if op == 15 and (w >> 16 & 31) == 0 and 0x8200 <= (w & 0xFFFF) < 0x82C0:
        return w & 0xFFFF0000 | 1  # lis with the top half of an address
    if op in (14, 24, 58, 62) or 32 <= op < 56:
        return w & 0xFFFF0000  # the bottom half, maybe
    return w


def data_mask(w):
    return 0x82000000 if BASE <= w < BASE + 0xBF0000 else w


def align(a, b, a0, a1, b0, b1, mask, run):
    """Steps {b from, count, fresh} covering a[a0:a1] from b[b0:b1]."""
    ma, mb = [mask(w) for w in a[a0:a1]], [mask(w) for w in b[b0:b1]]
    steps, i, j, n, m = [], 0, 0, len(ma), len(mb)
    while i < n:
        s = i
        while i < n and j < m and ma[i] == mb[j]:
            i, j = i + 1, j + 1
        copied, src = i - s, b0 + j - (i - s)
        if i == n:
            steps.append((src, copied, 0))
            break
        found = None
        for total in range(1, 8000):
            for di in (range(total + 1) if total < 400 else (0, total)):
                dj = total - di
                if i + di + run <= n and ma[i + di:i + di + run] == mb[j + dj:j + dj + run]:
                    found = di, dj
                    break
            if found:
                break
        if not found:
            steps.append((src, copied, n - i))
            break
        steps.append((src, copied, found[0]))
        i, j = i + found[0], j + found[1]
    return steps


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    usa_header, usa = load(sys.argv[1])
    eur_header, eur = load(sys.argv[2])
    out = Path(sys.argv[3] if len(sys.argv) > 3 else "generated/native/europe_patch.cpp")
    if len(usa) != len(eur):
        sys.exit("the two programs have different sizes")
    a, b = words(usa), words(eur)
    room = HEADER_ROOM // 4

    # Section by section; what lies between them (headers, padding) in the same place.
    steps, at = [], 0
    for (name, va, size), (name_b, va_b, size_b) in zip(sections(usa), sections(eur)):
        if name != name_b:
            sys.exit(f"sections differ: {name} and {name_b}")
        start, end = room + va // 4, room + (va + size + 3) // 4
        start_b, end_b = room + va_b // 4, room + (va_b + size_b + 3) // 4
        if start > at:
            steps += align(a, b, at, start, at, start, lambda w: w, 4)
        code = name in (".text", "BINK")
        part = align(a, b, start, end, start_b, end_b, code_mask if code else data_mask,
                     12 if code else 4)
        print(f"{name:10} {size:8X} bytes: {len(part)} steps, {sum(s[2] for s in part)} new words")
        steps += part
        at = end
    steps += align(a, b, at, len(a), at, len(b), lambda w: w, 4)

    skips, adds, fresh, pos, last = array.array("I"), array.array("I"), array.array("I"), 0, 0
    for src, count, new in steps:
        for k in range(count):
            d = (a[pos + k] - b[src + k]) & 0xFFFFFFFF
            if d:
                skips.append(pos + k - last)
                adds.append(d)
                last = pos + k + 1
        pos += count
        fresh.extend(a[pos:pos + new])
        pos += new
    # Applying it has to give the USA program.
    check, pos = array.array("I"), 0
    for src, count, new in steps:
        check.extend(b[src:src + count])
        check.extend(fresh[pos:pos + new])
        pos += new
    pos = 0
    for skip, add in zip(skips, adds):
        pos += skip
        check[pos] = (check[pos] + add) & 0xFFFFFFFF
        pos += 1
    if check != a:
        sys.exit("the patch doesn't give the USA program")
    fresh.byteswap()
    body = struct.pack("<II", len(steps), len(fresh) * 4)
    # Column by column: like bytes next to each other compress better.
    table = array.array("I", [s[c] for c in range(3) for s in steps])
    body += table.tobytes() + struct.pack("<I", len(skips)) + skips.tobytes() + adds.tobytes()
    body += fresh.tobytes()
    packed = zlib.compress(body, 9)
    print(f"{len(steps)} steps, {len(skips)} changed words, {len(fresh)} new words: "
          f"{len(body)} bytes, {len(packed)} compressed")

    lines = [", ".join(str(x) for x in packed[i:i + 32]) for i in range(0, len(packed), 32)]
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(
        "// Generated by tools/native/make_europe_patch.py from the USA and Europe programs.\n"
        "#include <cstddef>\n#include <cstdint>\n\n"
        f"extern const uint32_t g_europe_program_crc = 0x{zlib.crc32(eur):08X};\n"
        f"extern const uint32_t g_usa_program_crc = 0x{zlib.crc32(usa):08X};\n"
        f"extern const size_t g_europe_patch_unpacked = {len(body)};\n"
        f"extern const size_t g_europe_patch_size = {len(packed)};\n"
        "extern const uint8_t g_europe_patch[] = {\n" + ",\n".join(lines) + "};\n",
        encoding="ascii", newline="\n")
    print("wrote", out)


if __name__ == "__main__":
    main()
