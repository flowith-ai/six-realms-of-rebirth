#pragma once
#include "../camera/path.h"
#include <fstream>
#include <map>
using U=uint32_t;
enum Kind{Stone=0,Lamp=1,Water=2,Roof=3,Tile=4,Relief=5,Bronze=6,Ash=7,Silk=8,Lava=9,Spray=10,Scale=11,Cloud=12,Dust=13,Vine=14,Flame=15,Side=16,Window=17};
U col(U rgb,Kind m=Stone){return rgb|(U(m)<<24);}
U tint(U c,float f){auto n=[=](U ch){return (U)min(255.f,(ch&255)*f);};return (c&0xff000000)|(n(c>>16)<<16)|(n(c>>8)<<8)|n(c);}
const U shale=col(0x47494b),dark=col(0x292427),warm=col(0x834429),ash=col(0x514545),tile=col(0x293a40,Roof),gilt=col(0xd19a55,Bronze),bronze=col(0x957353,Bronze),gold=col(0xffb85b,Lamp),paper=col(0xee752c,Lamp),pearl=col(0xffefbd,Lamp),rubric=col(0x8b231c,Silk),fire=col(0xff4509,Lamp);
mt19937 rng(913719);
float ran(float a=0,float b=1){return a+(b-a)*((rng()>>8)/16777216.f);}
float sign(){return rng()%2?1.f:-1.f;}
struct Vertex{V p;U c; V coord{};U normal=0;};
struct Batch{V loc;float rad,limit;U start,end;};
vector<Vertex> vs;vector<U> is;vector<Batch> batches;
// Keep the random sequence stable when replacing a collection in a populated world.
struct Dressing{
 size_t vertices=vs.size(),index=is.size(),groupCount=batches.size();
 void omit(bool discard){
  if(!discard)return;
  vs.resize(vertices);is.resize(index);batches.resize(groupCount);
 }
};
void group(V loc={},float rad=9999,float limit=99999){
 if(batches.size())batches.back().end=is.size();
 batches.push_back({loc,rad,limit,U(is.size()),0});
}
void tri(V a,V b,V c,U m){U i=vs.size();vs.insert(vs.end(),{{a,m},{b,m},{c,m}});is.insert(is.end(),{i,i+1,i+2});}
void quad(V a,V b,V c,V d,U m){U i=vs.size();vs.insert(vs.end(),{{a,m},{b,m},{c,m},{d,m}});is.insert(is.end(),{i,i+1,i+2,i,i+2,i+3});}
template<class F> void grid(int cols,int rows,U m,F f){
 U i=vs.size();
 for(int j=0;j<=rows;j++)for(int k=0;k<=cols;k++){
  vs.push_back({f(k/float(cols),j/float(rows)),m});
  if(j&&k){U a=i+j*(cols+1)+k,b=a-1,c=a-cols-2,d=c+1;is.insert(is.end(),{a,b,c,a,c,d});}
 }
}
void box(V p,V a,V b,V c,U m){
 U o=vs.size();for(int i=0;i<8;i++)vs.push_back({p+a*(i&1?1:-1)+b*(i&2?1:-1)+c*(i&4?1:-1),m});
 static const int idx[]={0,1,3,0,3,2,4,5,7,4,7,6,0,4,6,0,6,2,1,5,7,1,7,3,0,1,5,0,5,4,2,3,7,2,7,6};
 for(int i:idx)is.push_back(o+i);
}
V perp(V a){return unit(cross(a,abs(a.y)<.88f?Y:Z));}
void beam(V a,V b,float r,U c){V x=perp(b-a)*r;box((a+b)*.5,x,unit(cross(b-a,x))*r,(b-a)*.5,c);}
void trunk(V a,V b,float ra,float rb,U c,int n=9){
 V x=perp(b-a),y=unit(cross(x,b-a));
 grid(n,1,c,[&](float u,float v){u*=TAU;return mixv(a,b,v)+(x*cosf(u)+y*sinf(u))*mixv(ra,rb,v);});
}
void bead(V p,V a,V b,V c,U m,int n=8){
 grid(n,n/2,m,[&](float u,float v){v=(v-.5f)*TAU/2;u*=TAU;return p+(a*cosf(u)+c*sinf(u))*cosf(v)+b*sinf(v);});
}
void ring(V o,V a,V b,float r,float w,U c,int n=80,int crossN=5){
 V k=unit(cross(a,b));
 grid(n,crossN,c,[&](float u,float v){u*=TAU;v*=TAU;return o+(a*cosf(u)+b*sinf(u))*(r+w*cosf(v))+k*(w*sinf(v));});
}
#include "craft.h"
void chains(V p,V q,float width,float sag){tether(p,q,width,sag,width>1.3);}
void scroll(V a,V b,float sag,int n,bool flags=false,float size=1.f){
 V right=unit(b-a);auto curve=[&](float f){return mixv(a,b,f)-Y*(4*f*(1-f)*sag);};
 for(int i=1;i<=n;i++){
  float u=(i-.5)/n;V p=curve(u);beam(curve((i-1.f)/n),curve(i/float(n)),size*.028,dark);
  float h=size*ran(.8,1.5);
  if(flags){V tip=p-Y*h+Z*(h*.28f);quad(p-right*(h*.27),p+right*(h*.27),tip+right*(h*.16),tip-right*(h*.27),i%5?rubric:col(0xd1be99,Silk));}
  else if(i%2==0){float drop=h*.39f+.59f*size;beam(p,p-Y*drop,.014*size,EBONY);palaceLamp(p-Y*(drop+.39f*size),size*(i%4?.297f:.32f),size*.396,(i+int(p.z))%3?0:2,n>12?2:1);}
 }
}
void spire(V p,float rad,float h,int n=10,U m=shale,float top=.48f){
 float twist=ran(0,6),u=ran(.24,.47),ox=ran(-.13,.13);
 // Advance the legacy generator to keep subsequent bridge and mast positions fixed.
 for(int j=0;j<(n*2+1)*14*2;j++)rng();
 const bool nearTower=m==0x3a3232 && fabs(hypotf(p.x,p.z)-960.f)<65.f;
 const int steps=nearTower?118:n>=13?48:31;
 if((m>>24)==0)m=(m&0xffffff)|0x5b000000;
 grid(nearTower?84:n*3+4,steps,m,[&](float a,float v){
   float ang=a*TAU;
   float t=ang+twist;
   float fissure=.074f*sinf(11*t+v*2)+.04f*sinf(16*t-3.1f*v)+.039f*cosf(7*t+1.5*v);
   float bench=.047f*sinf(79*v+twist+.91f*cosf(ang))+.03f*cosf(63*v+sin(ang*3)*1.23f);
   float rr=rad*mixv(1.2f,top,powf(v,2.7f))*(1+u*.537f*sinf(5*ang+twist+.4f*v)+.13f*cosf(ang*3+twist+v*3)+fissure+bench);
   if(nearTower){
     float flutes=.018f*cosf(25*ang+1.5f*v+twist)+.013f*sinf(37*ang+v*4);
     rr*=1+flutes+.027f*cosf(155*v+twist+3*sinf(ang*5))+.011f*sinf(252*v+7*cosf(8*ang));
   }
   rr*=1-ss(.948f,1.f,v);
   float y=v+.03f*(sin(3*ang+twist+v)+.16f*cosf(8*t-v*31))*v*(1-ss(.92f,1.f,v));
   return p+V{rr*cosf(ang)+v*ox*rad,h*y,rr*sinf(ang)};
 });
}
void cloth(V p,V x,float w,float h){
 grid(3,12,rubric,[&](float u,float v){return p+x*((u-.5f)*w+v*v*w*.57f)-Y*(v*h)+unit(cross(x,Y))*(w*v*(.56f+.35f*sinf(12*v+2*u+p.z)));});
}
void roof(V p,V a,V b,float w,float d,float h,U c,int detail){
 for(int i=0;i<4;i++){
  V x=i%2?b:a,z=(i%2?a:b)*(i<2?1:-1);
  float ww=i%2?d:w,dd=i%2?w:d;
  auto point=[=](float u,float v){float q=u*2-1;return p+x*(ww*q*(1-v*.83f))+z*(dd*(1-v*.83f))+Y*(h*(v*v*.67f+.33f*v+powf(fabsf(q),4)*.26f*(1-v)));};
  grid(detail?8:4,detail?3:2,c,point);
  if(detail){
   for(int k=0;k<6;k++)beam(point(k/6.f,0),point((k+1)/6.f,0),.017*w,bronze);
   V ip=point(1,0);
   beam(ip,ip+(x+z)*(.045*w)+Y*(h*.22),.026*w,gilt);
   if(detail==2)for(int j=0;j<3;j++)beam(point(1,j/3.f),point(1,(j+1)/3.f),w*.024,gilt);
  }
 }
}
void temple(V p,V x,float base,int floors,int detail,bool house=false){
 V z=cross(x,Y);float w=base,d=w*(house?.55f:.89f);
 box(p+Y*(base*.112f),x*(w*.82f),Y*(base*.12f),z*(d*.83f),shale);
 p=p+Y*(base*.228f);
 for(int i=0;i<floors;i++){
  float h=w*(house?.64f:.542f),rh=w*((i+1==floors)?.691f:.37f);
  box(p+Y*(h*.49),x*(w*.57),Y*(h*.54),z*(d*.56),tint(warm,ran(.54,1)));
  if(detail){
   box(p+Y*(h*.127),x*(w*.72),Y*(h*.052),z*(d*.71),dark);
   for(int j=0;j<4;j++){
    V axis=j%2?z:x,facing=(j%2?x:z)*(j<2?1:-1);float length=j%2?d:w;
    V ctr=p+facing*((j%2?w:d)*.579f);
    int n=detail>1?7:4;
    for(int k=0;k<n;k++){
     float u=((k+.5)/n-.5)*1.06;
     bool lit=ran()<(house?.56:.32);
     box(ctr+axis*(length*u)+Y*(h*.5),axis*(length*.402f/n),Y*(h*.219),facing*.036,lit?col(0xffcf9f,Window):dark);
    }
    for(int k=-1;k<2;k++){
     V q=ctr+axis*(length*.615f*k)+facing*(w*.046);
     beam(q,q+Y*h,w*.025,0x462521);
     if(detail>1&&k!=0){V t=q+Y*(h*.62)+facing*(.075f*w);beam(t+Y*(h*.09),t+Y*(h*.37),.015f,EBONY);palaceLamp(t,.053f*w,.093f*w,1,0);}
    }
   }
  }else box(p+Y*(h*.5),x*(w*.58),Y*(h*.096),z*(d*.572),ran()<.48?col(0xd0945c,Window):dark);
  p=p+Y*h;roof(p,x,z,w,d,rh,ran()<.86?tile:col(0x66533c,Roof),detail);p=p+Y*(rh*.67);w*=.899;d*=.899;
 }
 trunk(p,p+Y*(w*1.63),w*.093f,w*.009,gilt,6);
 if(detail)for(int k=0;k<4;k++)bead(p+Y*(w*(.46f+.24f*k)),X*(w*.12),Y*(w*.088),Z*(w*.12),gilt,6);
}
void gateway(V p,V x,float half,float h,int tier=1){
 V z=cross(x,Y);float w=half;
 for(int i:{-1,1}){
  V a=p+x*(w*i);
  trunk(a-Y*22,a+Y*h,w*.112,w*.083,0x743120,12);
  for(float q:{.05f,.16f,.89f})trunk(a+Y*(h*q),a+Y*(h*q+w*.094f),w*.143,w*.143,bronze);
  V b=a+x*(w*.4f*i);
  trunk(b-Y*22,b+Y*(h*.88f),w*.055,w*.043,0x51271b);
  cloth(b+Y*(h*.845),x,w*.38,h*.76);
 }
 for(float q:{.82f,.99f})box(p+Y*(h*q),x*(w*1.67),Y*(w*.076),z*(w*.106),q>.9?gilt:0x4f2410);
 roof(p+Y*h,x,z,1.81*w,.57*w,.534*w,tile,2);
 if(tier>0)temple(p+Y*(h+.17*w),x,w*.91,tier,1,true);
 for(int i:{-1,1}){
  V o=p+Y*(h*.716)+x*(w*.838*i);
  palaceLamp(o,w*.09,w*.155,2,1);
 }
}
#include "dressing.h"
void meshFile(string name,V p,V a,V b,V c){
 ifstream input("assets/"+name+".bin",ios::binary);if(!input)throw runtime_error("missing geometry");
 int head[3];U m[]={0x635759,bronze,gilt,0x221d24,rubric,bronze,0xdaa879,fire,0x2c211d};
 while(input.read((char*)head,12)){
  int n=head[1],k=head[2];U off=vs.size();
  vector<V> ps(n);input.read((char*)ps.data(),n*12);
  U surface=m[head[0]];
  if(head[0]==0)surface=name=="rahu"?0x1d645759:0x1e454856;
  if(name=="guardians"&&head[0]==7)surface=0x1fff8221;
  for(auto v:ps)vs.push_back({p+a*v.x+b*v.y+c*v.z,surface});
  size_t i=is.size();is.resize(i+k);input.read((char*)&is[i],k*4);
  for(;i<is.size();i++)is[i]+=off;
 }
}

