#pragma once
// Lacquer shades, bronze mounts, oxidised iron. All pieces share world coordinates.
constexpr U SILK_LAMP=0x46000000, GILT=0x479f6128, EBONY=0x4837251b, TASSEL=0x49591912, IRON=0x4a463531;
constexpr U TAPER=0x4bcd9352, WICK=0x4cffe8be, CAST=0x4d724c23, BASALT=0x4e364048, JOSS=0x4fbc6a38;
template<class F>void tubing(F fn,float rad0,float rad1,U col,int seg=16,int sides=7){
 V side=perp(fn(.003f)-fn(0));
 U first=vs.size();
 for(int j=0;j<=seg;j++){
  float t=float(j)/seg;
  V tangent=unit(fn(min(1.f,t+.001f))-fn(max(0.f,t-.001f)));
  V a=unit(cross(tangent,side));side=unit(cross(a,tangent));
  V q=fn(t);float r=mixv(rad0,rad1,t);
  for(int k=0;k<sides;k++){
   float ang=TAU*k/sides;
   vs.push_back({q+(side*cosf(ang)+a*sinf(ang))*r,col});
   if(j){U m=first+(j-1)*sides+k,n=first+(j-1)*sides+(k+1)%sides;
    is.insert(is.end(),{m,n,n+sides,m,n+sides,m+sides});}
  }
 }
}
// Individual bamboo facets and ribs are shaded by the unwrapped panel coordinate.
void palaceLamp(V p,float w,float h,int type,int lod=1){
 const int seg=lod==2?12:8;
 const float radius=w*(type==1?.97:1.0);
 const U warmLight=SILK_LAMP+(type==1?0xd78531:type==2?0xf9d595:0xb53013);
 const float step=.5*TAU/seg;
 U first=vs.size();int rows=lod?10:4;
 grid(seg,rows,warmLight,[&](float x,float t){
   float ang=x*TAU+step;
   float y=t*2-1;
   float rr=radius*(1.-(type==1?.166:.389)*powf(fabs(y),2.73));
   return p+V{rr*cosf(ang),h*y,rr*sinf(ang)};
 });
 for(int j=0;j<=rows;j++)for(int k=0;k<=seg;k++){
  vs[first+j*(seg+1)+k].coord={float(k),float(j)/rows,float(type)};
 }
 float rr=radius*(type==1?.84f:.63f);
 for(float side:{1.f,-1.f}){
  V q=p+Y*(side*h);
  trunk(q-Y*(side*h*.065),q+Y*(side*h*.125),rr*1.06f,rr*.81f,EBONY,seg);
  if(lod){
   trunk(q-Y*(side*h*.031),q+Y*(side*h*.008),rr*1.096,rr*1.1,GILT,seg);
   trunk(q+Y*(side*h*.105),q+Y*(side*h*.148),rr*.84,.001,GILT,seg);
  }
 }
 V base=p-Y*(h*1.105f);
 if(lod==2){
   for(int k=0;k<seg;k++){
    float angle=k*TAU/seg+step;
    tubing([&](float t){float y=t*2-1;return p+(X*cosf(angle)+Z*sinf(angle))*(radius*(1.f-(type==1?.166f:.389f)*powf(abs(y),2.73f)))+Y*(y*h);},w*.019,w*.019,EBONY,7,4);
   }
   bead(base-Y*(h*.17),X*(.14*w),Y*(.155*h),Z*(.14*w),GILT,8);
   for(int k=-3;k<=3;k++){
    V tip=base-Y*(h*(.92+.13*cosf(k)))+Z*(.124*h)+X*(k*w*.062);
    trunk(base-Y*(h*.239),tip,.034*w,.057*w,TASSEL,4);
   }
 }else trunk(base,base-Y*(h*.73)+Z*(.12*h),w*.047,w*.154,TASSEL,5);
}
void clink(V centre,V axis,V side,float radius,float half,float gauge,int quality){
 V binormal=unit(cross(axis,side));
 int n=quality*2+2;
 // Long parallel flanks joined by two forged half-circles.
 grid(n,quality>8?10:6,IRON,[&](float a,float b){
  int k=int(roundf(a*n))%n;bool latter=k>quality;
  int j=latter?k-quality-1:k;
  float t=(j/float(quality)+(latter?1.f:0.f))*TAU*.5;
  V out=axis*sinf(t)+side*cosf(t);
  float g=gauge*(1+.041*sinf(6*t+centre.y));
  return centre+axis*(latter?-half:half)+out*(radius+g*cosf(TAU*b))+binormal*(g*sinf(TAU*b));
 });
}
void tether(V p,V q,float r,float sag,bool lock=false){
 auto path=[&](float t){return mixv(p,q,t)-Y*(4*sag*t*(1-t));};
 float arc=0;for(int i=1;i<=36;i++)arc+=len(path(i/36.f)-path((i-1)/36.f));
 int n=max(3,int(roundf(arc/(2.82*r))));
 V side=perp(q-p);float f=0.f;
 for(int k=0;k<n;k++){
   float f1=f+arc/n/max(.2f,len(q-p+Y*(sag*(8*f-4))));
   f1=min(f1,1.f); if(k==n-1)f1=1;
   V u=path(f),v=path(f1);V axis=unit(v-u);
   V secondary=unit(cross(axis,side));
   float phi=(k%2)*TAU*.25f+.33f+.08f*sinf(k*.39f+p.y*.07f);
   clink((u+v)*.5f,axis,side*cosf(phi)+secondary*sinf(phi),r,max(.28f*r,len(v-u)*.5f-.645f*r),.29f*r,r>1.3?13:8);
   f=f1;
 }
 if(lock)for(V b:{p,q}){
  V axis=unit(q-p);
  ring(b,side,axis,r*1.81,r*.52,IRON,28,8);
  trunk(b-side*(3.6*r),b+side*(3.6*r),.41*r,.41*r,CAST,14);
 }
}
