#pragma once
#include <functional>
// Preserve the imported normal and the UV pair across material boundaries.
// A per-vertex rest coordinate drives joint deformation without a texture swim.
U encodeNormal(V n){
 n=unit(n);auto axis=[](float a)->U{return U(511.5f+511.4f*a+.5f);};
 return axis(n.x)|(axis(n.y)<<10)|(axis(n.z)<<20);
}
struct Corner{V p,n;float u,v,slot;};
struct Source{vector<Corner> data;vector<U> topology;vector<float> occlusion;int layer=-1;};
Source& specimen(const string& name){
 static map<string,Source> bank;
 auto &src=bank[name];if(!src.data.empty())return src;
 bool native=name=="face"||name=="fish"||name=="skull";
 ifstream f("assets/"+name+(native?".geo":".piece"),ios::binary);
 if(!f)throw runtime_error("asset absent "+name);
 U count,total;f.read((char*)&count,4);f.read((char*)&total,4);
 if(count>2500000||total>6000000)throw runtime_error("bad dimensions");
 src.data.resize(count);src.topology.resize(total);
 if(native){for(auto& v:src.data){float d[12];f.read((char*)d,48);v={{d[0],d[1],d[2]},{d[3],d[4],d[5]},d[6],d[7],0};}}
 else{
  static_assert(sizeof(Corner)==36);
  f.read((char*)src.data.data(),sizeof(Corner)*count);
  ifstream layout("assets/bindings");string id;int offset;
  while(layout>>id>>offset)if(name==id){src.layer=offset;break;}
  if(src.layer<0)throw runtime_error("missing layers "+name);
 }
 f.read((char*)src.topology.data(),total*4);
 if(!f||*max_element(src.topology.begin(),src.topology.end())>=count)throw runtime_error("invalid mesh");
 ifstream vis("assets/"+name+".shadow",ios::binary);
 if(vis){src.occlusion.resize(count);vis.read((char*)src.occlusion.data(),count*4);if(!vis)throw runtime_error("occlusion");}
 return src;
}
void piece(const string &name,U mat,V p,V x,V y,V z,float phase=0,function<bool(Corner&)> pose=nullptr){
 auto& src=specimen(name);
 U start=vs.size();
 V nx=x/max(1e-10f,dot(x,x)),ny=y/max(1e-10f,dot(y,y)),nz=z/max(1e-10f,dot(z,z));
 for(auto v:src.data){
  bool ok=!pose||pose(v); V r=v.p;
  U tag=((mat<<24)|((U(src.layer+v.slot)&255)<<16)|(U(phase*8192)&65535));
  float along=(mat==53?r.z:mat==54?-r.x:mat==55?-r.z:r.y);
  if(!src.occlusion.empty())along=src.occlusion[vs.size()-start];
  vs.push_back({p+x*r.x+y*r.y+z*r.z,ok?tag:0,{v.u,v.v,along},encodeNormal(nx*v.n.x+ny*v.n.y+nz*v.n.z)});
 }
 for(U j=0;j<src.topology.size();j+=3){
  U a=src.topology[j]+start,b=src.topology[j+1]+start,c=src.topology[j+2]+start;
  if(pose&&(!vs[a].c||!vs[b].c||!vs[c].c))continue;
  is.insert(is.end(),{a,b,c});
 }
}
void taper(V s,V t,V across,V depth,float w,float v,U color,int n=14){
 grid(n,5,color,[&](float a,float b){float u=a*TAU;return mixv(s,t,b)+(across*cosf(u)+depth*sinf(u))*(mixv(w,v,b)*(1+.045f*cosf(8*u+b)));});
}
void pilgrim(V p,V x,V y,V z,float h,int pose){
 x=x*h;y=y*h;z=z*h;V f=p+y*.81f+z*.05f;
 U robe=pose==0?0x223337:pose==1?0x603527:0x483f38;
 V head=p+y*.944f+z*.081f;
 piece("face",59,head,x,y,z,0,[](Corner& a){a.p.y-=.935f;a.p.z+=.026f;return a.p.y>-.108f;});
 bead(head+y*.024f-z*.022f,x*.069,y*.079,z*.072,dark,12);
 bead(head+y*.1f-z*.02f,x*.029,y*.024,z*.029,dark,9);
 V waist=p+y*.52f;
 taper(p+y*.024f,waist,x,z,.182,.109,robe);
 taper(waist,f,x,z,.106,.119,robe);
 taper(waist,waist+y*.046,x,z,.119,.119,0x3c2521);
 for(float j:{-1.f,1.f}){
  V shoulder=f+x*(.107*j),elbow=waist+x*(.16*j)+y*(.113+.054*pose)+z*.088;
  V hand=waist+x*(.065*j)+y*(.24+.019*j-.056*pose)+z*.248f;
  if(pose==2&&j>0)hand=elbow+z*.211f-y*.113f;
  trunk(shoulder,elbow,.073*h,.056*h,robe);
  trunk(elbow,hand,.083*h,.045*h,robe);
  bead(hand,x*.025,y*.033,z*.048,0xaf7553);
  beam(f+x*(.058*j),waist+x*(-.08*j)+z*.103,.013*h,0x927553);
 }
 if(pose!=2){
  V hand=waist+y*(.24-.056*pose)+z*.261;
  bead(hand,x*.061,y*.077,z*.062,gold,10);
  ring(hand+y*.065,unit(x),unit(z),.046*h,.006*h,bronze);
 }
}
