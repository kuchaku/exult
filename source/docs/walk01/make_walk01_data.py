"""Compile the user's existing V3 strips to indexed pixels, using the exact source indices.
Usage: python make_walk01_data.py "Walking only.zip" Aligned_Walking_V3_By_Character.zip walk01.dat
No invented pixels, no quantization. Pillow required.
"""
import io,sys,struct,zipfile
from PIL import Image
def load(z,n): return Image.open(io.BytesIO(z.read(n)))
def box(im): return im.getchannel("A").getbbox()
def hash_frame(im):
    h=2166136261
    for v in im.tobytes():
        h=((h^v)*16777619)&0xffffffff
    return h
def equal(a,b):
    return all(p==q or p[3]==q[3]==0 for p,q in zip(a.getdata(),b.getdata()))
def transfer(src,dst,flip):
    sr=src.convert('RGBA'); sb=box(sr); db=box(dst)
    if flip:
        src=src.transpose(Image.Transpose.FLIP_LEFT_RIGHT);sr=src.convert('RGBA');sb=box(sr)
    assert sb[2]-sb[0]==db[2]-db[0] and sb[3]-sb[1]==db[3]-db[1]
    assert equal(sr.crop(sb),dst.crop(db)),(sb,db)
    arr=Image.new('P',(64,64),255);arr.paste(src.crop(sb),(db[0],db[1]));return arr.tobytes()
with zipfile.ZipFile(sys.argv[1]) as oz,zipfile.ZipFile(sys.argv[2]) as vz,open(sys.argv[3],'wb') as f:
    originals=[n for n in oz.namelist() if n.rsplit('/',1)[-1][:3].isdigit()]
    assert len(originals)==11
    f.write(b'WALK01\0\1')
    f.write(struct.pack('<H',44))
    for n in sorted(originals):
        name=n.rsplit('/',1)[-1][4:].split('_shape')[0];shape=int(n.split('_shape')[1].split('.')[0])
        img=load(oz,n);assert img.mode=='P' and img.info['transparency']==255
        for direction,row,dirnum,flip in [('Up',0,0,False),('Down',1,16,False),('Right',3,48,False),('Left',3,32,True)]:
            reference=img.crop((64,row*64,128,row*64+64));refbox=box(reference.convert('RGBA'));print(name,direction,refbox)
            # Verify live game source against tight indexed pixels before enabling.
            # The left strip is a horizontal mirror of native east, as requested.
            h=hash_frame(reference.crop(refbox))
            f.write(struct.pack('<HBBBBBBI',shape,dirnum,48 if flip else dirnum,refbox[0],refbox[1],refbox[2]-refbox[0],refbox[3]-refbox[1],h))
            strip=load(vz,f'{name}/{name}_{direction}_strip4.png').convert('RGBA')
            assert strip.size==(256,64)
            for i,c in enumerate([1,0,2,0]):
                src=img.crop((c*64,row*64,c*64+64,row*64+64))
                dst=strip.crop((i*64,0,(i+1)*64,64))
                f.write(transfer(src,dst,flip))
