// moonlit raked gravel. usage: garden out.raw W H mode params...
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
typedef struct{float x,y,z;}V;
static V v(float a,float b,float c){V r={a,b,c};return r;}
static V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);} static V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}
static V sub(V a,V b){return add(a,mul(b,-1));} static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static V nrm(V a){return mul(a,1/sqrtf(dot(a,a)+1e-12f));}
static unsigned hs(int a,int b,int c){unsigned h=a*374761393u+b*668265263u+c*2147483647u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static float h3(int a,int b,int c){return (hs(a,b,c)&0xffffff)/16777215.f;}
static float sm(float t){return t*t*(3-2*t);}
static float ns(V p){int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);float a=sm(p.x-i),b=sm(p.y-j),c=sm(p.z-k);
 #define L(u,w,t) ((u)+((w)-(u))*(t))
 return L(L(L(h3(i,j,k),h3(i+1,j,k),a),L(h3(i,j+1,k),h3(i+1,j+1,k),a),b),L(L(h3(i,j,k+1),h3(i+1,j,k+1),a),L(h3(i,j+1,k+1),h3(i+1,j+1,k+1),a),b),c);}
static float fbm(V p,int o){float s=0,a=.5;for(int i=0;i<o;i++){s+=a*ns(p);p=add(mul(p,2.03f),v(7.1,3.7,5.3));a*=.5f;}return s;}
#define MS 8
static int nS; static V sc[MS],sr[MS]; static float ringR[MS];           // stones: centre, radii, raked ring extent
static float cx0,cz0,cR; static int hasC;                               // crane ring centre
static float box; static int mode; static float SP=.145f;
// signed "rake coordinate": which line we are on
static float rake(float x,float z){
  if(mode==1){float r=.12f,qx=fabsf(x)-box+r,qz=fabsf(z)-box+r;float d=sqrtf(fmaxf(qx,0)*fmaxf(qx,0)+fmaxf(qz,0)*fmaxf(qz,0))+fminf(fmaxf(qx,qz),0)-r;
    return d;}
  float best=1e9,co=0;
  for(int i=0;i<nS;i++){float dx=(x-sc[i].x)/sr[i].x,dz=(z-sc[i].z)/sr[i].z;float m=sqrtf(sr[i].x*sr[i].z);float d=(sqrtf(dx*dx+dz*dz)-1)*m;if(d<ringR[i]&&d<best){best=d;co=d;}}
  if(hasC){float d=sqrtf((x-cx0)*(x-cx0)+(z-cz0)*(z-cz0));if(d<cR&&d<best){best=d;co=d;}}
  return best<1e8?co:z+.012f*sinf(x*.9f)+.01f*sinf(x*2.3f+1);
}
static float prof(float t){t=t/SP;t-=floorf(t);float s=fabsf(sinf(3.14159f*t));return powf(s,.75f);}
static float hgt(float x,float z,float amp){return amp*prof(rake(x,z));}
static float stoneD(V p,int i){V q=sub(p,sc[i]);q=v(q.x/sr[i].x,q.y/sr[i].y,q.z/sr[i].z);float m=fminf(sr[i].x,fminf(sr[i].y,sr[i].z));
  V s=add(mul(q,1.6f),v(i*9.f,i*3.f,i*5.f));float n=fbm(s,4)-.47f;float rid=fabsf(ns(mul(s,1.7f))-.5f);
  return (sqrtf(dot(q,q))-1-.62f*n+.25f*rid)*m*.55f;}
static int hitS(V o,V d,float tm,float*T,int*I){float bt=tm;int f=0;for(int i=0;i<nS;i++){float R=1.5f*fmaxf(sr[i].x,fmaxf(sr[i].y,sr[i].z));V oc=sub(o,sc[i]);float b=dot(oc,d),c=dot(oc,oc)-R*R,D=b*b-c;if(D<0)continue;float t=fmaxf(-b-sqrtf(D),0),e=fminf(-b+sqrtf(D),bt);
   for(int k=0;k<90&&t<e;k++){float s=stoneD(add(o,mul(d,t)),i);if(s<.0015f){bt=t;*T=t;*I=i;f=1;break;}t+=s;}}return f;}
