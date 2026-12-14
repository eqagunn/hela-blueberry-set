# Convert the three test worlds' ActiveDataLayers names to mock FName values.
import sys,struct
target=b'DataLayer_022C618B4CB01C500B8E609E97B3ADAE'
ids={target:777}
assert len(sys.argv)==4
for file in sys.argv[1:]:
 d=open(file,'rb').read()
 tag=b'ActiveDataLayers\0'
 assert d.count(tag)==1
 p=d.index(tag)+len(tag)
 for s in (b'ArrayProperty\0',b'NameProperty\0'):
  assert d[p+4:p+4+len(s)]==s
  p+=8+len(s)
 size,flag,count=struct.unpack_from('<IBI',d,p)
 assert flag==0 and 0<count<512
 p+=9; end=p+size-4
 sys.stdout.buffer.write(struct.pack('<I',count))
 for i in range(count):
  n=struct.unpack_from('<I',d,p)[0]
  assert n>1 and d[p+3+n]==0
  name=d[p+4:p+3+n];p+=4+n
  sys.stdout.buffer.write(struct.pack('<Q',ids.setdefault(name,len(ids)+1000)))
 assert p==end
