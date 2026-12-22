# Renders the moonlit gravel garden pictures. From this folder: gcc -O3 -ffast-math -o garden garden.c -lm && python3 garden.py
import subprocess,numpy as np,cv2,sys
R=__file__.rsplit('/tools/',1)[0]+'/'
crane=cv2.imread(R+'assets/images/crane.webp',-1); noc=cv2.imread(R+'nocturne.jpg')
def render(W,H,*a):
    subprocess.run(['./garden','g.raw',str(W),str(H),*map(str,a)],check=True)
    return np.fromfile('g.raw',np.float32).reshape(H,W,4)
def tone(x): return np.clip(1-np.exp(-x*2.1),0,1)**(1/2.05)*255
def scene(name,W,H,hy,f,pcx,cp,stones,sky,cw,q=84,ch=1.6,light=(.34,.2,.92),glow=2.6,ringR=2.6,lift=26):
    cx,cy=cp if cp else (0,0); z=ch*f/(cy-hy) if cp else 0; x=(cx-pcx)/f*z if cp else 0
    st=[]
    for px,py,rx,ry,rz,rr in stones:
        zz=ch*f/(py-hy); st+=[(px-pcx)/f*zz,ry*.42,zz,rx,ry,rz,rr]
    g=render(W,H,0,f,pcx,hy,ch,*light,int(bool(cp)),x,z,ringR,0,glow if cp else 0,len(stones),*st)
    gr=tone(g[...,:3]); a=g[...,3:]
    # sky from the original lake scene, horizon at row 628
    sx,sw=sky; s=noc[:628,sx:sx+sw]; sc=W/sw; s=cv2.resize(s,(W,int(628*sc)),interpolation=cv2.INTER_CUBIC)
    bg=np.zeros((H,W,3),np.float32); hh=s.shape[0]
    if hh>=hy: bg[:hy]=s[hh-hy:]
    else:
        bg[hy-hh:hy]=s; top=s[:6].mean(0); 
        for i in range(hy-hh): bg[i]=top*(i/(hy-hh))
    out=bg*(1-a)+gr*a
    # mist where garden meets hills
    y=np.arange(H)[:,None,None]; mist=np.exp(-((y-hy)/(H*.022))**2); glowc=cv2.GaussianBlur(np.repeat(bg[hy-12:hy-8].mean(0,keepdims=True),40,0).astype(np.float32),(0,0),40)[20][None]
    hasst=0
    out=out*(1-.62*mist*(1-0*a))+(glowc*1.15+4)*.62*mist
    if cp:
        k=cv2.resize(crane,(cw,int(cw*crane.shape[0]/crane.shape[1])),interpolation=cv2.INTER_AREA).astype(np.float32)
        kh=k.shape[0]; ox=int(cx-cw*.541); oy=int(cy-kh-lift)
        # contact shadow
        sh=np.zeros((H,W),np.float32); cv2.ellipse(sh,(cx,cy+2),(int(cw*.20),int(cw*.035)),0,0,360,1,-1,cv2.LINE_AA); sh=cv2.GaussianBlur(sh,(0,0),cw*.03)
        out*=1-.72*sh[...,None]
        x0,x1=max(ox,0),min(ox+cw,W); al=k[:,x0-ox:x1-ox,3:]/255
        halo=np.zeros((H,W,3),np.float32); halo[oy:oy+kh,x0:x1]=k[:,x0-ox:x1-ox,:3]*al; hs=cv2.resize(halo,(W//4,H//4),interpolation=cv2.INTER_AREA); hs=cv2.resize(cv2.GaussianBlur(hs,(0,0),cw*.022),(W,H))
        out+=hs*.16
        out[oy:oy+kh,x0:x1]=out[oy:oy+kh,x0:x1]*(1-al)+k[:,x0-ox:x1-ox,:3]*al
    out+=np.random.default_rng(1).normal(0,1.1,(H,W,1))
    out=np.clip(out,0,255).astype(np.uint8); cv2.imwrite(name+'.png',out); cv2.imwrite(name+'.webp',out,[cv2.IMWRITE_WEBP_QUALITY,q]); return out
def topdown(name,W,box,sheetpx,q=80):
    f=sheetpx/2/box
    g=render(W,W,1,f,0,0,5,.55,.42,-.55,0,0,0,0,box,1.5,0); im=tone(g[...,:3]*.5)
    s=cv2.resize(cv2.imread(R+'assets/images/sheet.webp'),(sheetpx,sheetpx),interpolation=cv2.INTER_AREA).astype(np.float32); o=(W-sheetpx)//2
    sh=np.zeros((W,W),np.float32); d=int(sheetpx*.022); sh[o+d:o+d+sheetpx,o-d:o-d+sheetpx]=1; sh=cv2.GaussianBlur(sh,(0,0),sheetpx*.018); im*=1-.8*sh[...,None]
    im[o:o+sheetpx,o:o+sheetpx]=s
    y,x=np.mgrid[0:W,0:W]; u=((abs(x-W/2)/(W/2))**3.2+(abs(y-W/2)/(W/2))**3.2)**(1/3.2); m=np.clip((.99-u)/.40,0,1); m=m*m*(3-2*m)
    im=np.dstack([im,m*255]); im=np.clip(im,0,255).astype(np.uint8); cv2.imwrite(name+'.png',im); cv2.imwrite(name+'.webp',im,[cv2.IMWRITE_WEBP_QUALITY,q])
if __name__=='__main__':
    scene('hero-wide',2400,1350,760,1050,1200,(1700,1085),[(985,890,.6,.66,.5,.95),(1105,925,.36,.24,.3,.62),(2300,930,.5,.4,.45,.85)],(0,1942),1040,q=76,ringR=2.2,glow=4.2)
    scene('hero-tall',1200,2100,1060,900,600,(638,1390),[(210,1190,.42,.5,.36,.7),(330,1215,.24,.16,.2,.45),(1090,1200,.36,.28,.3,.6)],(1200,560),890,q=74,ringR=1.9,glow=4.2)
    scene('garden-close',2400,1300,700,1050,1200,None,[(1770,880,.50,1.0,.46,1.15),(1935,915,.55,.42,.42,.95),(1610,950,.36,.2,.3,.75)],(0,1942),0,q=76,light=(.62,.21,.75))
    topdown('sheet-garden',1500,1.0,860)
