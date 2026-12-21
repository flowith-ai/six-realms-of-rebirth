void whale(float s,float side,float h,float r){
 Station a(s);V p=a(side,h);V z=unit(a.z*.52+a.x*(side>0?.86f:-.86f)),x=cross(Y,z);
 group(p,r*6,850);
 auto point=[&](float q,float v){
  float w=powf(max(.001f,sinf(q*TAU/2)),.67f)*(1.4f-q);
  return p+z*((q-.44f)*r*5.64f)+x*(r*cosf(v)*w)+Y*(r*(sinf(v)*w*.893f+.47f*cosf(q*6)));
 };
 for(int i=0;i<42;i++){
  float q=i/42.f,v=TAU*q;
  grid(33,1,col(sinf(v)<-.414?0x8b9d9e:0x294557,Scale),[&](float u,float l){return point(u,v+l*TAU/42);});
 }
 for(float k:{-1.f,1.f}){
  V eye=point(.173,k>0?-.08f:3.22f);
  bead(eye,x*(r*.042),Y*(r*.053),z*(r*.073),0x0e181d,10);
  grid(13,7,0x324c56,[&](float u,float v){return point(.32,k>0?-.34:3.48)+x*(k*u*1.38*r)+Y*(r*(-.56f*u-.082f*sinf(v*3.14f)))+z*(r*(1.24f*u*u+v*.73f*(1-u*u)));});
  grid(14,7,0x283d4d,[&](float u,float v){return point(.96,0)+x*(k*r*1.44*u)+Y*(r*.22f*u*u)+z*(r*(1.16f*u*u+v*.79f*(1-u*u)));});
 }
 tri(point(.5,1.57),point(.71,1.57),point(.7,1.57)+Y*(r*.69),0x284051);
}
void animal(){
 for(int j=0;j<127;j++){
  float s=ran(2140,3120);Station a(s);float d=sign()*ran(31,204);
  V b=a(d,-136);group(b,200,1200);spire(b,ran(8,min(abs(d)*.48f,31.f)),ran(54,132),12,0x395251,.37);
 }
 // High-detail whales are added in livingWater().
 Station kraken(2635);group(kraken(0,-42),330,910);
 reuse("leviathan",kraken(-32,-40),kraken.x*.271f,kraken.z*.32f,Y*.269f);
 for(int j=0;j<64;j++){
  float s=ran(2150,3100);Station a(s);V b=a(sign()*ran(11,68),min(-6.f,a.h+ran(-22,14)));group(b,119,570);
  float theta=ran(-2.65,2.65);V z=a.z*cosf(theta)+a.x*sinf(theta),x=cross(Y,z);
  float per=ran(.23,.92);
  for(int k=0;k<360;k++){
   float t=ran(-55,55),l=ran(.55,1.46)*per;
   V p=b+z*t+x*(ran(-9,9)+sinf(t*.071f+j)*7)+Y*(sinf(t*.106f)*5+ran(-4,4));
   V r=unit(cross(Y,p));float ss=atan2f(p.z,-p.x)*RAD;if(ss<0)ss+=LAP;
   if(abs((RAD-hypotf(p.x,p.z))-lane(ss).y)<3.3&&abs(p.y-lane(ss).z)<3.4)continue;
   U m=col(k%3?0x2a414e:0x7da0a2,Scale);
   auto ringAt=[&](float t,float a){
    float w=.247f*powf(max(0.f,sinf(t*TAU*.5f)),.65f)*(1.38f-t)+.021f;
    return p+z*(l*(.84f-1.69f*t))+x*(.46f*l*w*cosf(a)+.084f*l*t*t)+Y*(l*w*sinf(a));
   };
   U offset=vs.size();grid(6,6,m,[&](float u,float v){return ringAt(v,u*TAU);});
   V tail=ringAt(1,0);
   for(int o:{-1,1}){
    tri(tail,p-z*(l*1.27f)+Y*(l*.303*o),p-z*(l*1.06)+x*(.09*l),m);
    tri(ringAt(.28,1.57f*o),ringAt(.6,1.57f*o),p-z*.31*l+Y*(.324f*l*o),m);
   }
   for(U ii=offset;ii<vs.size();++ii){
     float weight=::ss(.19*l,1.12*l,-dot(vs[ii].p-p,z));
     vs[ii].coord={x.x*weight*l,x.z*weight*l,p.z*.31f+p.x*.21f};
   }
  }
 }
}
void hungry(V p,float h,V dir){
 V x=cross(Y,dir);
 V shoulder=p+Y*h*.58+dir*h*.17;
 V head=p+Y*h*.84+dir*h*.32;
 trunk(p,shoulder,h*.175,h*.092,0x372621,7);
 bead(p+Y*h*.32+dir*h*.155,x*h*.21,Y*h*.213,dir*h*.22,0x402f27);
 trunk(shoulder,head,h*.047,h*.023,0x694c37,6);
 bead(head,x*h*.080,Y*h*.106,dir*h*.113,0x3c2924);
 for(float k:{-1.f,1.f}){
  V elbow=shoulder+x*(k*h*.19)+Y*(ran(-.18,.06)*h)+dir*(h*.149);
  V hand=elbow+dir*(h*ran(.18,.36))+Y*(ran(.01,.34)*h);
  trunk(shoulder,elbow,h*.055,h*.034,0x3b2823,5);
  trunk(elbow,hand,h*.036,h*.019,0x60432e,5);
  for(int n=0;n<3;n++)beam(hand,hand+dir*h*.077+x*h*((n-1)*.024),h*.009,0x352527);
 }
}
void hunger(){
 for(int j=0;j<84;j++){
  float s=ran(3100,4150);Station a(s);int k=sign();float d=ran(20,185)*k;
  V o=a(d,0);
  group(o,140,1000);float w=min(abs(d)*.37f,28.f);
  spire(o-Y*48,w,ran(48,78),9,0x46302a,.58);
  if(j%4==0){trunk(o-Y*1,o+Y*14,w*.76,w*.72,shale);temple(o+Y*12,a.x,w*.52,ran(2,5),1);}
 }
 for(int j=0;j<96;j++){
  float s=ran(3160,4140);Station a(s);int side=sign();V p=a(side*ran(15,128),-.64);group(p,97,870);
  float scale=ran(1.7,6);
  if(j%6==0){scale=ran(14,37);p=a(side*ran(40,97),-1);}
  Dressing backRow;
  for(int k=0;k<((j%6==0)?1:19);k++)hungry(p+a.x*(side*ran(1,22))+a.z*ran(-18,18),scale*ran(.64,1.45),unit(a.x*(-side)+a.z*ran(-.86,.85)));
  backRow.omit(fabs(dot(p-a(),a.x))<45);
 }
 for(int j=0;j<690;j++){
  float s=ran(3120,4460);Station a(s);
  float d=sign()*ran(5.58,180),h=min(abs(d),ran(3,24));
  V p=a(d,-1);group(p,68,850);
  if(j%3==0)spire(p-Y*11,h*.46,h+8,8,0x342223,.27);
  for(int k=0;k<5;k++){
   V b=p+a.z*ran(-h,h)+a.x*ran(-.25*h,.25*h);
   float ht=h*ran(.25,1.3);
   Dressing fireDetail;
   grid(6,5,col(0xff7b20,Flame),[&](float u,float v){float r=.17f*ht*(1-v)*ran(.72,1.32);return b+V{cosf(u*TAU)*r+v*v*ht*.41f,v*ht,sinf(u*TAU)*r};});
   fireDetail.omit((k>1&&j%3!=0)||abs(d)<24|| (abs(d)<39&&j%3!=0));
  }
 }
 for(int s=3226;s<4145;s+=37){
  Station a(s);group(a(),75,880);
  for(int i:{-1,1}){
   float v=i*ran(6.47,23),h=ran(11,34);
   V p=a(v),top=a(v+ran(-3.7,3.7),h);
   trunk(p-Y*3,top,ran(.32,.89),.16,0x261e1c,8);
   for(int j=0;j<8;j++){
    V b=mixv(p,top,ran(.45,.92));V t=b+a.z*ran(-6,7)+a.x*ran(-4,4)+Y*ran(1.2,7.1);
    trunk(b,t,.18,.04,0x2f2119,5);
    trunk(t,t+V{ran(-3,3),ran(1.1,4),ran(-3,3)},.052,.012,dark,4);
   }
   if(s%4==0)cloth(top,a.x,3.5,12);
  }
 }
}
void abyss(){
 for(int k=0;k<145;k++){
  float s=ran(4100,5016);Station a(s);
  int side=sign();float d=side*ran(35,161),rad=min(abs(d)*.49f,ran(15,57)),h=ran(91,270);
  if(s>4490&&s<4920){d=side*(max(106.f,abs(d))+66.f);h*=.76;rad*=.65;}
  V q=a(d,-51);group(q,380);
  spire(q,rad,h,11,0x3a3232,.72);
  for(int j=0;j<6;j++){
   V b=q+Y*((j+1)*h*.132);
   const float R=rad*(1.062f+.051f*cosf(j*3.45+k));
   const bool near=abs(d)<65;
   if(near){
     // The cuffs of the prison towers have a rolled lip, rivets and narrow bronze fillets.
     grid(64,9,0x5b41392d,[&](float u,float v){
       float profile[]={.855,.98,1.022,1.034,1.018,1.016,1.032,1.043,1.03,.849};
       auto ax=a.x*cosf(TAU*u)+a.z*sinf(TAU*u);
       return b+ax*(R*profile[int(roundf(v*9))])+Y*((v-.5f)*3.2f);
     });
     for(float h:{-.93f,.76f,1.09f})ring(b+Y*h,a.x,a.z,1.029f*R,h<0?.174:.095,h<.99?IRON:bronze,56,6);
     for(int n=0;n<24;n++){
        float theta=TAU*n/24;V l=a.x*cosf(theta)+a.z*sinf(theta);
        bead(b+l*(1.013f*R)-Y*.091f,l*.211,Y*.246,cross(l,Y)*.239,bronze,6);
     }
   }else{
     trunk(b-Y*1.33,b+Y*1.04,rad*1.096f,rad*1.062f,0x5b41392d,26);
     ring(b-Y*.953,a.x,a.z,rad*1.08,.312,IRON,32,6);
   }
   for(int l=0;l<3;l++){
     V q1=b-a.x*(rad*1.055*side)+a.z*(rad*(l-1)*.265)+Y*3;
     float ht=1.82f+.86f*sinf(k*35+j*14+l);
     box(q1,a.x*.71,Y*ht,a.z*1.21f,0x180f0b);
     for(int u=-1;u<=1;u++)box(q1-a.x*(.724f*side)+a.z*(u*.49),a.x*.075,Y*(ht*.88),a.z*.121,(l+j+k)%4?col(0xca4b18,Window):col(0x773112,Window));
   }
  }
 }
 for(float s:{4192.f,4290.f,4419.f,4532.f,4631.f,4740.f,4860.f,4908.f,4960.f}){
  Station a(s);group(a(),255);
  for(int i:{-1,1}){
   float x=i*ran(12,31);if(s>4512&&s<4841)x*=2.84;chains(a(x,a.h-41,-58),a(x*1.8f,a.h+102,48),ran(.69,2.33),6);
   chains(a(x,a.h+ran(10,38)),a(i*131,a.h+189,63),1.53,29);
  }
  chains(a(-80,a.h+55,-14),a(80,a.h+55,6),1.23,ran(11,29));
 }
 Station a(4779);
 group(a(),271,1270);
 meshFile("guardians",a(0,a.h+11),a.x*.223f,a.z*.223f,Y*.223f);
 for(float s:{4846.f,4880.f,4895.f,4914.f}){
  Station b(s);group(b(),198);
  for(int j:{-1,1}){
   V v=b(j*24,31);box(v,b.x*18,Y*60,b.z*5.5,0x362825);
   V face=b(j*5.912f,0);
   for(int k=0;k<7;k++){
    V c=face+Y*(k*8.62f+.48f);
    beam(c-b.z*6.36,c+b.z*6.36,.318,IRON);
    box(c+Y*4,b.x*.14,Y*3.96,b.z*5.19,0x4a57352a);
    for(int side:{-1,1}){
      V b1=c+b.z*(side*4.9f);
      trunk(b1,b1+Y*8.62f,.31,.31,IRON,14);
      for(int r=0;r<3;r++)bead(b1-b.x*(.32f*j)+Y*(r*2.71f+1.55f),b.x*.31,Y*.26,b.z*.29,0x4827130e,10);
    }
    ring(c+Y*4,Y,b.z,2.05,.164,IRON,22,7);
    ring(c+Y*4,Y,b.z,1.66,.087,0x4755331a,22,7);
    for(int u=0;u<8;u++){
      V d=Y*sinf(u*TAU/8)+b.z*cosf(u*TAU/8);
      beam(c+Y*4,c+Y*4+d*1.46f,.13,IRON);
    }
   }
  }
  box(b(0,51),b.x*29,Y*20,b.z*5,0x251812);
 }
}
void tracer(){
 // Foreground particles are in world coordinates. A protected central corridor keeps their paths off lens.
 for(int s=-726;s<5030;s+=27){
  Station a(s);group(a(0,a.h),88,505);
  for(int j=0;j<101;j++){
   V p=a(ran(-45,45),a.h+ran(-22,32),ran(-16,16));
   float w=ran(.021,.144);bool heat=s>3110;
   U c=heat?(j%4?col(0xff8028,Ash):col(0x443029,Dust)):(s>2060?col(0xbaddde,Dust):(s>1070&&j%4?col(0xe49e59,Dust):col(0xffe1a1,Dust)));
   if(len(p-a(0,a.h))<3)continue;
   quad(p-X*w,p+Y*w,p+X*w,p-Y*(heat?w*2:w*1.27),c);
  }
 }
}
void weather(){
  for(int s=995;s<2110;s+=65){
   Station a(s);group(a(),141,340);
   for(int j=0;j<1010;j++){
    float u=ran(-27,27),h=ran(.02,42);
    if(fabsf(u)<2.4&&fabsf(h-a.h)<3.4f)continue;
    V p=a(u,h,ran(-33,33));float l=ran(.06,.49),w=ran(.0035,.0126);
    V d=Y*l+a.x*(l*.13)+a.z*(l*.084);
    tri(p+d,p-a.x*w,p+a.x*w,(0x20bcb900U|U(j%37)));
   }
  }
  // A veil of rising embers and thin glints of spray against the larger forms.
  for(int s=3150;s<4870;s+=67){
   Station a(s);group(a(),133,408);
   for(int j=0;j<403;j++){
    float d=sign()*ran(4,77);V p=a(d,ran(1,58),ran(-43,43));
    float w=ran(.013,.109),h=ran(.044,.428);
    tri(p-a.x*w,p+a.x*w,p+Y*h+a.z*(w*2.1f),j%3?col(0xfa7130,Ash):col(0x9e6328,Dust));
   }
  }
}
#include "orb.h"
#include "cranes.h"
#include "keeper.h"
#include "meru.h"
void current(){
 // Curved, wake-like clusters of small bubbles; densities highest at each break.
 rng.seed(58583);
 for(int j=0;j<61;j++){
   float s=2135+15.6*j;
   Station a(s);group(a(0,a.h),64,265);
   float f=1-ss(0,116,min(s-2135.f,3071.f-s));
   for(int k=0;k<100+460*f;k++){
     float h=ran(-21,16),d=ran(-21,21),off=ran(-12,12);
     if(abs(d)<1.86)continue;
     V at=a(d,min(-1.36f,a.h+h),off);
     float r=ran(.006,.032)*ran(.39,1.96)*(1+f*.7);
     bead(at,a.x*r,Y*(r*.77),a.z*r,0x2b000000u|(rng()&0xffffff),6);
   }
 }
}
#include "procession.h"
void buildWorld(){
 vs.reserve(22900000);is.reserve(96000000);rings();foundation();flying();ocean();humanity();animal();hunger();abyss();tracer();orb();flock();auto save=rng;weather();meru();current();worldDetails();rng=save;keeper();group();batches.pop_back();
 fprintf(stderr,"%zu vertices %zu triangles %zu clusters\n",vs.size(),is.size()/3,batches.size());
}
