#pragma once
// The old front relief, with a bored-out central mandala. Distances in units of wheel radius.
U basalt=0x162d3535,malachite=0x1643504d,goldleaf=0x17ba903e,copper=0x177b4d32,shine=0x18f9be77,wax=0x19faaa48,sidewall=0x1a463429,drift=0x1b93694a,hubLight=0x1cd8a048;
#include "wheelrim.h"
#include "votive.h"
size_t keeperBatch;
void keeper(){
 keeperBatch=batches.size();group(OC,42000,55000);
 ifstream f("assets/stele.bin",ios::binary);
 U w,h;f.read((char*)&w,4);f.read((char*)&h,4);
 if(!f||w!=1300||h!=1570)throw runtime_error("missing wheel relief geometry");
 vector<V> buf(w*h);f.read((char*)buf.data(),buf.size()*sizeof(V));
 if(!f)throw runtime_error("truncated wheel relief");
 // Keep the hand-sculpted vertical and radial profiles. Do not bridge over the entrance.
 U initial=vs.size();
 int jump=1,cols=(w+jump-1)/jump;
 for(int j=0;j<h;j+=jump)for(int i=0;i<w;i+=jump){
   V v=buf[j*w+i];
   U a=vs.size(),b=a-1,c=a-cols-1,d=a-cols;
   float f=ss(.94f,1.27f,v.y),face=bell(v.x,.316,.69)*bell(v.y,1.29,.48);
   float bx=v.x+(v.x-.53f)*f*.338f;
   float by=v.y+f*.093f+ss(.99f,1.58f,v.y)*.032f;
   float bz=v.z+face*.274f+ss(.91f,1.27f,v.y)*.134f;
   bz*=1.-.29*f;
   const float u=i/float(w-1),vv=j/float(h-1);
   auto relief=[&](float x,float y,float a,float b){return bell(u,x,a)*bell(vv,y,b);};
   bz+=.062f*relief(.512,.139,.123,.026)+.041f*relief(.512,.192,.029,.064)
      +.057f*(relief(.157,.482,.073,.128)+relief(.782,.688,.053,.081))
      -.022f*(relief(.476,.129,.028,.018)+relief(.568,.175,.019,.024));
   bx=bx*(1-bz/5.3f)-.119f*f*(by-1.342f);by-=(by-.281f)*bz/5.3f;
   vs.push_back({altar(bx,by,bz),0x15000000U|((4095*i/(w-1))<<12)|(4095*j/(h-1))});
   if(i&&j&&hypotf(v.x,v.y)>.404f)is.insert(is.end(),{a,b,c,a,c,d});
 }
 V A=X*SR,B=UP*SR,K=DN*(-SR);
 auto lr=[](float a){return X*cosf(a)+UP*sinf(a);};
 for(float r:{.390f,.398f,.408f,.428f,.432f,.466f}){
  ring(altar(0,0,.024),X,UP,r*SR,(r==.408f?.010:.0032)*SR,r==.408f?goldleaf:copper,256,8);
 }
 for(int i=0;i<144;i++){
  float a=TAU*i/144;
  V axis=lr(a),right=lr(a+TAU*.25f);
  auto p=altar(0,0,.038)+axis*(.416*SR);
  box(p,axis*(i%6?17:47),right*6,K*.0056,i%6?copper:goldleaf);
  if(i%6==0)bead(p+K*.011,axis*21,right*15,K*.006,shine);
 }
 grid(260,24,sidewall,[&](float u,float v){float a=u*TAU;return altar(0,0,mixv(-.179f,.023f,v))+lr(a)*(SR*(.392+.008*sinf(24*a)*sinf(v*TAU*3)));});
 for(int i=0;i<=6;i++){
  ring(altar(0,0,-.024f*i),X,UP,SR*.385,SR*.0045,i%3?copper:hubLight,240);
 }
 // Two offset rows of hinged, fluted gilt lotus leaves attached to the lip.
 // In the rest pose below they enclose the nave, with one small opening at their tips.
 for(int row=0;row<2;row++)for(int j=0;j<18;j++){
  float a=TAU*(j+.5f*row)/18;
  auto leaf=[&](float u,float v){
   float chord=u*2.f-1.f;
   float w=.59f+.48f*sinf(2.7f*v)-.29f*v;
   float r=.405f-(row?.228f:.342f)*v+chord*chord*.093f*powf(v,3.1f);
   float theta=a+chord*.212f*w+.195f*v*v;
   float relief=.082f+.042f*row+.021f*sinf(v*3.14159f)*(1-chord*chord)+.007f*cosf(chord*11)*sinf(v*3.14159f);
   return altar(r*cosf(theta),r*sinf(theta),relief);
  };
  grid(16,21,row?0x21422e17:0x212b3f3c,leaf);
  for(float u:{.014f,.499f,.986f})for(int t=0;t<17;t++){
   beam(leaf(u,t/17.f)+K*.0034,leaf(u,(t+1)/17.f)+K*.0034,SR*(u==.499f?.0033:.0023),0x22ac753e);
  }
  bead(leaf(.5f,.628f)+K*.008f,lr(a)*24,lr(a+TAU*.25f)*12,K*.0045,0x23cd8132,7);
 }
 // A separate twelve-petal filigree in front of the original shutter.
 // The tips are attached to the same set of moving radial links as the leaves.
 for(int j=0;j<12;j++){
   float angle=TAU*j/12;
   auto floret=[&](float u,float v){
     float s=u*2-1;
     float outline=powf(max(0.f,sinf(3.14159f*v)),.76f);
     float a=angle+.37f*s*outline*(1.17f-.54f*v)+.127f*v;
     float radius=.060f+.203f*v;
     float depth=.147f+.015f*outline*(1.f-s*s)+.0031f*cosf(s*12.56f)*outline;
     return altar(radius*cosf(a),radius*sinf(a),depth);};
   grid(26,27,0x211d3438,floret);
   for(float side:{0.f,.5f,1.f}){
     for(int i=0;i<21;i++){
       float a=i/21.f,b=(i+1)/21.f;
       beam(floret(side,a)+K*.0029,floret(side,b)+K*.0029,(side==.5f?.00162f:.00252f)*SR,0x22a57644);
     }
   }
   auto u=lr(angle+.058f),v=lr(angle+.058f+TAU*.25);
   bead(floret(.5,.48)+K*.0032,u*41,v*17,K*.0036f,0x23d2a55b,10);
   for(int l=0;l<2;l++){
     float r=l?.053f:.065f;
     grid(14,8,l?0x22aa835a:0x22deb071,[&](float x,float y){
         float a=angle+TAU*(x-.5f)/12.f;
         float h=r+cosf(TAU*y)*(l?.0025:.0038);
         return altar(cosf(a)*h,sinf(a)*h,.147f+sinf(TAU*y)*.0042f);});
   }
 }
 buildSeat();
 // Hollow dark stone wall and recessed reveal, an open central shaft straight through to the world.
 grid(312,66,basalt,[&](float u,float v){float a=u*TAU,r=.389+5*v*v;
   float z=-.22-.71*ss(.4,.78,r)+.02*sinf(a*227)+.072*sinf(a*44)*sinf(46*v);
   return altar(r*cosf(a),r*sinf(a),z);});
 // Nested prayer discs. Raised knobs are geometry rather than marks painted on the relief.
 for(float r:{1.41f,1.447f,1.51f,1.58f,1.81f,1.85f,1.94f,2.19f}){
   ring(altar(0,.14,-.73),X,UP,r*SR,SR*(r==1.51f?.063f:.009f),r==1.447f||r==1.85f?goldleaf:copper,272,7);
 }
 for(int i=0;i<108;i++){
  float a=i*TAU/108,rr=1.68f;V u=lr(a),v=lr(a+TAU*.25);
  V p=altar(0,.14,-.66)+u*(rr*SR);
  bead(p,u*(SR*.115),K*.051,v*(.038*SR),i%9?malachite:copper);
  if(i%9==0){ring(p+K*.044,u,v,.072*SR,9,goldleaf,34);bead(p+K*.063,u*31,v*34,K*.012,shine);}
 }
 altarPieces();
 for(int side:{-1,1}){
  for(int j=0;j<12;j++){
   float x=side*ran(1.13,2.18),d=ran(.025,1.85);
   if(fabs(x)<1.35)d-=.38;
   V a=altar(x,ran(.23,1.76),d);
   float w=ran(3.2,10);
   trunk(a,a+B*1.7,w,w*.92,copper,7);
   trunk(a-B*.035,a+B*.041,w*7,w*3,goldleaf,9);
   ring(a-B*.036,X,DN,w*7,w,copper,17);
   bead(a-B*.059,A*.0041,B*.013,K*.004,shine);
  }
 }
 for(int i=0;i<1550;i++){
  V p=altar(ran(-3.54,3.54),ran(-1.39,1.92),ran(.16,3.935));
  if(abs(dot(p-OC,X))<.74*SR&&abs(dot(p-OC,UP))<.76*SR)continue;
  float w=ran(1.7,7.);
  quad(p-X*w,p+UP*2*w,p+X*w,p-UP*2*w,drift);
 }
}
