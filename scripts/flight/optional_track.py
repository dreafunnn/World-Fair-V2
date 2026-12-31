"""Ensure the MP4 timed-text track is selectable and starts disabled."""
from pathlib import Path
from struct import unpack_from
from sys import argv

def boxes(data, start, end):
    while start + 8 <= end:
        size, name = unpack_from(">I4s", data, start)
        if not 8 <= size <= end - start:
            raise ValueError("Unexpected MP4 box size")
        yield name, start+8, start+size
        start += size

def children(data, region):
    return {key: (start, end) for key, start, end in boxes(data,*region)}

path=Path(argv[1])
data = path.read_bytes()
movie = children(data, (0,len(data)))[b'moov']
flags = []
for kind, begin, end in boxes(data,*movie):
    if kind != b'trak':
        continue
    track = children(data,(begin,end))
    media = children(data,track[b'mdia'])
    handler = media[b'hdlr'][0] + 8
    if data[handler:handler+4] in (b'sbtl', b'text', b'subt'):
        flags.append(track[b'tkhd'][0]+3)
if len(flags)!=1:
    raise ValueError("Expected one text track")
# FFmpeg can enable the first track of every type even with -disposition:s 0.
with path.open("r+b") as destination:
    for offset in flags:
        destination.seek(offset)
        destination.write(bytes([data[offset] & 0xFE]))
