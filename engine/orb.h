#pragma once
// A gilded openwork crown caps each world. Viewed edge-on these are bridges and vanishing lintels.
size_t arcBatch;
void orb(){
 arcBatch=batches.size();
 group();
 for(int k=0;k<6;k++){
  float s=-900+LAP*k/6; V x=across(s),z=along(s);
  auto arc=[&](float u,float m){
   float r=1560-1430*u;
   return x*(-r)+z*m+Y*(29+170*powf(sinf(u*3.141592f),.8)+158*u*u*u*u);
  };
  for(float m:{-14.f,0.f,14.f}){
   V last=arc(0,m);
   for(int i=1;i<=60;i++){
    V cur=arc(i/60.f,m);
    int n=k==0?2:3;
    beam(last,cur,m==0?6.22:3.63,m==0?0x24ffb85b:0x24af8053);
    if(i%5==0&&m==0){bead(cur,x*10,Y*11,z*11,gold);beam(arc(i/60.f,-16),arc(i/60.f,16),3,gilt);}
    last=cur;
   }
  }
  V med=arc(.048f,0);
  ring(med,x,z,74,9,gilt,68);ring(med,x,z,61,3,gold);
  for(int n=0;n<12;n++){
   V b=x*cosf(n*TAU/12)+z*sinf(n*TAU/12);
   bead(med+b*45,b*17,Y*7,cross(b,Y)*5,n%2?bronze:gold);
  }
  for(int m=0;m<4;m++){
   V a=arc(.13f+.101f*m,0);if(k!=0&&fabsf(1560-1430*(.13f+.101f*m)-RAD)>118)trunk(a-Y*a.y,a,7,3.4,bronze);
  }
 }
 ring(Y*233,X,Z,266,5.1,gold,192);ring(Y*243,X,Z,245,5,gilt,192);
 for(int i=0;i<36;i++){
  V lt=across(i*LAP/36);V at=lt*264;
  trunk(at+Y*171,at+Y*260,4,1.4,gilt,6);
  if(i%2==0)temple(lt*220+Y*156,cross(lt,Y),13,5,0);
 }
 for(float r:{1570.f,1587.f,1612.f})ring(Y*(-21),X,Z,r,r==1587?3:1.85,r==1587?gold:bronze,432,4);
 for(int i=0;i<288;i++){
  float s=i*LAP/288;V a=across(s),b=along(s);
  V p=a*(-1587)-Y*20;
  box(p,a*(i%4?17:38),Y*4,b*4.1,i%4?bronze:gold);
 }
 // Lantern alleys, floating ash and needle-like falls along the peaks.
 for(int j=0;j<56;j++){
  Dressing extras;float s=ran(-592,112);Station a(s);float d=sign()*ran(27,113);
  V b=a(d,-11);group(b,177,1300);
  float h=ran(64,126);
  spire(b,11,h,16,0x4f5047,.78);temple(b+Y*(h-1),a.x,5.6,3,1);
  for(int i=0;i<5;i++){
   V c=b-a.x*(d>0?7:-7)+a.z*(ran(-4,4));
   float skew=ran(.7,2.1),w=ran(.24,1.27);
   grid(2,16,col(0xa4cdd6,Spray),[&](float u,float v){return c+a.x*((d>0?-1:1)*(skew*(3.9f*sqrtf(v)+5.5f*v)))+Y*(h*(1-v))+a.z*((u-.5f)*w*(1+v*4)+ran(-.15,.15));});
  }
  extras.omit(s<-118);
 }
 for(int k=0;k<240;k++){
  float s=ran(1122,2108);Station a(s);V b=a(sign()*ran(14,93),ran(15,96));
  group(b,5,380);if(k%3==0)palaceLamp(b,.58,.83,2,0);
 }
 for(int k=0;k<40;k++){
  float s=ran(3080,4020);Station a(s);float h=ran(6,12),sign1=sign();
  V b=a(sign1*ran(8.3,19.5));group(b,28,660);hungry(b,h,a.x*(-sign1));
 }
}
