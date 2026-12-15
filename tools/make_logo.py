import numpy as np
from PIL import Image, ImageDraw, ImageFont
F="/tmp/xptsrc/third_party/fonts/"
TEAL=(24,214,196); VIO=(150,96,250)
def grad_img(w,h,c0,c1,diag=True):
    yy,xx=np.mgrid[0:h,0:w].astype(np.float32); t=((xx/w)+(yy/h))/2 if diag else xx/w
    a=np.array(c0,np.float32)[None,None,:]*(1-t[...,None])+np.array(c1,np.float32)[None,None,:]*t[...,None]
    return Image.fromarray(np.clip(a,0,255).astype(np.uint8)).convert("RGBA")
def mark_mask(S,ss=4):
    """tablet outline with a runway in perspective inside it: edges converge, centreline dashes shrink with distance"""
    W=S*ss; m=Image.new("L",(W,W),0); d=ImageDraw.Draw(m)
    d.rounded_rectangle([W*0.08,W*0.08,W*0.92,W*0.92],radius=W*0.2,outline=255,width=int(W*0.075))
    L=[(0.30,0.80),(0.455,0.27)]; R=[(0.70,0.80),(0.545,0.27)]
    for p in (L,R): d.line([(p[0][0]*W,p[0][1]*W),(p[1][0]*W,p[1][1]*W)],fill=255,width=int(W*0.055))
    for cy,hw,hh in [(0.70,0.026,0.055),(0.54,0.019,0.040),(0.41,0.013,0.028)]:
        d.rounded_rectangle([(0.5-hw)*W,(cy-hh)*W,(0.5+hw)*W,(cy+hh)*W],radius=hw*W,fill=255)
    return m.resize((S,S),Image.LANCZOS)
def mark(S,fill="grad"):
    m=mark_mask(S); g=grad_img(S,S,TEAL,VIO) if fill=="grad" else Image.new("RGBA",(S,S),(255,255,255,255))
    g.putalpha(m); return g
def tfont(name,cap):
    f=ImageFont.truetype(F+name,1000); b=f.getbbox("H"); return ImageFont.truetype(F+name,int(1000*cap/(b[3]-b[1])))
def txt(s,name,cap,fill):
    f=tfont(name,cap); b=f.getbbox(s); im=Image.new("L",(b[2]-b[0]+8,b[3]-b[1]+8),0)
    ImageDraw.Draw(im).text((4-b[0],4-b[1]),s,font=f,fill=255); im=im.crop(im.getbbox()); out=Image.new("RGBA",im.size,fill if isinstance(fill,tuple) else (255,255,255,255)); out.putalpha(im); return out,im
H=448; mk=mark(H,"white")
efb,_=txt("EFB","IBMPlexSans-Bold.ttf",int(H*0.62),(255,255,255,255))
xp_m=txt("XP","IBMPlexSans-Regular.ttf",int(H*0.62),(255,255,255,255))[1]
xp=grad_img(xp_m.width,xp_m.height,TEAL,VIO,diag=False); xp.putalpha(xp_m)
gap=int(H*0.14); Wd=mk.width+gap+efb.width+int(H*0.10)+xp.width
wm=Image.new("RGBA",(Wd,H),(0,0,0,0)); wm.alpha_composite(mk,(0,0))
x=mk.width+gap; wm.alpha_composite(efb,(x,(H-efb.height)//2)); x+=efb.width+int(H*0.10); wm.alpha_composite(xp,(x,(H-xp.height)//2))
wm.save("wm.png"); bg=Image.new("RGBA",(Wd+160,H+160),(14,34,64,255)); bg.alpha_composite(wm,(80,80)); bg.resize((bg.width//2,bg.height//2),Image.LANCZOS).save("wm_on_navy.png")
S=1024; ic=Image.new("RGBA",(S,S),(10,22,46,255)); gm=mark(int(S*0.66)); ic.alpha_composite(gm,((S-gm.width)//2,(S-gm.height)//2))
mk2=Image.new("L",(S,S),0); ImageDraw.Draw(mk2).rounded_rectangle([0,0,S-1,S-1],radius=int(S*0.225),fill=255); ic.putalpha(mk2); ic.save("icon.png"); print(wm.size)
