#include "path.h"
int main(){
 puts("frame,time,x,y,z,fx,fy,fz,bank,hfov,speed,angular_speed,s,d");
 for(int i=0;i<=1800;i++){
  float t=i/30.f;auto a=lens(t),b=lens(t+.0333333f);V q=sd(i==1800?0:t);
  printf("%d,%.6f,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.4f,%.3f,%.2f,%.2f,%.3f,%.3f\n",i,t,a.pos.x,a.pos.y,a.pos.z,a.forward.x,a.forward.y,a.forward.z,a.roll*360/TAU,2*atanf(a.fov)*360/TAU,a.speed,acosf(clamp(dot(a.forward,b.forward),-1.f,1.f))*30*360/TAU,q.x,q.y);
 }
}
