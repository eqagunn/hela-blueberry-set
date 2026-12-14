"""Generate one Win32 VERSIONINFO resource, then set its data RVA and PE checksum."""
import sys,struct,pathlib
def pack(fmt,*args):return struct.pack('<'+fmt,*args)
def wide(text):return (text+'\0').encode('utf-16le')
def pad(data):return data+b'\0'*(-len(data)%4)
def block(key,value=b'',children=(),text=True):
    data=pad(pack('HHH',0,len(value)//(2 if text else 1),int(text))+wide(key))+value
    for child in children:data=pad(data)+child
    return pack('H',len(data))+data[2:]
def generate():
    fields={'CompanyName':'eqagunn','FileDescription':'Hela - Blueberry Set','FileVersion':'1.0.0',
        'InternalName':'HelaBlueberrySet','OriginalFilename':'HelaBlueberrySet.asi',
        'ProductName':'Hela - Blueberry Set','ProductVersion':'1.0.0','LegalCopyright':'Copyright (c) 2026 eqagunn'}
    strings=block('040904B0',children=[block(k,wide(v)) for k,v in fields.items()])
    trans=block('Translation',pack('HH',0x409,1200),text=False)
    fixed=pack('13I',0xfeef04bd,65536,65536,0,65536,0,63,0,0x40004,2,0,0,0)
    value=block('VS_VERSION_INFO',fixed,[block('StringFileInfo',children=[strings]),block('VarFileInfo',children=[trans])],False)
    def directory(key,target):return pack('IIHHHHII',0,0,0,0,0,1,key,target)
    return directory(16,0x80000018)+directory(1,0x80000030)+directory(1033,72)+pack('4I',88,len(value),0,0)+value
if len(sys.argv)==1:pathlib.Path('version.bin').write_bytes(generate())
else:
    f=pathlib.Path(sys.argv[1]);b=bytearray(f.read_bytes())
    def read(o):return struct.unpack_from('<I',b,o)[0]
    pe=read(60);cs=pe+88
    for i in range(struct.unpack_from('<H',b,pe+6)[0]):
        o=pe+24+struct.unpack_from('<H',b,pe+20)[0]+40*i
        if b[o:o+5]==b'.rsrc':
            start=read(o+20);rva=read(o+12)
            assert read(pe+152)==rva and read(start+72)==88
            struct.pack_into('<I',b,start+72,rva+88)
            break
    else:raise ValueError('Missing resource')
    struct.pack_into('<I',b,cs,0)
    total=sum(x[0] for x in struct.iter_unpack('<H',b+b'\0'*(len(b)%2)))
    while total>>16:total=(total&65535)+(total>>16)
    struct.pack_into('<I',b,cs,total+len(b));f.write_bytes(b)
