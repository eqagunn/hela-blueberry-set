from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
root=Path('dist')
root.mkdir(exist_ok=True)
name='HelaBlueberrySet_v1.0.0'
shared=['HelaBlueberrySet.ini','readme-release.htm','LICENSE']
for suffix,files in [('', ['HelaBlueberrySet.asi']),('_Source',['readme.md','generate.py','scanner.hpp','signatures.txt','plugin.cpp','hooks.S','build.sh','kernel.def','version.py','test.c','lists.py','check.sh','package.py','BUILD.md'])]:
    path=root/(name+suffix+'.zip')
    with ZipFile(path,'w') as archive:
        for f in files+shared:
            item=ZipInfo('readme.htm' if not suffix and f=='readme-release.htm' else f,(2026,12,14,0,0,0))
            item.external_attr=(0o100755 if f.endswith('.sh') else 0o100644)<<16
            archive.writestr(item,Path(f).read_bytes(),compress_type=ZIP_DEFLATED,compresslevel=9)