static float shadow(V p,V l){float r=1;for(int i=0;i<nS;i++){V oc=sub(p,sc[i]);float R=1.5f*fmaxf(sr[i].x,fmaxf(sr[i].y,sr[i].z));float b=dot(oc,l),c=dot(oc,oc)-R*R,D=b*b-c;if(D<0||(-b+sqrtf(D))<0)continue;float t=.02f;for(int k=0;k<48;k++){float s=stoneD(add(p,mul(l,t)),i);if(s<.002f)return 0;r=fminf(r,9*s/t*1.8f);t+=fmaxf(s,.02f);if(t>8)break;}}return fmaxf(r,0);}
int main(int c,char**a){
  int W=atoi(a[2]),H=atoi(a[3]);mode=atoi(a[4]);if(mode==1)SP=.05f;float f=atof(a[5]),pcx=atof(a[6]),hy=atof(a[7]),ch=atof(a[8]);int k=9;
  V Lm=nrm(v(atof(a[k]),atof(a[k+1]),atof(a[k+2])));k+=3;
  hasC=atoi(a[k++]);cx0=atof(a[k++]);cz0=atof(a[k++]);cR=atof(a[k++]);box=atof(a[k++]);float cgl=atof(a[k++]);
  nS=atoi(a[k++]);for(int i=0;i<nS;i++){sc[i]=v(atof(a[k]),atof(a[k+1]),atof(a[k+2]));sr[i]=v(atof(a[k+3]),atof(a[k+4]),atof(a[k+5]));ringR[i]=atof(a[k+6]);k+=7;}
  float*o=calloc(W*H*4,4);int N=12;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float R=0,G=0,B=0,A=0;for(int s=0;s<N;s++){
    float jx=(s+.5f)/N,jy=((s*7)%N+.5f)/N;V ro,rd;float px=x+jx,py=y+jy;
    if(mode==1){ro=v((px-W/2.f)/f,5,(H/2.f-py)/f);rd=v(0,-1,0);}else{ro=v(0,ch,0);rd=nrm(v((px-pcx)/f,-(py-hy)/f,1));}
    float tg=rd.y<-1e-4f?-ro.y/rd.y:1e9;float ts;int si;
    if(mode==0&&hitS(ro,rd,fminf(tg,60),&ts,&si)){V p=add(ro,mul(rd,ts));float e=.004f;V n=nrm(v(stoneD(add(p,v(e,0,0)),si)-stoneD(sub(p,v(e,0,0)),si),stoneD(add(p,v(0,e,0)),si)-stoneD(sub(p,v(0,e,0)),si),stoneD(add(p,v(0,0,e)),si)-stoneD(sub(p,v(0,0,e)),si)));
      float al=.10f+.12f*fbm(mul(p,14),4);float df=fmaxf(dot(n,Lm),0);float rim=powf(1-fmaxf(-dot(n,rd),0),3);float am=.10f+.16f*fmaxf(n.y,0);float ao=fminf(1,.35f+p.y*3);
      float L=(al*(df*3.0f+am*ao)+rim*.05f*fmaxf(n.y+.3f,0))*.7f;
      float cr=0,cv=0;if(hasC){V q=sub(v(cx0,.9f,cz0),p);float d2=dot(q,q);q=nrm(q);float w=cgl*fmaxf(dot(n,q),0)/(.5f+d2)*al*3;cr=w;}
      R+=L*.62f+cr*.35f;G+=L*.74f+cr*.45f;B+=L*1.f+cr*1.f;A+=1;continue;}
    if(tg>400)continue;
    V p=add(ro,mul(rd,tg));float foot=mode==1?1/f:tg/f*(tg/ch);            // pixel footprint along z
    float fade=1/(1+powf(foot/(SP*.33f),2.4f));float amp=(mode==1?.0165f:.052f)*fade;
    float e=mode==1?.0016f:fmaxf(.004f,tg/f*.6f);
    float hx=(hgt(p.x+e,p.z,amp)-hgt(p.x-e,p.z,amp))/(2*e),hz=(hgt(p.x,p.z+e,amp)-hgt(p.x,p.z-e,amp))/(2*e);
    float g1=0,g2=0,g3=0,gf=0,wt=0;for(int o_=0;o_<3;o_++){float g=(mode==1?210.f:130.f)*(1<<o_),w=1/(1+powf((mode==1?.0012f:tg/f)*g*1.5f,3))*(o_==0?.55f:1);float ox=p.x*g+ns(v(p.x*g*.7f,o_,p.z*g*.7f))*1.3f,oz=p.z*g+ns(v(p.z*g*.7f,o_+9,p.x*g*.7f))*1.3f;int ix=floorf(ox),iz=floorf(oz);
      g1+=w*(h3(ix,iz,1+o_*3)-.5f);g2+=w*(h3(ix,iz,2+o_*3)-.5f);g3+=w*h3(ix,iz,3+o_*3);wt+=w;}
    if(wt>1e-4f){g1/=wt;g2/=wt;g3/=wt;}gf=fminf(wt,1);
    V n=nrm(v(-hx+g1*.9f*gf,1,-hz+g2*.9f*gf));
    float al=.46f*(1-.45f*gf*(1-g3)*.9f)*(.86f+.28f*fbm(v(p.x*.5f,0,p.z*.5f),3));
    float occ=.55f+.45f*(amp>1e-5f?prof(rake(p.x,p.z)):.8f)*fade+.36f*(1-fade);
    float sh=mode==0?shadow(add(p,v(0,.03f,0)),Lm):1;float ao=1;for(int i=0;i<nS;i++){float dx=(p.x-sc[i].x)/sr[i].x,dz=(p.z-sc[i].z)/sr[i].z;float d=sqrtf(dx*dx+dz*dz);ao*=1-.6f*expf(-powf(fmaxf(d-.9f,0)*3.2f,2));}
    float df=fmaxf(dot(n,Lm),0)*sh;float L=al*occ*(df*1.25f+.055f*ao);
    float cr=0,mixv=.5f;if(cgl>0){V q=mode==1?v(0,0,0):sub(v(cx0,.95f,cz0),p);
       if(mode==1){float d=fmaxf(rake(p.x,p.z),0);V dir=nrm(v(-p.x,.35f,-p.z));cr=cgl*al*occ*fmaxf(dot(n,dir),0)/(1+d*d*9);}
       else{float d2=dot(q,q);q=nrm(q);cr=cgl*al*occ*fmaxf(dot(n,q),0)/(.35f+d2);}
       mixv=fminf(fmaxf(.5f+(p.x-cx0)*(mode==1?.7f:.55f)+(mode==1?p.z*.5f:0),0),1);}
    float mo=1;if(mode==0){float u=(px/W-.82f)/.42f;mo=.05f+.95f*expf(-u*u);L*=mo;L*=.75f+.25f*fminf(1,(py-hy)/(H-hy)*2);}
    float hz_=mode==1?0:1-expf(-tg*.030f);
    R+=(L*.70f+cr*(.02f+.66f*mixv))*(1-hz_)+hz_*.018f*mo;G+=(L*.80f+cr*(.55f-.22f*mixv))*(1-hz_)+hz_*.030f*mo;B+=(L*1.f+cr*1.05f)*(1-hz_)+hz_*.062f*mo;A+=1;}
    float*q=o+4*(y*W+x);q[0]=B/N;q[1]=G/N;q[2]=R/N;q[3]=A/N;}
  FILE*F=fopen(a[1],"wb");fwrite(o,4,W*H*4,F);fclose(F);return 0;}
