#pragma once
#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <string>
#include <random>
#include <stdexcept>
using namespace std;
constexpr float TAU=6.28318530718f,RAD=960.f,LAP=RAD*TAU;
struct V {
 float x=0,y=0,z=0;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(float q)const{return{x*q,y*q,z*q};}
 V operator/(float q)const{return *this*(1.f/q);}
};
V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a/max(1.e-8f,len(a));}
V Y{0,1,0},X{1,0,0},Z{0,0,1};
V along(float s){return {sinf(s/RAD),0,cosf(s/RAD)};}
V across(float s){return {cosf(s/RAD),0,-sinf(s/RAD)};}
V pt(float s,float d,float h){return across(s)*(d-RAD)+Y*h;}
template<class T>T mixv(T a,T b,float t){return a+(b-a)*t;}
float sat(float t){return max(0.f,min(1.f,t));}
float ss(float a,float b,float x){float u=sat((x-a)/(b-a));return u*u*(3-2*u);}
float bell(float t,float c,float w){return expf(-powf((t-c)/w,2));}
struct Knot{float t,s,d,h,bank,pan,tilt;};
// s arc length around the wheel, d displacement towards its hub, h expressed above the lake.
// Speeds are authored in metres per second, never by holding or resampling pictures.
const Knot keys[]={
{2.65,-1060,-1560,880,-8,0,0},
{3.35,-906,-640,338,-11,0,0},
{3.95,-792,-285,145,-6,0,0},
{4.56,-683,-185,110,9,0,1},
{5.48,-556,-62,78,14,3,5},
{6.51,-490,2,62,4,2,6},
{7.44,-419,19,47,-17,-2,5},
{8.64,-310,-10,32,-10,1,3},
{9.37,-185,-20,27,15,1,1},
{10.05,-24,8,18,19,3,2},
{10.9,118,47,8,-8,-4,3},
{12.05,252,29,5,-13,-1,4},
{13.32,357,-7,7,9,6,5},
{14.65,459,-10,18,10,6,6},
{15.9,542,5,25,2,5,9},
{16.97,629,15,21,-6,3,9},
{17.85,745,-15,9,-12,0,6},
{18.48,910,-36,6,20,2,2},
{19.32,1047,2,8,16,-1,3},
{20.52,1145,31,16,-11,-1,2},
{21.64,1235,17,18,-8,1,0},
{22.63,1345,-8,9,6,2,2},
{23.77,1440,-10,4,12,2,4},
{24.86,1538,16,3,-7,0,4},
{25.86,1621,14,4,-8,1,2},
{27.07,1703,-6,6,-3,0,2},
{28.29,1786,-15,3.2,10,1,4},
{29.14,1892,2,2.2,9,0,3},
{29.77,2040,20,3.8,-12,0,0},
{30.19,2130,18,0,-18,0,-2},
{30.85,2235,-9,-26,-9,2,3},
{31.85,2338,-26,-45,14,3,6},
{32.87,2450,0,-42,12,-3,4},
{34.0,2655,48,-27,-6,-1,5},
{34.91,2786,32,-30,-15,0,5},
{35.96,2935,-24,-20,9,0,3},
{36.96,3100,-33,0,21,1,1},
{37.7,3222,4,9,13,0,2},
{38.8,3342,32,7,-8,-2,3},
{39.79,3434,23,4,-16,-1,4},
{40.71,3546,-9,3.7,6,2,3},
{41.58,3720,-38,6,14,0,1},
{42.69,3880,-6,14,11,0,2},
{43.85,4006,23,24,-11,-2,4},
{45.02,4130,20,29,-18,0,4},
{46.03,4213,-16,20,10,2,6},
{47.25,4303,-25,14,18,1,3},
{48.39,4385,4,16,2,-1,4},
{49.57,4470,14,20,-12,0,2},
{50.74,4566,-7,21,-8,0,2},
{51.56,4678,-14,14,16,-1,0},
{52.5,4895,12,17,-12,-1,1},
{53.15,5048,-49,32,-23,0,0},
{53.81,5140,-236,86,-14,0,0},
{54.55,5240,-590,210,-5,0,0},
{55.5,5350,-878,461,-1,0,0}
};
int idxK(float t){return clamp(int(upper_bound(begin(keys),end(keys),t,[](float a,const Knot& b){return a<b.t;})-keys)-1,0,int(size(keys))-2);}
template<class T,class G> T curve(float t,G get){
 int i=idxK(t), k=max(0,i-1),l=min(int(size(keys))-1,i+2);
 float span=keys[i+1].t-keys[i].t,u=sat((t-keys[i].t)/span);
 T m1=(get(i+1)-get(k))*(span/(keys[i+1].t-keys[k].t)),m2=(get(l)-get(i))*(span/(keys[l].t-keys[i].t));
 return mixv(get(i),get(i+1),u*u*(3-2*u))+(m1*(1-u)-m2*u)*(u*(1-u));
}
V sd(float t){return curve<V>(t,[](int i){auto k=keys[i];return V{k.s,k.d,k.h};});}
V lane(float s){
 float l=keys[0].t,h=keys[size(keys)-1].t;
 for(int i=0;i<19;i++){float m=(l+h)*.5f;if(sd(m).x<s)l=m;else h=m;}
 return sd((l+h)*.5f);
}
V world(V q){return pt(q.x,q.y,q.z);}
struct Ext{float t;V p;};
V planetTrack(float t){
 t=t-floorf(t/60)*60;
 if(t>=3.35f&&t<54.55f)return world(sd(t));
 if(t<4)t+=60;
 static const Ext path[]={
 {53.81,world(sd(53.81))},{54.55,world(sd(54.55))},{55.28,{-1220,427,-1630}},
 {56.17,{-1010,960,-2320}},{57.18,{-405,1590,-3300}},
 {58.36,{87,1980,-3940}},{59.48,{156,2050,-4048}},{60.63,{65,2019,-3996}},
 {61.45,{-180,1790,-3640}},{62.34,{-665,1075,-2500}},
 {62.92,{-900,600,-1685}},{63.35,world(sd(3.35))},{63.95,world(sd(3.95))}};
 int i=1;while(i<int(size(path))-3&&t>path[i+1].t)i++;
 auto a=path[i-1],b=path[i],c=path[i+1],d=path[i+2];
 float span=c.t-b.t,u=sat((t-b.t)/span);
 V m=(c.p-a.p)*(span/(c.t-a.t)),n=(d.p-b.p)*(span/(d.t-b.t));
 if(i==1)m=(world(sd(54.551))-world(sd(54.549)))*(span/.002f);
 if(i==int(size(path))-3)n=(world(sd(3.351))-world(sd(3.349)))*(span/.002f);
 return mixv(b.p,c.p,u*u*(3-2*u))+(m*(1-u)-n*u)*(u*(1-u));
}
// The old fly-through is the inner chamber. Outside it stands one much larger stone.
constexpr float SR=3100.f;
const V DN=unit(V{0,-.48,.87727}), UP=cross(DN,X), OC=V{0,70,-170}-DN*4230;
V altar(float x,float y,float toward=0.f){return OC+(X*x+UP*y-DN*toward)*SR;}
float outerTrack(float t){return max(ss(56.29f,59.38f,t),ss(2.53f,.32f,t));}
V path11(float t){
 t-=floorf(t/60)*60;
 float phase=t>30?t-60:t;
 float e=outerTrack(t);
 return planetTrack(t)+(X*(1020*sinf(phase*1.13f+.19f))+UP*(867-226*sinf(phase*1.37f))-DN*16390)*e;
}
struct Lens{V pos,forward,right,up;float fov,outer,track,wet,speed,roll;};
Lens view11(float t){
 t=t-floorf(t/60)*60;
 V pos=path11(t);
 V vel=(path11(t+.015)-path11(t-.015))/.03f;
 V tr=sd(t),rot=curve<V>(t,[](int i){auto k=keys[i];return V{k.bank,k.pan,k.tilt};})*(TAU/360);
 float ext=max(ss(54.35,57.65,t),ss(3.6,1.2,t));
 V look=unit((path11(t+.41)-path11(t-.214))*.48+(path11(t+.66)-path11(t-.315))*.33+(path11(t+.23)-path11(t-.07))*.19);
 V flat=unit(V{look.x,0,look.z}),side=unit(cross(Y,flat));
 look=unit(look+side*tanf(rot.y)+Y*tanf(rot.z+.122f*bell(t,15.85,1.59)+.065f*bell(t,49.45,1.85)));
 float entry=ss(1.15,3.75,t),exitL=ss(52.12,53.52,t);
 if(t<4.1f){
  V aim=mixv(V{0,80,-440},V{-867,138,-852},ss(.9,2.74,t));
  look=unit(mixv(unit(aim-pos),look,ss(2.93,4.07,t)));
 }
 if(t>52.12f){
  V aim=mixv(V{-895,148,-872},V{0,80,-440},ss(54.1,58.39,t));
  float u=ss(52.55,55.25,t),yaw=mixv(-1.35f,.52f,u),pitch=.23f-.5f*u;
  V target=unit(mixv(unit(V{sinf(yaw),pitch,cosf(yaw)}),unit(aim-pos),ss(55,56.5,t)));
  look=unit(mixv(look,target,exitL));
 }
 float e=outerTrack(t);
 if(e>0){
   float lift=.424f*ss(.11,.88,e)+.476f*bell(t,58.33,.506f);
   V go=unit(altar(.065*bell(t,58.41,.72),lift,-.2f)-pos);
   look=unit(mixv(look,go,ss(.097,.527,e)));
 }
 float roll=rot.x*.81f*min(entry,1-ss(53.5,56.88,t))+.015f*sinf(t*TAU/60);
 // Let the distant mountain come into focus through the mouth of the inner wheel.
 float valley=ss(3.57f,4.37f,t)*(1-ss(6.38f,8.16f,t));
 if(valley>0){
   V centre=mixv(V{-745,91,-315},V{-768,124,-323},ss(4.43,5.97,t));
   centre=mixv(centre,V{-820,75,-347},ss(5.92,7.33,t));
   V toward=unit(mixv(unit(centre-pos),unit(V{.215,.103,1}),ss(6.09,7.09,t)));
   look=unit(mixv(look,toward,valley));
   roll*=1-.74f*valley;
 }
 V x=unit(cross(Y,look)),y=cross(look,x);
 float speed=len(vel);
 float fov=mixv(.632,1.008+.128*ss(84,219,speed),min(ss(1.16,3.93,t),1-ss(53.72,58.34,t)));
 fov=mixv(fov,.79f+.218f*ss(4.69,6.82,t),ss(3.85,4.46,t)*(1-ss(6.95,8.62,t)));
 float wet=(1-ss(-2.9f,2.9f,pos.y))*ss(28,30,t)*(1-ss(37,38,t));
 return {pos,look,x*cosf(roll)+y*sinf(roll),y*cosf(roll)-x*sinf(roll),fov,ext,tr.x,wet,speed,roll};
}
#include "descent.h"
