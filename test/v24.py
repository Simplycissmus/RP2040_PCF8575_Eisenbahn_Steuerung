"""Check the physical interface of the V2.4 study against the installed layout.
KiCad 10 file fixture. Run test/layout.py first for the independent V2.3 ROM map.
"""
from pathlib import Path
import re
from collections import Counter

def field(text, key):
    if key == "net":
        net = re.search(r'\(net "([^"]+)"\)',text)
        return net[1] if net else ""
    match = re.search(r'\(' + key + r' ([^()\n]+)\)', text)
    return match[1].strip('"') if match else ''

def load(text):
    parts = {}
    for fp in text.split('\n\t(footprint "')[1:]:
        fp = fp.split('\n\t)')[0]
        ref = re.search(r'\(property "Reference" "([^"]+)"', fp)[1]
        assert ref not in parts
        pads = []
        for p in fp.split('\n\t\t(pad "')[1:]:
            p = p.split('\n\t\t)')[0]
            pin, shape = p.split('"',1)
            geometry = (shape.splitlines()[0].strip(), field(p,'at'), field(p,'size'), field(p,'drill'))
            pads.append((pin,geometry,field(p,'net')))
        parts[ref] = (field(fp,'at'),field(fp,'layer'),pads)
    return parts

old = load(Path('hardware/CarrierBoardV2.kicad_pcb').read_text())
pcb = Path('hardware/v2.4/CarrierBoardV24.kicad_pcb').read_text()
new = load(pcb)
assert len(old)==54 and len(new)==49
mapping = {'J1':'J1','J2a':'J2','J3b':'J3','J4':'J4','J5':'J5','J6':'J6',
           'J_BRK':'J7','J_USB1':'J_USB1','MH1':'MH1','MH2':'MH2'}
def pads(item):
    return {n:net for n,g,net in item[2] if n}
total = 0
for a,b in mapping.items():
    l,r = old[a],new[b]
    assert l[:2]==r[:2] and l[0] and l[1]=='F.Cu', (a,l[:2],r[:2])
    assert Counter((n,g) for n,g,_ in l[2])==Counter((n,g) for n,g,_ in r[2]),a
    for pin,_,net in l[2]:
        assert pin in pads(r) or not pin
        if a.startswith('MH') or not pin:
            continue
        dest = pads(r)[pin]
        if a=='J_USB1' and pin=='SH':
            assert not net and dest=='/GND'
        elif (a=='J_BRK' and pin=='1') or (a=='J_USB1' and pin in ('A8','B8')):
            assert dest.startswith('unconnected-')
        else:
            assert net and net==dest, (a,pin,net,dest)
        if a in ('J1','J2a','J3b','J4','J5','J6'):
            total+=1
assert total==76
for ref in ('U1','U2','U3','U4'):
    for pin, net in pads(old[ref]).items():
        if ref=='U3' and pin in ('26','36','37') or net.startswith('uncon_'):
            assert pads(new[ref])[pin].startswith('unconnected-')
        else:
            assert net==pads(new[ref])[pin], (ref,pin)
assert pads(new['VR1'])=={'1':'/GND','2':'/+3V3','3':'/VIN_OR'}
for i,name in enumerate(['USB_AFTER_F1','J2A_AFTER_F2'],1):
    assert pads(new['D'+str(i)])=={'1':'/VIN_OR','2':'/'+name}
    assert pads(new['F'+str(i)])=={'1':['/VBUS_RAW','/J2A_RAW'][i-1],'2':'/'+name}
for n in range(8,13):
    assert pads(new['C'+str(n)])=={'1':'/+3V3','2':'/GND'}
assert pads(new['C7'])=={'1':'/EN','2':'/GND'}
edges = re.findall(r'\n\t\(gr_(?:line|arc)\n(.*?)\n\t\)',pcb,re.S)
assert len(edges)==10 and all(field(e,'layer')=='Edge.Cuts' for e in edges)
coords = Counter(field(e,k) for e in edges for k in ('start','end'))
assert set(coords.values())=={2}
assert set(coords)=={'50 95','240 95','240 135','146.25 135','146.25 128.75',
                     '145.25 127.75','125.25 127.75','124.25 128.75','124.25 135','50 135'}
assert pcb.count('(filled_polygon')>=3
print('V2.4 matches all 76 J1-J6 contacts, connector geometry, mounting holes and active controller nets.')
