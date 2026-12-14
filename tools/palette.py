from PIL import Image
import collections
import sys

path = sys.argv[1]
box = tuple(int(v) for v in sys.argv[2:6]) if len(sys.argv) >= 6 else None
im = Image.open(path).convert("RGB")
print("size", im.size)
if box:
    im = im.crop(box)
cnt = collections.Counter(im.getdata())
for c, n in cnt.most_common(26):
    print("#%02X%02X%02X" % c, n)