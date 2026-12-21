#pragma once
// Local coordinates of Mount Meru are east, north, elevation.
// The same reference frame drives both the architecture and the hydraulic model.
constexpr float scaleM=.22f;
const V summit={-760,0,-256};
V cliff(float x,float y,float z){return summit+V{x+162,z-403,y}*scaleM;}
struct Jet{float off,width,drift;};
size_t firstJet=0,afterJet=0;
void torrent(float x,float y,float z,float height,float width,float dep,float speed,int count,float alpha,vector<Jet> jets){
  float life=(sqrtf(2.5*2.5+19.62*height)-2.5)/9.81;

  for(int j=0;j<int(jets.size())+count;j++){
    bool main=j<int(jets.size());
    auto jet=jets[main?j:rng()%jets.size()];
    auto gaussian=[](){return (ran()+ran()+ran()+ran()-2)*1.68f;};
    float off=(jet.off+(main?0:jet.width*gaussian()))*width;
    float size=main?jet.width*width:ran(.65f,2.88f),v=jet.drift+(main?0:gaussian()*1.6);
    float speedY=speed*(main?ran(.88,1.12):ran(.78,1.22));
    float phase=ran(0,TAU),power=alpha*(main?1.f:ran(.16,.58));
    float mix=main?.37f:ran(.68,1.59);
    int rows=int(9.4f*life),cols=main?10:4;
    float aged=life*.675;
    group(cliff(x+off+aged*v,y-aged*speedY+sinf(phase)*dep,z-height*.47),height*scaleM*.66+45,1340);
    U start=vs.size();
    grid(cols,rows,0,[&](float u,float f){
      float p=2*u-1,age=life*f;
      float breath=.72*sin(4*p+phase+6*f)+.35*sin(8*p+phase+12*f);
      float spread=size*(1.23f-.633f*(1-expf(-age*1.15f)))+powf(f,1.4f)*(3.6f+6.9f*mix);
      float east=x+off+age*v+.131f*age*age+p*spread+.29f*breath;
      float north=y-speedY*age+sinf(phase)*dep+.55f*breath*size;
      float h=z-2.5f*age-4.905f*age*age+cosf(p*3.14159)*.66f;
      return cliff(east,north,h);
    });
    // Packed u, time of flight and optical density are interpolated by the rasterizer.
    for(int b=0;b<=rows;b++)for(int a=0;a<=cols;a++){
      float f=b/float(rows);
      vs[start+b*(cols+1)+a].c=(41U<<24)|(U(roundf(255.f*a/cols))<<16)|(U(roundf(255*life*f/11.f))<<8)|U(roundf(255*power*(1-.328f*f*mix)));
    }
  }
}
// Seeded small spray groups with ballistic flights around both pressure breaks.
void foam(float x,float y,float z,float w,float count,float intensity){
  group(cliff(x,y,z),42,550);
  for(int i=0;i<count;i++){
    V p=cliff(x+ran(-w,w),y+ran(-19,20),z+ran(-3,2));
    float l=ran(.014,.091)*intensity;
    U code=(42U<<24)|(rng()&0xffffff);
    tri(p-X*l,p+Y*(l*1.89f),p+X*l,code);
  }
}
// A vaulted aqueduct reaches from the inhabited ledge to the western needle.
// Its crown lies 9.4 m above the passing eye. Every stone is in the same space as Meru.
void skyBridge(){
 V p=xyz(8.29f);p.y=0;
 V a=unit(V{.839,0,.545}),b=cross(a,Y);
 auto at=[=](float u,float h,float off=0){return p+a*u+Y*h+b*off;};
 group(p+Y*35,113,1180);
 float span=19,depth=3.8;
 for(int s:{-1,1}){
    V foot=at(26*s,-13);spire(foot,10,60,12,shale,.77);
    box(at(24*s,24),a*5,Y*24,b*depth,0x464347);
    box(at(24*s,41),a*5.5,Y*.884,b*(depth+.41),0x8c795b);
    for(float j=0;j<10;j++)box(at((19.1+.08*j)*s,3+3.61*j),a*.433,Y*1.76,b*(depth+.19),tint(0x504d4b,ran(.73,1.23)));
    box(at(25*s,49),a*6,Y*.71,b*5.8,shale);
    reuse("tower",at(25*s,49.2),a*.57,b*.57,Y*.69,.77);
    for(int j=0;j<4;j++){float off=ran(-3.2,3.2);reuse("pine",at((25+off)*s,47.6,-4.7),a*.67,b*.67,Y*ran(.71,1.12));}
    for(int j=0;j<5;j++)trunk(at(s*(29+6*j),-3),at(s*(29+6*j),48),2.7,1.63,0x464141);
 }
 for(int j=0;j<67;j++){
    float u=(j+.5f)/67*TAU*.5f;
    V normal=a*cosf(u)+Y*sinf(u),x=cross(b,normal);
    box(at(0,25)+normal*20.7,x*.556,normal*1.67,b*depth,tint(0x58565b,ran(.7,1.28)));
    for(int k:{-1,1})box(at(0,25,k*depth)+normal*19.5,x*.492,normal*.55,b*.272,tint(0x7a6752,ran(.66,1.25)));
    float h=sin(u)*22.08+25;
    box(at(20*cos(u),.5*(h+47)),a*.52,Y*(.5*(47-h)+.132),b*(depth-.38),0x403d3e);
 }
 box(at(0,47.84),a*58,Y*.88,b*4.06,0x60534a);
 for(int k:{-1,1}){
   box(at(0,48.67,k*4),a*58,Y*.16,b*.19,bronze);
   box(at(0,50.1,k*4),a*58,Y*.116,b*.15,dark);
   for(int j=-23;j<=23;j++){
     trunk(at(j*2.5,48.61,k*4),at(j*2.5,50.48,k*4),.18,.16,0x80382a,7);
     bead(at(j*2.5,50.51,k*4),a*.246,Y*.32,b*.246,bronze,8);
   }
   chains(at(-19,49,4.68*k),at(19,49,4.68*k),.163,6.37);
   scroll(at(-19,49,4.71*k),at(19,49,4.71*k),6.56,41,true,1.13);
   for(int j:{-1,1}){
     auto q=at(j*11.1,42.8,4.72*k);
     trunk(q,q+Y*2.6,.059,.059,dark,8);
     trunk(q-Y*.53,q+Y*.48,.626,.313,bronze,24);
     ring(q-Y*.53,a,b,.62,.083,gilt,24);
     bead(q-Y*.68,a*.17,Y*.31,b*.17,gilt);
     scroll(at(j*24,60,5*k),at(j*3,50,4*k),3.88,22,true,1.74);
   }
 }
 for(int j=-7;j<=7;j++)reuse("crowd",at(j*2.6,48.73,-2.47),a*.31,b*.4,Y*.67);
}
#include "rift.h"
void meru(){
  rng.seed(20261220);
  group(summit+Y*91,243,1340);
  reuse("summit",cliff(0,0,0),X*scaleM,Z*scaleM,Y*scaleM);
  geology();
  // Waterfall pressure split, including the low-pressure tributaries.
  firstJet=batches.size();
  torrent(-178,-251,1118,164,33,3,14.2,17,.93,{{-.86,.107,-2.7},{-.424,.229,.9},{.03,.441,.5},{.29,.287,.11},{.88,.089,2.28}});
  torrent(-173,-445,937,573,59,7,12.4,23,.82,{{-.91,.057,-4.0},{-.54,.18,-2.57},{-.19,.105,1.49},{.19,.19,-.7},{.435,.31,1.66},{.775,.142,.7},{.96,.036,3.46}});
  torrent(-48,-230,1115,165,8,3,14,5,.49,{{-.39,.36,1.16},{.37,.23,1.84}});
  torrent(-53,-409,937,522,13,3,12,6,.47,{{-.29,.52,.72},{.77,.16,1.92}});
  torrent(201,-187,1014,115,19,4,12,5,.61,{{-.51,.33,1.21},{.08,.41,2.43},{.99,.3,1.5}});
  torrent(-492,-447,955,535,18,3,13,8,.42,{{-.61,.25,1.7},{.17,.39,.99},{.83,.25,-.33}});
  // Spill through three granite mouths just below the western town. The camera
  // takes the turn within a few metres of this water before entering the arch.
  torrent(-620,-465,655,267,11,2,11.6,12,.65,{{-.82,.145,-.14},{.07,.282,.47},{.67,.174,.61}});
  // Finer sheets atomize after the lip. These are individual falling world-space parcels.
  auto old=rng;
  for(int stream=0;stream<3;stream++){
    V p=stream==0?cliff(-172,-454,937):stream==1?cliff(-608,-465,654):cliff(-480,-443,934);
    group(p-Y*49.,116,480);
    for(int i=0;i<(stream==0?13038:5420);i++){
     float shift=(ran()+ran()+ran()-1.5f)*(stream==0?10.f:stream==1?2.88f:6.1f);
     V q=p+X*shift+Z*ran(-1.83,1.77)+Y*ran(-.8,.2);
     float w=ran(.008,.055)*ran(.5,1.8);
     U code=0x45000000u|(rng()&0xffffff);
     tri(q-X*w,q+Y*(w*ran(1.9,7.)),q+X*w,code);
    }
  }
  rng=old;
  afterJet=batches.size();
  foam(-607,-536,403,17,1060,.79);
  foam(-174,-384,953,45,2300,1.31);
  foam(-172,-571,404,94,2860,1.56);
  foam(-492,-566,405,56,1110,1.25);
  // The scene has a mountain range in front, and another, paler range behind it.
  int index=0;
  auto peak=[&](float x,float z,float height,float r){
    V base={x,-height*.33f,z};
    group(base+Y*(height*.62),height+r*1.3f,1650);
    float a=ran(-3.14,3.14);
    V u=X*cosf(a)+Z*sinf(a);
    reuse("crag"+to_string(index++%18),base,u*r,cross(u,Y)*r,Y*(1.33f*height));
  };
  for(int j=0;j<16;j++){
   float x=-1430+j*25;
   float z=ran(-233,-136);
   peak(x,z,ran(84,188),ran(63,156));
  }
  for(int j=0;j<15;j++){
    float x=ran(-495,-300),z=ran(-347,-171);
    peak(x,z,ran(82,158),ran(64,163));
  }
  for(int j=0;j<9;j++)peak(ran(-1190,-1090),ran(-602,-298),ran(21,127),ran(27,109));
  for(int j=0;j<6;j++)peak(-903-9*j,-530-8*j,ran(12,43),ran(22,53));
  for(int j=0;j<8;j++)peak(-650+7*j,-472-11*j,ran(11,47),ran(25,71));
  peak(-884,-319,81,46);peak(-904,-298,51,36);
  peak(-576,-285,97,47);peak(-554,-418,53,43);
  peak(-991,-385,64,37);peak(-993,-368,57,47);peak(-1031,-335,32,59);
  peak(-1002,-431,69,31);
  peak(-851,-415,21,34);
  peak(-919,-180,50,53);
  peak(-1037,-159,103,51);
  peak(-1016,-137,77,49);
  skyBridge();
  peak(-952,-377,54,57);peak(-957,-381,39,63);
  peak(-961,-390,43,49);peak(-945,-370,46,46);
  peak(-885,-315,87,55);peak(-873,-313,66,50);
  peak(-633,-370,63,69);
  peak(-520,-371,77,106);
  peak(-492,-394,98,74);
  // Pines silhouette the western steps and slip past during the left turn.
  for(int i=0;i<12;i++){
    V root=cliff(-643+ran(-37,18),-449+ran(-4,11),648+ran(-7,3));
    group(root,15,725);
    reuse("pine",root,X*.93,Z*.87,Y*ran(.63,1.18));
  }
}
