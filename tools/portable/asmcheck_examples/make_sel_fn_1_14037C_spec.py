#!/usr/bin/env python3
"""Writes the asmcheck spec of PAL main_rel fn_1_14037C (run_examples.py "spec_script"): the label tables the function copies are given the
PAL retail texts and the float constants the USA ones, both read from orig/ and config/ at run time.

  python3 make_sel_fn_1_14037C_spec.py OUT.json [--root DIR] [--build-root DIR] [--orig-root DIR]
"""
import argparse,json,os,struct,sys
sys.dont_write_bytecode=True
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),os.pardir))
import asmcheck_rel as R, asmcheck_ppc as P
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument("out")
ap.add_argument("--root",default=".")
ap.add_argument("--build-root")
ap.add_argument("--orig-root")
A=ap.parse_args()
def get(v):
    r=R.Retail(A.root,v,A.build_root,A.orig_root); return r,P.Mem(r)
p=get('GFZP01'); u=get('GFZE01')
def addr(x,n): return x[0].resolve('main_rel',n)[0]
def word(x,n,o=0): return x[1].rd(addr(x,n)+o,4)
def cbytes(x,a):
    s=x[1].cstr(a); return '"'+''.join('\\x%02x""' % b for b in s)+'"'
pre=[]
for n in ['85F0','85F8','861C','863C','8818','88A8','8A4C','8B2C','8B30','8B6C','9158','915C','9160','9164','9168','916C']:
    v=struct.unpack('>f',struct.pack('>I',word(u,'lbl_1_rodata_'+n)))[0]
    pre.append('const f32 lbl_1_rodata_%s = %s;'%(n,float(v).hex()))
for n in ['9150','9154']:
    pre.append('u32 lbl_1_rodata_%s = %#xU;'%(n,word(u,'lbl_1_rodata_'+n)))
for n,cnt in (('8F40',54),('9018',54),('90F0',24)):
    a=addr(p,'lbl_1_rodata_'+n)
    strs=[cbytes(p,p[1].rd(a+4*i,4)) for i in range(cnt)]
    pre.append('const char *fzgx_t%s[%d] __asm__("lbl_1_rodata_%s") = {%s};'%(n,cnt,n,', '.join(strs)))
pre.append('u32 fzgx_t26F8[22] __asm__("lbl_1_rodata_26F8") = {%s};'%', '.join('%#xU'%word(u,'lbl_1_rodata_26F8',4*i) for i in range(22)))
pre.append('char fzgx_s41DE4[4] __asm__("lbl_1_data_41DE4") = "%s";')
pre.append('char fzgx_s40F58[4] __asm__("lbl_1_data_40F58");')
F=lambda off,kind,host: dict(off=off,kind=kind,host=host)
st={k:F(o,'s16','$.'+k) for k,o in [('unk_0',0),('unk_4',4),('unk_8',8),('unk_92',0x92),('unk_12C',0x12c),('unk_12E',0x12e),('unk_130',0x130),('unk_132',0x132),('unk_134',0x134),('unk_136',0x136),('unk_138',0x138),('unk_13A',0x13a),('unk_13C',0x13c),('unk_146',0x146),('unk_148',0x148)]}
st['unk_140']=F(0x140,'u32','$.unk_140')
m='main_rel'
byval4=[{"off":i,"kind":"u8"} for i in range(4)]
pkt=[{"off":0,"kind":"u32"}]+[{"off":o,"kind":"f32"} for o in (4,8,12,16,20,44)]+[{"off":48,"kind":"u32"}]+[{"off":56+i,"kind":"u8"} for i in range(4)]
spec={
 "notes":"PAL main_rel fn_1_14037C (the settings panel, twin of USA fn_1_13FB8C; host: fn_1_13FB8C of sel_static_disp.c). The label tables are defined with the PAL retail strings (the host's own tables hold the USA cells: a data matter, not this function); constants are the USA retail values the host links.",
 "host_prelude":"\n".join(pre),
 "function":{"host":"fn_1_13FB8C","args":[{"kind":"u32","value":320},{"kind":"u32","value":100},{"kind":"s16","value":200},{"kind":"s16","value":80},{"kind":"s32","value":"$a4"},{"kind":"f32","value":0.25}],"ret":"void"},
 "inputs":{"lang":[0,1,2,3,4,5],"a4":[0,1],"t":[0,1],"m":[2,3,4],"cur":[0,8],"ch":[0,3],"fl":[0,0x80000022]},
 "objects":{
  "lbl_1_bss_8B3A0":{"module":m,"size":0x14c,"define":False,"c_decl":"Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;","fields":st},
  "lbl_801A66B4":{"module":"main","size":4,"define":True,"fields":{"v":F(0,"u32","$")}},
  "lbl_801A66A8":{"module":"main","size":4,"define":True,"fields":{"v":F(0,"u32","$")}}},
 "seeds":[{"object":"lbl_801A66B4","field":"v","value":"$lang"},{"object":"lbl_801A66A8","field":"v","value":137},
   {"object":"lbl_1_bss_8B3A0","field":"unk_0","value":0},{"object":"lbl_1_bss_8B3A0","field":"unk_4","value":"$m"},{"object":"lbl_1_bss_8B3A0","field":"unk_8","value":"$ch"},
   {"object":"lbl_1_bss_8B3A0","field":"unk_92","value":"$cur"},{"object":"lbl_1_bss_8B3A0","field":"unk_140","value":"$fl"},{"object":"lbl_1_bss_8B3A0","field":"unk_146","value":30},{"object":"lbl_1_bss_8B3A0","field":"unk_148","value":40}]
   +[{"object":"lbl_1_bss_8B3A0","field":k,"value":"$t"} for k in ('unk_12C','unk_12E','unk_130','unk_132','unk_134','unk_136','unk_138','unk_13A')]
   +[{"object":"lbl_1_bss_8B3A0","field":"unk_13C","value":7}],
 "compare":["lbl_1_bss_8B3A0"],
 "callees":{
  "fn_1_49410":{"module":m,"args":[]},"fn_1_495FC":{"module":m,"args":[]},
  "fn_1_495B0":{"module":m,"args":["u32"]},"fn_1_4965C":{"module":m,"args":["u8"]},"fn_1_4955C":{"module":m,"args":["f32","f32"]},
  "fn_1_495A0":{"module":m,"args":["f32"]},"fn_1_4954C":{"module":m,"args":["f32"]},"fn_1_49590":{"module":m,"args":["f32"]},
  "fn_1_49514":{"module":m,"args":[{"kind":"pkt","byval":True,"fields":byval4}],"proto":"void fn_1_49514(FontColorRGBA color)"},
  "fn_1_4F734":{"module":m,"args":[{"kind":"pkt","fields":pkt}],"ret":"s32","returns":0,"proto":"int fn_1_4F734(FontDrawPacket* packet)"},
  "fn_1_496FC":{"module":m,"args":["f32","f32"]},"fn_1_495C8":{"module":m,"args":["s32"]},"fn_1_4953C":{"module":m,"args":["u16"]},
  "fn_1_4DCB8":{"module":m,"args":["u32"],"ret":"u32","returns":3},
  "fn_1_4AE0C":{"module":m,"args":["fmt"],"proto":"void fn_1_4AE0C(const char *format, ...)"},
  "fn_1_4CF3C":{"module":m,"args":["fmt","f32"],"proto":"void fn_1_4CF3C(const char *format, f32 x, ...)"},
  "lbl_8006D188":{"module":"main","args":["u32"],"ret":"f32","returns":0.5}
 }}
json.dump(spec,open(A.out,'w'),indent=1)
