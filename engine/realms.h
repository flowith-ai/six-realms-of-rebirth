#pragma once
#include "world.h"
struct Station{
 V p,x,z;float d,h;
 Station(float s){V v=lane(s);d=v.y;h=v.z;x=across(s);z=along(s);p=pt(s,d,0);}
 V operator()(float a=0,float b=0,float c=0)const{return p+x*a+Y*b+z*c;}
};
void rings(){
 group();
 for(int j=0;j<6;j++){
  float a=-900+LAP*j/6;
  grid(128,10,col(0x483530,Side),[&](float u,float v){float s=a+u*LAP/6;return pt(s,-567+340*v*v*v+9*v*cosf(s*.177f),9-v*278-75*v*v*(1+sinf(s*.078f)));});
  grid(128,1,0x57423b,[&](float u,float v){return pt(a+u*LAP/6,-568+v*58,9);});
  for(int k=0;k<65;k++){
   float s=a+LAP*k/390;V p=pt(s,-562,9);box(p,across(s)*12,Y*(k%5?9:17),along(s)*8,bronze);
   if(k%5==0){bead(p+Y*24,X*4,Y*7,Z*4,k%10?paper:pearl);trunk(p,p+Y*48,5,.1,gilt,6);}
  }
  V x=across(a),z=along(a);
  for(int k=0;k<2;k++)for(int side:{-1,1}){
   float l=k?1090.f:210.f,r=k?1510.f:825.f;
   V p=x*(-(l+r)*.5f)+z*(side*10);
   bool lowerGate=j==3||j==4;
   box(p+Y*(lowerGate?13.76f:-21.f),x*((r-l)*.5f),Y*(lowerGate?14.24f:49.f),z*9,bronze);box(p+Y*28,x*((r-l)*.5f),Y*3,z*3,gold);
  }
  for(int k=0;k<21;k++){float r=244+61*k;if(fabs(r-960)<154)continue;spire(x*(-r)+z*ran(-17,17)-Y*65,ran(12,29),ran(71,124),9,shale,.3f);}
  temple(pt(a,645,17),x,35,5,1);
 }
 for(float r:{1492.f,1523.f,1543.f,259.f,211.f}){
  ring({},X,Z,r,r>1500?11:16,gilt,576,6);ring({0,17,0},X,Z,r,3.1f,gold,576,4);
 }
 ring({0,-74,0},X,Z,1529,7,gilt,512);
 for(int j=0;j<54;j++){
  float s=ran(0,LAP),r=ran(22,226);
  spire(pt(s,RAD-r,-120),ran(41,81),618-r*1.92+ran(-78,40),16,tint(0x574740,ran(.61,1.06)),.21);
 }
 temple(Y*429,X,71,9,1);trunk(Y*672,Y*829,6,.1,gilt);
 V o=world(sd(3.95f)),x=X,y=unit(V{0,1,.295f}),z=cross(x,y);
 group(o,300);
 grid(432,72,col(0xffffff,Relief),[&](float u,float v){
  float a=u*TAU,r=32+v*83,depth=2.4f*sinf(v*27)+1.28f*cosf(a*37-v*11)+2*sinf(a*6)+ran(-.25,.25);
  return o+(x*cosf(a)+y*sinf(a))*r+z*(depth-5);
 });
 for(float r:{31.5f,35.f,65.f,91.f,114.f,121.f}){
  ring(o-z*9,x,y,r,1.63,gilt,196);ring(o-z*10.9,x,y,r,.49,r==31.5f?pearl:gold,196);
 }
 for(float r:{32.f,115.f}){
  grid(144,1,bronze,[&](float u,float v){return o+(x*cosf(u*TAU)+y*sinf(u*TAU))*r+z*(v*20-9);});
  ring(o+z*9,x,y,r,1.4,bronze,144);
 }
 for(int i=0;i<180;i++){
  float a=i*TAU/180;V t=x*cosf(a)+y*sinf(a),b=y*cosf(a)-x*sinf(a),v=o+t*118;
  box(v-z*7,t*(i%5?4:9),b*1.1,z*3,gilt);
  bead(o+t*104-z*10,t*1.37,b*1.37,z*1.37,i%3?bronze:gold,6);
  if(i%30==0){
   box(o+t*73-z*11,t*40,b*1.73,z*1.62,gilt);
   box(o+t*73-z*13,t*40,b*.29,z*.19,gold);
   ring(v-z*14,b,t,9,1.81,gilt,36);bead(v-z*14,b*6,t*6,z*4,bronze,14);
   for(int j=-1;j<=1;j++)trunk(v+t*8+b*(j*6),v+t*(j?20:30)+b*(j*7),3,0,gilt);
  }
 }
 for(int k:{-1,1}){
  V p=o+x*(k*151)-Y*170+Z*(k==1?159:0);spire(p,42,216,14,shale,.46);temple(p+Y*213,x,21,5,1);
  chains(o+x*(k*117),p+Y*214,1.21,14);scroll(o+x*(k*62)+y*100,p+Y*276,22,20,true,6);
 }
}
void foundation(){
 U surfaces[]={col(0x476876,Water),col(0x26404a,Water),col(0x263438,Water),col(0x1b4148,Water),col(0x673226,Lava),col(0x522924,Lava)};
 float start[]={-900,105,1110,2116,3110,4130,-900+LAP};
 for(int j=0;j<6;j++)for(int k=0;k<12;k++){
  float a=mixv(start[j],start[j+1],k/12.f),b=mixv(start[j],start[j+1],(k+1)/12.f);
  group(pt(a,80,-35),785);
  grid(j<4?46:24,j<4?224:95,surfaces[j],[&](float u,float v){
   float m=v*2.f-1.f;
   float d=j<4?m*(149.f+(m<0?389.f:811.f)*m*m):mixv(-538.f,960.f,v);
   return pt(mixv(a,b,u),d,0);
  });
  if(j>=2&&j<=4)grid(14,26,0x25302f,[&](float u,float v){return pt(mixv(a,b,u),mixv(-538.f,900.f,v),-114+ran(-6,6));});
 }
 for(int j=0;j<823;j++){
  float s=ran(-900,5132),dir=sign(),off=dir*ran(164,dir<0?477:646),r=ran(9,48),h=ran(39,185);
  if((s< -433||s>4730)&&dir<0)continue;
  if((s>126&&s<1040)||(s>3090&&s<4090))h*=.43f;
  if(s>4140)h*=(s>4600&&s<5010)?.57f:1.4f;
  Dressing extras;V q=pt(s,off,-65);group(q,h+100);
  spire(q,r,h+65,8,tint(j%4?shale:ash,ran(.5,1.1)),ran(.19,.65));
  if((s<85||(s>1050&&s<2140))&&j%3==1)temple(q+Y*(h-2),across(s+ran(-440,440)),min(r*.63f,19.f),3+rng()%6,0);
  extras.omit(q.x>-1100 && q.x<-380 && q.z>-838 && q.z<230);
 }
}
void flying(){
 for(int j=0;j<95;j++){
  float s=ran(-654,186),d=ran(38,158)*sign();
  Dressing extras;Station a(s);V b=a(d,-18);float w=min(abs(d)*.32f,ran(9,28)),h=ran(26,114);
  if(s< -460&&d>0)h*=.55;
  group(b,230);spire(b,w,h,12,0x685b51,.5);temple(b+Y*(h-2),across(s+ran(-240,240)),w*.56,2+rng()%7,j%3?1:0);
  extras.omit(s<-151 || (s<-65 && d>0));
 }
 for(float s:{-610.f,-444.f,-350.f,-244.f,-132.f,-29.f,65.f}){
  Dressing extras;Station a(s);float h=a.h,k=(s==-610.f||s==-350.f||s==-132.f||s==65.f)?-1:1;
  V b=a(k*20,-25);group(b,166);spire(b,13,h+12,15,shale,.68);
  {auto vs0=vs.size(),is0=is.size();temple(b+Y*(h+10),a.x,8.5f,4,2);
   if(s!=-185&&s!=-29){
    vs.resize(vs0);is.resize(is0);
    reuse("tower",b+Y*(h+10),a.x*.981f,a.z*.981f,Y*(.85f+.22f*sinf(s)),.88f);
   }
   for(int j=-2;j<=2;j++)reuse("pine",b+Y*(h+7)+a.z*(j*3.16)-a.x*(k*8.3),a.x*k*.72f,a.z,Y*(.67f+.19*cosf(4*j+s)));
  }
  for(int i:{-1,1})scroll(a(k*19,h+14),a(k*58,h+26,i*37),11,12,true,2);
  extras.omit(s<-212);
 }
 for(float s:{-522.f,-292.f,-185.f,-78.f}){
  Dressing extras;Station a(s);float h=a.h;group(a(),100);
  float w=s==-185?6.8:11.6;
  gateway(a(0,h-4.4),a.x,w,s==-185?11:15,1);
  box(a(0,h-5.1),a.x*50,Y*.65,a.z*3,shale);
  for(int i:{-1,1})for(int k=0;k<3;k++)trunk(a(i*(w+13*k),-2),a(i*(w+13*k),h-4),1.8,1.2,0x613328);
  extras.omit(s<-207);
 }
 for(int j=0;j<96;j++){
  Dressing extras;float s=ran(-634,-20);Station a(s);V p=a(ran(10,64)*sign(),a.h+ran(-13,15));group(p,40,530);
  V q=p+Y*ran(5,16);trunk(p-Y*(max(0.f,p.y)+2),q,.143,.112,bronze,5);cloth(q,a.x,ran(.9,3),ran(2,8));
  extras.omit(s<-218);
 }
}
void junk(V p,V x,float w,bool sail=true){
 V z=cross(x,Y);
 for(float k:{-1.f,1.f})grid(9,3,0x64372a,[&](float u,float v){u=u*2-1;return p+z*(w*u*(2.33f+.35f*v))+x*((.68f+v*.32f)*w*(1-.9f*u*u)*k)+Y*(w*(v+.45f*u*u-.23f));});
 box(p+Y*(w*.422),x*(w*.715),Y*(w*.29),z*(w*2.02),0x663629);
 if(!sail)return;
 for(int j=-1;j<=1;j++){
  V b=p+z*(j*w*1.78);float h=j==0?w*6.7:w*(j>0?5.1f:4.42f);
  trunk(b,b+Y*h,.094f*w,w*.036,bronze,7);U silk=ran()<.39?col(0x64271f,Silk):col(0x534431,Silk);
  auto f=[&](float u,float v){return b+(x+z*.48f)*((u-.5f)*w*(2.34f-.7f*v))+Y*(w*.97f+v*(h-1.23f*w))+z*(w*sinf(u*3.142f)*(.8f-.37f*v));};
  grid(7,6,silk,f);
  for(int m=0;m<=6;m++)beam(f(0,m/6.f),f(1,m/6.f),w*.025,dark);
  for(float k:{-1.f,1.f})beam(b+Y*h,p+x*(k*w)+Y*(w*.61),w*.012,0x493323);
 }
}
#include "rahu.h"
void ocean(){
 Station deity(935);group(deity(),480,1550);
 emanation(deity);
 for(int j=0;j<128;j++){
  float s=ran(116,1130),w=ran(1.88,6.54),k=sign();Station a(s);
  V p=a(k*ran(27,216));group(p,61,1120);V x=across(s+ran(-630,630));
  float scale=w*.247f;
  if(j%7){
    ran();ran();ran();
    reuse("ship"+to_string(1+(j%3)),p,x*scale,cross(x,Y)*scale,Y*scale,.86+.146*cosf(j*.89f));
  }else junk(p,x,w);
 }
 for(float s:{146.f,214.f,350.f,472.f,593.f,719.f,828.f,1023.f,1093.f}){
  Station a(s);V p=a(12*(int(s)%3?1:-1));group(p,54,1000);ran();ran();ran();reuse("ship"+to_string(2+int(s)%2),p,a.x*.97f,a.z*.97f,Y*1.04f);
   for(int h:{-1,1})pilgrim(p+a.x*(h*1.12)+Y*1.46f+a.z*(h*3.27),a.x,Y,a.z,1.69,2);
   for(float h:{-1.f,1.f}){U o=vs.size();grid(6,18,0x44000000,[&](float u,float v){
    return p+a.x*(h*(.77f+v*5.69f+u*(.45f+v*3.82f)))+a.z*(6.f-v*26.f)+Y*(.115f+.17f*sinf(16*v+3*u));});
    for(int j=0;j<19;j++)for(int i=0;i<7;i++)vs[o+j*7+i].coord={i/6.f,j/18.f,h};}
 }
 for(int j=0;j<72;j++){
  float s=ran(107,1080);Station a(s);
  V p=a(sign()*ran(6.7,84));group(p,44,800);float h=ran(10,42);
  if(s>535&&s<892){p=p+a.x*(dot(p-a.p,a.x)>0?64:-62);h*=.81f;}
  trunk(p-Y*4,p+Y*h,.235,.068,0x493527,6);
  cloth(p+Y*h,a.x,h*.109,h*.379);
  beam(p+Y*h,p+Y*h+a.x*(h*.074),.047,bronze);
  for(int side:{-1,1})beam(p+Y*(h*.69f),p+Y*.93f+a.x*(side*1.8f),.039,dark);
  trunk(p-Y,p+Y*1.38,2.11,1.24,0x33201f,8);
  palaceLamp(p+Y*1.69f,.32,.37,1,1);
 }
}
void bridge(float s,float span,float h,bool pavilion){
 Station a(s);group(a(),95);float deck=h+2.46;
 for(int j:{-1,1}){
  grid(32,1,0x66615d,[&](float u,float v){float x=u*2-1;return a(x*span,mixv(h*sqrtf(max(0.f,1-x*x)),deck,v),j*2.31);});
  box(a(j*(span+19),deck/2-1),a.x*19,Y*(deck/2+1),a.z*2.38,0x5b5450);
  for(int k=-16;k<=16;k++){
   float x=k*1.87f;V at=a(x,deck,j*2.34);beam(at,at+Y*1.75,.108,bronze);
   if(k%4==0&&abs(k)>=4){V hanger=at+a.z*(.74f*j);
    beam(at+Y*.92f,hanger+Y*.92f,.049f,EBONY);
    beam(hanger+Y*.92f,hanger+Y*.34f,.032f,GILT);
    palaceLamp(hanger-Y*.52,.73,.92,k==4?2:0,2);}
   if(k%4==0){beam(at,at+Y*4.35,.045,gilt);cloth(at+Y*4.35,a.x,.91,2.72);}
  }
  beam(a(-31,deck+1.53,j*2.31),a(31,deck+1.53,j*2.31),.084,0x532a21);
 }
 grid(32,1,0x433b35,[&](float u,float v){float x=u*2-1;return a(x*span,h*sqrtf(max(0.f,1-x*x)),mixv(-2.38f,2.38f,v));});
 box(a(0,deck),a.x*43,Y*.22,a.z*2.51,0x7e7063);
 for(int k=-1;k<=1;k++){
   if(k==0&&pavilion)continue;
   reuse("crowd",a(14*k,deck+.195,-1.03),a.x*.93f,a.z*.93f,Y*1.08f);
 }
 for(int k=0;k<39;k++){
   float t=TAU*.5*k/39,dt=TAU*.5*.478/39,mid=t+dt;
   auto joint=[&](float t,float r,float z){return a(cosf(t)*(span+r),sinf(t)*(h+r),z);};
   quad(joint(t,.06,-2.364),joint(t+1.95f*dt,.06,-2.364),joint(t+1.95f*dt,1.14,-2.364),joint(t,1.14,-2.364),tint(0xa89a85,.48f+.15f*cosf(k*21.47f)));
   if(k%3==1){
    V v=joint(mid,.661,-2.402);
    ring(v,a.x,Y,.314,.048,bronze,12,4);
    if(k%6==1)palaceLamp(v,.117,.169,1,0);
   }
 }
 if(pavilion){
   auto state=rng;
   Dressing old;temple(a(0,deck+.12),a.x,8.6,2,2,true);old.omit(true);
   if(s==1282||s==1588||s==1765||s==2111){
    piece("templef0",57,a(0,deck+3.12),a.z*12.7f,Y*18.5f,a.x*19.5f,0,[](Corner&v){return v.p.y>-.151f;});
    box(a(0,deck+.25),a.x*8,Y*.35,a.z*3.52f,shale);
   }else{rng=state;temple(a(0,deck+.12),a.x,8.6,2,2,true);}
  }
  for(int k:{-1,1}){
    for(int j=0;j<3;j++){
     V b=a(k*(span+1.86+j*3.3),deck-1.3,-2.62);
     beam(b+Y*1.35f,b+Y*.53f,.031f,bronze);
     piece("lan1",60,b,a.x*2.27,Y*2.32,a.z*2.27);
    }
   if(s<2020)pilgrim(a(k*(span+2.21),deck+.222,-1.96),a.x,Y,a.z*(-1),2.43,k>0?1:0);
  }
}
void humanity(){
 for(int dir:{-1,1})for(float s=1100;s<2180;){
  float w=ran(5.8,11);s+=w*1.96;Station a(s);float r=dir*(ran(16,22)+w);
  V b=a(r,-3);group(b,72,980);
  if(s>2042){
    box(a(r,1.18),a.x*(w*1.251),Y*1.37,a.z*w,0x746856);
    for(int j=-1;j<=1;j++)for(int k:{-1,1}){
      float u=r+k*w*1.03;
      V top=a(u,-.15,j*w*.84);
      trunk(top-Y*119,top,1.144,.664,0x42413f,9);
      for(int i=1;i<=3;i++)ring(top-Y*(i*1.4f),a.x,a.z,.721,.119,bronze,13);
    }
  }else box(b,a.x*(w*1.251),Y*5.55,a.z*w,0x746856);
  auto vs0=vs.size(),is0=is.size();temple(b+Y*5.4,a.z,w,1+rng()%4,2,true);
  if((int(s)%3)==0||s>1860&&s<1923){
   vs.resize(vs0);is.resize(is0);
   reuse("longhouse",b+Y*5.48,a.z*(w*.111),a.x*(w*.15),Y*(.835+.353*abs(sinf(s*.133))),.89f+.16f*sinf(s));
  }
  if(int(s)%4==2){
   reuse("crowd",a(r-dir*(w*1.128),2.49),a.z*(w*.121),a.x*.71f,Y);
   V tree=a(r-dir*(w*1.086),2.38,-w*.82f);
   reuse("pine",tree,a.z*(-dir*.71f),a.x*.63f,Y*.81f);
  }
  for(int i=0;i<4;i++)box(a(r-dir*(w*1.29+i*.62),1.86-i*.49),a.x*.51,Y*.34,a.z*w,shale);
  scroll(a(r-dir*w,9.6,-w),a(r-dir*w,9.6,w),ran(1,4),9,false,1.77);
  if(ran()<.71){
   V q=a(sign()*ran(8.65,13.1));junk(q,across(s+ran(-121,121)),1.5,false);
   roof(q+Y*1.8,a.x,a.z,1.5,2.45,.68,tile,1);palaceLamp(q+Y*1.68-a.z*2.65,.39,.55,2,2);
  }
  for(int k=0;k<3;k++){V v=a(r+dir*ran(24,125),0,(k-1)*ran(12,36));group(v,147,1340);temple(v,a.x,ran(7,16),2+rng()%7,k==1,ran()>.7);}
 }
 for(float s:{1182.f,1282.f,1438.f,1588.f,1765.f,1936.f,2040.f,2111.f}){
  Station a(s);bridge(s,s==2040?8.4:12.4,a.h+(s==2040?4.4:ran(6.1,9.2)),s!=1936);
 }
 for(int j=0;j<11;j++){
   Station a(1212+75*j);
   for(int side:{-1,1}){
    float dx=(j%3==1?7.9f:10.85f)*side, h=a.h+2.85f+2.2f*cosf(1.7f*j+side);
    V foot=a(side*15.7f,.07f);
    group(foot,40,439);
    trunk(foot-Y,foot+Y*(h+3.16f),.171,.107,0x49342a,10);
    V top=a(dx,h+2.14f);
    beam(foot+Y*(h+1.67f),top,.121f,0x55392a);
    beam(foot+Y*(h+.025f),mixv(top,foot+Y*(h+1.67f),.51f),.075f,0x4f3825);
    beam(top,top-Y*.93f,.043f,GILT);
    palaceLamp(top-Y*2.12f,.842,1.22,(j+side)%3==0?2:0,2);
   }
  }
 for(int i=0;i<42;i++){float s=ran(1200,2090);Station a(s);group(a(),55,660);scroll(a(-22,a.h+ran(11,20)),a(22,a.h+ran(11,20)),ran(1,5),16,i%3==0,1.46);}
}
#include "lower.h"
