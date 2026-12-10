"""Write an NSO's text/rodata/data as one flat image (as loaded), for native/sz/test_host (SZ_MAIN)."""
import struct, sys, lz4.block
d = open(sys.argv[1], 'rb').read()
segs = [struct.unpack_from('<III', d, 0x10 + i * 0x10) for i in range(3)]
csz = struct.unpack_from('<III', d, 0x60)
flags = struct.unpack_from('<I', d, 0xC)[0]
img = bytearray()
for i, ((fo, mo, sz), c) in enumerate(zip(segs, csz)):
    raw = lz4.block.decompress(d[fo:fo + c], uncompressed_size=sz) if flags & (1 << i) else d[fo:fo + sz]
    img[len(img):mo] = bytes(max(0, mo - len(img)))
    img[mo:mo + sz] = raw
open(sys.argv[2], 'wb').write(img)
print(len(img))
