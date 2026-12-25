"""Verify all delivered RGBA PNG pixels against the private indexed reference pack.
Usage: python test_assets.py /path/to/walk03 /path/to/output.raw
The raw test data stays outside the source archive.
"""
from pathlib import Path
import struct,sys
from PIL import Image
root=Path(sys.argv[1]);p=(root/'reference.dat').read_bytes();palette=(root/'palette.rgb').read_bytes()
names={721:'Avatar_male',989:'Avatar_female',465:'Iolo',487:'Shamino',488:'Dupre',489:'Spark',462:'Sentri',490:'Jaana',454:'Julia',452:'Katrina',460:'Tseramed'}
dirs={0:'Up',16:'Down',32:'Left',48:'Right'}
assert p[:10]==b'WALK01\0\1'+struct.pack('<H',44) and len(palette)==768
offset=10
with open(sys.argv[2],'wb') as f:
 for _ in range(44):
  shape,d,rd,x,y,w,h,fp=struct.unpack_from('<HBBBBBBI',p,offset);offset+=12
  name=names[shape];direction=dirs[d]
  im=Image.open(root/'party'/name/f'{name}_{direction}_strip4.png')
  assert im.mode=='RGBA' and im.size==(256,64)
  for i in range(4):
   rgba=im.crop((64*i,0,64*(i+1),64)).tobytes()
   indices=p[offset:offset+4096];offset+=4096
   for j,index in enumerate(indices):
    pixel=rgba[4*j:4*j+4]
    assert (pixel[3]==0 if index==255 else pixel[3]==255 and pixel[:3]==palette[index*3:index*3+3]),(name,d,i,j,index,pixel)
    f.write(pixel+bytes([index]))
assert offset==len(p)
print('PASS: 44 RGBA strips, 176 frames, exact palette-index reference; no artwork changes.')
