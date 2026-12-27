"""V2.4 fixture. Sample both adjacent pours along the routed inner USB pair."""
from pathlib import Path
from collections import defaultdict
import math
import re

pcb = Path('hardware/v2.4/CarrierBoardV24.kicad_pcb').read_text()

def point(s, name):
    return tuple(map(float, re.search(r'\(' + name + r' ([-.\d]+) ([-.\d]+)\)',s).groups()))

# Bin each non-horizontal polygon edge by y for a ray crossing query.
planes = {}
for block in pcb.split('\n\t(zone\n')[1:]:
    block = block.split('\n\t)')[0]
    match = re.search(r'\(layer "(In[13].Cu)"\)', block)
    if not match:
        continue
    assert '(net "/GND")' in block
    fills = block.split('(filled_polygon')[1:]
    assert len(fills) == 1
    pts = [tuple(map(float,p)) for p in re.findall(r'\(xy ([-.\d]+) ([-.\d]+)\)', fills[0])]
    bins = defaultdict(list)
    for a,b in zip(pts,pts[1:]+pts[:1]):
        if a[1] == b[1]:
            continue
        for n in range(int(min(a[1],b[1])),int(max(a[1],b[1]))+1):
            bins[n].append((*a,*b))
    planes[match[1]] = bins
assert len(planes) == 2

def copper(edges,x,y):
    return sum((y1>y) != (y2>y) and x < x1+(x2-x1)*(y-y1)/(y2-y1)
               for x1,y1,x2,y2 in edges[int(y)]) % 2

length = defaultdict(float)
for block in pcb.split('\n\t(segment\n')[1:]:
    block = block.split('\n\t)')[0]
    match = re.search(r'\(net "/(USB_D[PM])"\)',block)
    if not match or '(layer "In2.Cu")' not in block:
        continue
    assert '(width 0.16)' in block
    a,b = point(block,'start'),point(block,'end')
    dx,dy = b[0]-a[0],b[1]-a[1]
    dist = math.hypot(dx,dy)
    length[match[1]] += dist
    count = math.ceil(dist / 0.05)
    for i in range(count+1):
        for offset in [-0.08,0,0.08]:
            x = a[0]+dx*i/count-dy*offset/dist
            y = a[1]+dy*i/count+dx*offset/dist
            if x < 149.6 or x > 223.4:  # exclude the two via fanouts
                continue
            for layer,edges in planes.items():
                assert copper(edges,x,y), (layer,match[1],x,y)
assert len(length) == 2 and min(length.values()) > 74
print('Ground sampled on both adjacent layers. Inner lengths in mm',dict(length))
