"""Generate read-only signature bytes, masks and default INI from their source files."""
from pathlib import Path
lines=[s.split() for s in Path('signatures.txt').read_text().splitlines() if s.strip()]
names=[s[0] for s in lines]
assert len(names)==len(set(names))
with open('build/generated.h','w') as c:
    def emit(s):print(s,file=c)
    emit('enum Symbol { '+', '.join(names)+', SymbolCount };')
    emit('static const char defaults[] = {'+','.join(map(str,Path('HelaBlueberrySet.ini').read_bytes()))+',0};')
    for key,*tokens in lines:
        assert all(t=='??' or len(t)==2 and 0<=int(t,16)<=255 for t in tokens)
        emit('static const u8 bytes'+key+'[] = {'+','.join('0' if t=='??' else '0x'+t for t in tokens)+'};')
        emit('static const u8 check'+key+'[] = {'+','.join('0' if t=='??' else '1' for t in tokens)+'};')
    emit('static __attribute__((noipa)) void pattern(Pattern *p,const u8 *bytes,const u8 *mask,const char *label,u32 length,u32 anchor){*p=Pattern{bytes,mask,label,length,anchor,0,0};}')
    emit('static void initPatterns(Pattern *p){')
    for key,*tokens in lines:
        anchor=next(i for i in range(len(tokens)-7) if '??' not in tokens[i:i+8])
        emit(f'pattern(p+{key},bytes{key},check{key},"{key}",{len(tokens)},{anchor});')
    emit('}')
with open('build/symbols.s','w') as f:
    for i,name in enumerate(names):print(f'.equ addr{name}, {104+8*i}',file=f)
