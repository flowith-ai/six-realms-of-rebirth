#pragma once
// The bridge, terrain, occupation of the outer wheel and the R11 sound mix
// stay in the original coordinate frame. Only the camera and near birds change.
constexpr float IN=3.95f, OUT=8.26f;
struct Span {float t;V p,m;};
V hermite(float x,float span,V a,V b,V ma,V mb){
 return mixv(a,b,x*x*(3-2*x)) + (ma*(1-x)-mb*x)*(span*x*(1-x));
}
V baseSlope(float t){return (path11(t+.005f)-path11(t-.005f))/.01f;}
V xyz(float t){
 if(t<=IN||t>=OUT)return path11(t);
 static const Span marks[]={
 {IN,path11(IN),baseSlope(IN)},
 {4.28,{-833,136,-787},{25,123,332}},
 {4.94,{-809,276,-631},{44,229,155}},
 {5.45,{-790,361,-580},{26,68,53}},
 {5.87,{-780,371,-564},{17,1,23}},
 {6.20,{-775,370,-551},{12,-13,65}},
 {6.62,{-774,327,-483},{-7,-201,188}},
 {7.05,{-789,204,-410},{-69,-358,94}},
 {7.41,{-822,93,-394},{-105,-210,31}},
 {7.83,{-866,43,-378},{-80,-30,60}},
 {OUT,path11(OUT),baseSlope(OUT)}
 };
 int i=0;while(t>marks[i+1].t)i++;
 auto a=marks[i],b=marks[i+1];float span=b.t-a.t;
 return hermite((t-a.t)/span,span,a.p,b.p,a.m,b.m);
}
struct Swing{float t;V angles;float fov;};
Lens lens(float t){
 auto l=view11(t);
 if(t<=IN||t>=OUT)return l;
 V p=xyz(t);
 static const Swing moves[]={
 {3.60,{9,-23,-6},95},
 {3.95,{5,-12,-3},96},
 {4.34,{10,-3,-1},80},
 {4.87,{9,-19,3},74},
 {5.48,{5,-33.5,2},72},
 {5.94,{2,-35,1},71},
 {6.22,{0,-37,0},72},
 {6.64,{-3,-50,-5},83},
 {7.03,{-12,-66,-14},94},
 {7.32,{-20,-54,-19},98},
 {7.82,{-33,-14,-15},94},
 {8.26,{-36,-1,-11},91},
 {8.53,{-28,0,-8},92}
 };
 int i=1;while(t>moves[i+1].t)i++;
 auto a=moves[i-1],b=moves[i],c=moves[i+1],d=moves[i+2];
 float w=c.t-b.t,u=(t-b.t)/w;
 V v=hermite(u,w,b.angles,c.angles,(c.angles-a.angles)/(c.t-a.t),(d.angles-b.angles)/(d.t-b.t))*(TAU/360);
 float f=hermite(u,w,X*b.fov,X*c.fov,X*((c.fov-a.fov)/(c.t-a.t)),X*((d.fov-b.fov)/(d.t-b.t))).x;
 float blend=ss(IN,4.36f,t)*(1-ss(7.83f,OUT,t));
 V look=unit(mixv(l.forward,V{sinf(v.x)*cosf(v.y),sinf(v.y),cosf(v.x)*cosf(v.y)},blend));
 float roll=mixv(l.roll,v.z,blend);
 V x=unit(cross(Y,look)),y=cross(look,x);
 return {p,look,x*cosf(roll)+y*sinf(roll),y*cosf(roll)-x*sinf(roll),mixv(l.fov,tanf(f*TAU/720),blend),l.outer,l.track,l.wet,len((xyz(t+.015f)-xyz(t-.015f))/.03f),roll};
}
