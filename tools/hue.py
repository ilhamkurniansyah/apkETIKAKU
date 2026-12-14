from PIL import Image
import collections
import sys

path = sys.argv[1]
im = Image.open(path).convert("RGB")
cnt = collections.Counter()
for r, g, b in im.get_flattened_data() if hasattr(im, "get_flattened_data") else im.getdata():
    if r > 180 and 90 < g < 190 and b < 110:
        cnt[(r // 4 * 4, g // 4 * 4, b // 4 * 4)] += 1
for c, n in cnt.most_common(12):
    print("#%02X%02X%02X" % c, n)

print("--- greens ---")
cnt = collections.Counter()
for r, g, b in im.get_flattened_data() if hasattr(im, "get_flattened_data") else im.getdata():
    if g > 90 and g > r + 25 and g > b + 5 and r < 140:
        cnt[(r // 4 * 4, g // 4 * 4, b // 4 * 4)] += 1
for c, n in cnt.most_common(12):
    print("#%02X%02X%02X" % c, n)