// One compact prototype per design. Expand only for the nearby route.
void reuse(const string& name,V p,V a,V b,V c,float tintFactor=1){
 struct Prototype{vector<Vertex> v;vector<U> faces;};
 static map<string,Prototype> all;
 auto& asset=all[name];
 if(asset.v.empty()){
  ifstream f("assets/"+name+".bin",ios::binary);
  if(!f)throw runtime_error("missing "+name);
  U head[3];
  while(f.read((char*)head,12)){
   U color=head[0],n=head[1],nt=head[2];
   if(color==0x1fa4d16 && (name=="tower"|| name=="longhouse"))color=0x49000000|0xb44b22;
   if(n>2000000||nt>2000000)throw runtime_error("invalid mesh");
   vector<V> points(n);f.read((char*)points.data(),n*12);
   U start=asset.v.size();
   if((name.find("ship")==0 || name=="longhouse"||name=="tower") && (color==0x5e3926||color==0x231e20||color==0x932714))color=col(color,Kind(67));
   for(auto v:points)asset.v.push_back({v,color});
   size_t at=asset.faces.size();asset.faces.resize(at+nt*3);f.read((char*)&asset.faces[at],nt*12);
   if(!f)throw runtime_error("truncated asset");
   for(;at<asset.faces.size();++at){
    if(asset.faces[at]>=n)throw runtime_error("invalid index");
    asset.faces[at]+=start;
   }
  }
 }
 U off=vs.size();
 for(auto& vert:asset.v){
  auto v=vert.p;
  if(name=="summit" && (vert.c>>24)==37){
    float x=v.x,y=v.y,z=v.z;
    float lip=1.f-.62f*bell(x,-172,79)-.42f*bell(x,-487,24);
    float cranny=4.4f*sinf(.13*x+.023*z)+3.53f*sinf(x*.051f-.014f*z)+1.16f*cosf(x*.43f+y*.21f);
    float band=4.2f*cosf(.093*z+x*.02)+2.16f*sinf(.24*z+.045*x+sin(y*.13));
    float mask=ss(-684,-420,y)*(1-ss(90,250,y))*ss(-662,-518,x);
    v.y+=mask*lip*(cranny+band);
    v.x+=mask*lip*2*sinf(.07f*y+z*.051f);
  }
  vs.push_back({p+a*v.x+b*v.y+c*v.z,tint(vert.c,tintFactor)});
 }
 for(auto i:asset.faces)is.push_back(off+i);
}
