#pragma once
// A feather strip bends in flight. Only the pinion tips carry the full flap.
void crane(float t, float lateral,float lift,float len, float yaw, float phase){
 t=roundf(t*20.f)/20.f;
 auto lensHere=lens(t);
 V z=unit(lensHere.forward-Y*lensHere.forward.y);
 V x=cross(Y,z);
 V p=lensHere.pos+x*lateral+Y*lift;
 z=unit(z+x*yaw-Y*.092f);x=unit(cross(Y,z));
 group(p,66,467);
 int f=roundf(t*20),j=roundf(255*phase);
 auto tag=[&](int m,float spread=0.f){return (m<<24)|(f<<16)|(U(roundf(255*spread))<<8)|j;};
 U bone=tag(18),black=tag(19),red=tag(20);
 bead(p,x*(.112*len),Y*(.121*len),z*(.363*len),bone,12);
 V neck=p+z*(.183*len)+Y*(.021*len),head=p+z*(.72*len)+Y*(.105*len);
 trunk(neck,head,.057*len,.034*len,black);
 bead(head,x*(.057*len),Y*(.055*len),z*(.08*len),bone,10);
 bead(head+Y*(.04*len),x*(.033*len),Y*(.027*len),z*(.042*len),red);
 trunk(head+z*(.056*len),head+z*(.244*len),.027*len,.003*len,black,7);
 for(int side:{-1,1}){
  V axis=x*side;
  V h=p+axis*(.041*len)-Y*(.064*len);
  trunk(h,h-z*(.71*len)-Y*(.056*len),len*.016,len*.007,black,6);
  tri(p+axis*(.090*len),p-z*(.48*len)+axis*(.14*len),p-z*(.433*len),black);
  auto tip=[&](float u,float v){
   float ff=max(0.f,(u-.62f)*2.63f);
   return p+axis*(len*u)+Y*(len*(.125f*sinf(u*3.14f)+v*.035f))+
    z*(len*(.156f+.081f*sinf(4.f*u)-.103f*ff*ff-v*(.403f-.112f*u-.208f*ff*ff)));
  };
  for(int i=0;i<16;i++){
   float u=i/16.f,a=(i+1)/16.f;
   U b=vs.size();
   for(float r:{u,a}){
    vs.push_back({tip(r,0),tag(18,r)});vs.push_back({tip(r,.55f),tag(18,r)});
    vs.push_back({tip(r,.55f),tag(19,r)});vs.push_back({tip(r,1.f)-z*(len*(i%2?.024:.014)),tag(19,r)});
   }
   is.insert(is.end(),{b,b+1,b+4,b+4,b+1,b+5,b+2,b+3,b+6,b+6,b+3,b+7});
   if(i>=10){
    b=vs.size();V end=tip(a,1)+axis*(len*.149)-z*(len*.115);
    vs.push_back({tip(u,.61),tag(19,u)});vs.push_back({tip(a,.72),tag(19,a)});vs.push_back({end,tag(19,a)});
    is.insert(is.end(),{b,b+1,b+2});
   }
  }
 }
}
void flock(){
 for(auto t:{5.26f,6.93f,9.99f}){
  for(int i=-6;i<=6;i++){
   int side=i<0?-1:1;
   auto tm=t+ran(-.085,.085)-.048f*abs(i);
   float dx=side*(abs(i)*3.94f+ran(.46,1.22));
   crane(tm,dx,ran(3.4,7.4)+.43*abs(i),ran(1.23,1.94),ran(-.28,.24),ran());
  }
 }
 for(int i=0;i<34;i++)crane(ran(6.56,7.74),ran(-26.f,25.f),ran(13,22),ran(1.14,1.58),-.23,ran());
}
