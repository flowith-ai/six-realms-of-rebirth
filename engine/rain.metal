#include <metal_stdlib>
using namespace metal;
struct Push{float4 p,r,u,f,pp,pr,pu,pf,meta,realm,sun,sky,dusk,fog,gate;};
struct Vertex{packed_float3 p; uint color; packed_float3 aux;uint packedN;};
struct Out{float4 pos[[position]];float3 world;float3 rgb;uint kind[[flat]];float3 extra;float3 norm;uint info[[flat]];uint id[[flat]];};
constexpr sampler sam(coord::normalized,filter::linear,mip_filter::linear,address::clamp_to_edge);
float hash(float2 p){
 float3 q=fract(p.xyx*float3(.1031,.1030,.0973));
 q+=dot(q,q.yzx+33.33);
 return fract((q.x+q.y)*q.z);
}
float n2(float2 q){
 float2 i=floor(q),f=fract(q);f=f*f*(3-2*f);
 return mix(mix(hash(i),hash(i+float2(1,0)),f.x),mix(hash(i+float2(0,1)),hash(i+1),f.x),f.y);
}
float fb(float2 q){
 float v=0,amp=.532;
 for(int i=0;i<5;i++){v+=amp*n2(q);q=float2(1.69*q.x-1.27*q.y,1.27*q.x+1.69*q.y)+.94;amp*=.483;}
 return v;
}
// STUDIO
// MODULE lake
// MODULE craft
float3 camray(float2 uv,constant Push &a){return a.f.xyz+a.r.xyz*((uv.x-.5)*2*a.p.w)+a.u.xyz*((.5-uv.y)*2*a.p.w/a.r.w);}
float3 starfield(float3 ray){
 float2 p=ray.xy/max(.01,ray.z);
 float n=fb(2.1*p+float2(4.7,6.2));
 float m=fb(p*6.5+n);
 float galaxy=pow(saturate(1.0-abs(p.y-.41*p.x+.59+(.5-n)*1.29)),3.0);
 float3 outc=mix(float3(.0006,.0015,.0035),float3(.015,.031,.056),n);
 outc+=float3(.099,.132,.183)*pow(m,2.1);
 outc+=galaxy*(.31+.88*m)*pow(n,2.3)*mix(float3(.461,.335,.248),float3(.052,.157,.401),m);
 outc+=pow(m,5.0)*float3(.36,.22,.14);
 for(int j=0;j<3;j++){
  float2 grid=p*(185.0/(j+1));
  float2 st=fract(grid)-.5;float l=hash(floor(grid));
  float val=step(.922+float(j)*.023,l)*exp(-dot(st,st)*(145.+38.*j))*pow(hash(floor(grid)+31.),3.)*(1.45+.65*j);
  outc+=val*mix(float3(.61,.8,1),float3(1,.815,.45),hash(floor(grid)+19.3));
 }
 float cloud=pow(saturate(1.-abs(p.y+.485-.26*p.x+(.61-m)*.7)),11.);
 outc+=cloud*float3(.19,.106,.066)*n*n;
 float light=length((p-float2(-.064,-.29))*float2(.94,1.));
 outc+=float3(.88,.61,.39)*(.24*exp(-light*5.)+.51*exp(-light*19.))*(.37+m*1.26);
 return outc*1.43;
}
float3 skyLight(float3 ray,constant Push &a){
 float3 sun=a.sun.xyz;float q=distance(ray,sun);
 float d=a.u.w;float alt=ray.y;
 float2 p=ray.xz/(max(alt,-.08)+.186)*.86+a.p.xz*.00051;
 float clouds=fb(p*1.23+float2(.025*d,0.1));
 float s=fb(p*4.-clouds*1.7);
 float3 sky=mix(a.fog.xyz,a.sky.xyz,smoothstep(-.076,.37,alt));
 sky*=.91+.22*clouds;
 float v=smoothstep(.23,.76,.7*clouds+.38*s);
 sky=mix(sky,sky*(.17+.48*s)+float3(.013,.012,.012),v*smoothstep(.016,.16,alt));
 float3 bright=a.dusk.xyz;
 sky+=bright*(.07+.96*exp(-q*5.2)+.081/(q*q*42+.029))*(1-v*.81);
 sky+=bright*6.2*(1.-smoothstep(.042,.045,q))*(1-v*.783);
 if(a.sun.w>0.){
  float2 p2=ray.xz/(.052*log(1.+exp(alt/.052))+.13)*.99+a.p.xz*.00058;
  float upper=fb(p2*1.69+float2(-.031*d,.376)),m=fb(p2*6.31+upper-.024*d);
  float veil=smoothstep(.422,.71,upper*.67+m*.38);
  float3 cool=mix(float3(.621,.79,1.12),float3(.103,.229,.417),smoothstep(-.11,.32,alt));
  cool=mix(cool,float3(.179,.238,.326)*(.49+1.3*m)+bright*.214*pow(upper,3.),veil);
  float3 range=cool+float3(1.,.729,.352)*(.018+1.52*exp(-q*4.75)+.035/(q*q*19.+.026))*(1.-.66*veil);
  range+=bright*(6.9*(1.-smoothstep(.015,.018,q))*(1.-veil*.62));
  range=mix(float3(.48,.617,.733)+float3(1.,.752,.421)*1.03*exp(-q*3.04),range,smoothstep(-.116,.054,alt));
  sky=mix(sky,range,a.sun.w);
 }
 return mix(sky,starfield(ray),a.meta.z);
}
// Single directional relief pass for the wheel as a whole.
float3 sundial(float3 p){
 float3 sun=normalize(float3(-.38,.61,.82));
 float3 u=normalize(cross(float3(0.,1.,0.),sun));
 return float3(dot(p,u),dot(p,cross(sun,u)),dot(p,sun))/1740.;
}
vertex float4 occluderVS(device const Vertex*verts[[buffer(1)]],uint i[[vertex_id]]){
 uint k=verts[i].color>>24;
 if(k>=40||k==1||k==7||k==10||k==13||k==15||(k>=18&&k<=28))return float4(0.,0.,-1.,1.);
 float3 p=sundial(verts[i].p);
 return float4(p.xy,.5+.5*p.z,1.);
}
float3 localSpace(float3 p,constant Push&a){
 float3 sun=a.sun.xyz;
 float3 u=normalize(cross(float3(0.,1.,0.),sun)),v=cross(sun,u);
 float3 centre=a.p.xyz+a.f.xyz*89.; if(a.pf.w<-.5)centre.y=-centre.y;
 float2 origin=floor(float2(dot(centre,u),dot(centre,v))*6.4)/6.4;
 return float3((float2(dot(p,u),dot(p,v))-origin)/160.,dot(p-centre,sun)/320.);
}
vertex float4 localVS(device const Vertex*verts[[buffer(1)]],constant Push&a[[buffer(0)]],uint i[[vertex_id]]){
 uint k=verts[i].color>>24;
 if((k>=40&&k<50)||k==62||k==63||k==68||k==1||k==2||k==7||k==9||k==10||k==13||k==15||k==32||k==33)return float4(0.,0.,-1.,1.);
 float3 p=localSpace(verts[i].p,a);
 return float4(p.xy,.5+.5*p.z,1.);
}
vertex float4 skyVS(uint i[[vertex_id]]){
 return float4(i==1?3.:-1.,i==2?3.:-1.,0.,1.);
}
fragment half4 skyPS(float4 p[[position]],constant Push&a[[buffer(0)]], texture2d_array<float> lightTex[[texture(5)]]){
 if(a.pr.w<0.)return half4(254,0,0,12520);
 float3 ray=normalize(camray(p.xy/a.meta.xy,a));
 float3 c=skyLight(ray,a);
 if(a.meta.z>0.){
   float3 st=normalize(float3(ray.x*.84+ray.y*.42,.40+ray.y*.46-ray.x*.2,ray.z*.69));
   float3 milky=lightMap(lightTex,st,2,.0);
   float levelStar=dot(milky,float3(.28,.62,.10));
   c=mix(c,c*.57+powr(saturate(levelStar*.97),1.62)*float3(.062,.111,.179)+milky*.046,a.meta.z);
 }
 c*=1.-.58*smoothstep(.01,.74,a.gate.w);
 return half4(half3(c),half(12520));
}
float closure(float k){return smoothstep(-2.05,-1.06,k)*(1.-smoothstep(.84,1.69,k));}
// Local polar coordinates on the actual fixed seat of the wheel.
float3 ringLocal(float3 p){
 float3 ax=normalize(float3(0.,-.48,.87727));
 float3 d=(p-(float3(0.,70.,-170.)-ax*4230.))/3100.;
 return float3(d.x,dot(d,float3(0.,ax.z,-ax.y)),-dot(d,ax));
}
float2 arcCoords(float2 local){
 return 621.*float2(.514*atan2(local.x,local.y),length(local)-.512)+float2(0.,11.);
}
float incision(texture2d<float> atlas,float2 q,float lod){
 float2 p=float2(2048.,1552.)+float2(4.,-4.)*q;
 return atlas.sample(sam,p/float2(4096.,2048.),level(lod)).r;
}
float3 bronzeSeat(float3 local,float3 n,float3 ray,uint mat,float k,texture2d<float> atlas){
 float2 p=local.xy;
 float r=length(p),ang=atan2(p.x,p.y);
 float3 ax=normalize(float3(0.,-.48,.87727));
 float3 up=float3(0.,ax.z,-ax.y);
 float3 light=normalize(up*.784-ax*.546-float3(.672,0.,0.));
 float3 fill=normalize(up*.417-ax*.58+float3(.981,0.,0.));
 float3 amber=float3(.787,.418,.136);
 float3 cold=float3(.263,.52,.635);
 float3 alloy=float3(.904,.644,.31);
 float sky=saturate(dot(n,light));
 float2 tex=p+.3*local.z;
 float moss=fb(tex*21.6);
 float grit=fb(tex*194.);
 float scratch=fb(float2(ang*24.,r*981.));
 float age=.531+.381*moss+.327*grit+.17*scratch;
 float edge=powr(saturate(1.+dot(n,ray)),3.);
 float spec=powr(saturate(dot(n,normalize(light-ray))),28.);
 float kick=powr(saturate(dot(n,normalize(fill-ray))),46.);
 float flare=exp(-powr(abs(k+.743)*4.3,2.));
 float slit=exp(-powr(abs(p.x-.613*p.y+.521)*2.6,2.));
 float warmth=powr(saturate(.55+.45*cos(6.*ang-.86*k)),3.);
 float w=.239+.66*sky+.136*warmth+.44*spec+.16*edge+.176*kick;
 float3 pigment=mix(float3(.113,.065,.038),float3(.029,.083,.079),smoothstep(.31,.72,moss+.13*grit));
 float3 c=pigment*age*w;
 float fine=exp(-abs(r-.578)*46.)+exp(-abs(r-.438)*48.);
 c+=.076*amber*fine*age;
 if(mat==45)c=amber*.491*age*(w+.37*spec+.09*flare);
 if(mat==46)c=mix(pigment,amber,.139)*w*age;
 if(mat==47)c=mix(pigment,amber,.193)*age*(w+.15);
 if(mat==48)c=alloy*age*(.54*w+.37*spec+.37*kick+.041*flare);
 if(mat==49){
    float2 q=arcCoords(p);
    float m=incision(atlas,q,1.25);
    float edgeA=incision(atlas,q+float2(-1.37,1.61),2.06);
    float edgeB=incision(atlas,q-float2(-1.37,1.61),2.06);
    float illumination=.459+.164*slit+.135*sky+.109*warmth+.11*kick;
    float3 gilt=mix(float3(.731,.46,.197),float3(1.,.83,.56),.48+.13*scratch);
    c*=1.-.65*edgeB;
    c+=alloy*edgeA*.095;
    c=mix(c,gilt*age*illumination,smoothstep(.079,.74,m));
 }
 c+=cold*(.029+.086*edge)*(.31+moss);
 c+=amber*(.023+.041*slit)*age;
 return c;
}
vertex Out solidVS(constant Push&a[[buffer(0)]],device const Vertex*verts[[buffer(1)]],uint i[[vertex_id]],texture2d<float> lettering[[texture(0)]]){
 Vertex v=verts[i];float3 p=v.p;float t=a.u.w;
 uint m=v.color>>24;
 float3 rest=float3(0.);
 float3 param=v.aux;
 if(m==53||m==54||m==55){
  float phase=float(v.color&65535)/8192.;
  float weight=powr(smoothstep(-.32,.5,-param.z),2.);
  if(m==54){
   p.y+=.73*sin(t*1.2+phase)+weight*3.9*sin(t*2.04+phase+param.z*5.);
   p.x+=1.9*cos(t*.56+phase);
  }else{
   float sw=sin(t*(m==53?8.65:12.2)+phase+param.z*5.68);
   p.xz+=float2(cos(phase),sin(phase))*(weight*sw*(m==53?.54:.23));
   p.y+=.36*sin(phase+3.05*t)+weight*.08*sw;
   p.z+=.36*sin(t*2.6+phase);
  }
 }
 if(m==68)p.y+=.18*sin(.14*p.x+.11*p.z+t*1.32)+.12*cos(.29*p.z-t*1.71)+.115;
 if(m==60)p.x+=.04*sin(3.6*t+p.z)*(.54-param.z);
 if(m>=44&&m<=49){
   rest=ringLocal(p);
   if(m==49){
     float mask=incision(lettering,arcCoords(rest.xy),.92);
     p+=normalize(float3(0.,-.48,.87727))*(6.47*mask);
   }
 }
 if(m==13 && a.sun.w>.0 && p.z<128. && p.x<-595.)p.y-=720.*a.sun.w;
 if(m==2){
   float stream=smoothstep(18.,21.,t)*(1.-smoothstep(29.3,30.12,t));
   p.y+=swell(p.xz,t,(1.-a.meta.z)*(1.-.79*stream));
 }
 if(m==8){p+=(1.-a.meta.z)*float3(.31,.047,.31)*sin(p.y*.75+p.z*.58-t*5.7);}
 if(m==11){p.x+=(1.-a.meta.z)*.43*sin(t*4.21+p.z*.722);p.y+=(1.-a.meta.z)*.42*cos(t*2.14+p.x*.51);}
 if(m==7||m==13){float p0=sin(p.x*.5+p.z*.08);p.x+=(1.-a.meta.z)*1.7*cos(t*1.8+p0);p.y+=(1.-a.meta.z)*1.3*sin(t*1.6+p.x*.16);}
 if(m==15){float h=max(0.,p.y)*(1.-a.meta.z);p.x+=h*.14*cos(t*5.7-p.y*.54+p.z);p.y+=h*.21*sin(t*7.+p.x*.84+p.z);}
 if(m>=33&&m<=35){
  float3 n=normalize(float3(0.,-.48,.87727));
  float3 origin=float3(0.,70.,-170.)-n*4230.;
  float3 delta=(p-origin)/3100.;
  float3 radius=delta-dot(delta,n)*n;
  float3 normal=normalize(radius);
  float3 tangent=cross(n,normal);
  float k=t-60.*step(30.,t);
  float theta=atan2(normal.y/.877,normal.x);
  float close=closure(k);
  float hinge=(1.-close)*1.558+.011*sin(6.*theta-k*4.);
  float spin=.074*k+.582*smoothstep(-1.13,1.38,k);
  float d=length(radius)-.405;
  float axial=-dot(delta,n)-.094;
  float r=.405+d*cos(hinge)-axial*sin(hinge);
  float h=.094+d*sin(hinge)+axial*cos(hinge);
  p=origin+3100.*(r*(normal*cos(spin)+tangent*sin(spin))-h*n);
 }
 if(m==41){
  float u=float((v.color>>16)&255)/255.,age=float((v.color>>8)&255)*(11./255.);
  float pulse=1.54*t-age,phase=.138*p.x+.066*p.z;
  float gust=sin(.91*pulse+phase)+.47*sin(3.34*pulse+phase*2.1)+.226*sin(7.1*pulse+phase*3.1);
  float foam=sin(pulse*4.9+phase+u*3.46)+.61*cos(pulse*11.4-phase+u*4.33);
  p.x+=.43*gust*(.15+.098*age)+.106*foam;
  p.z+=.28*gust+.148*foam;
  p.y+=.067*foam;
 }
 if(m==43){
  float3 arg=float3((v.color>>16)&255,(v.color>>8)&255,v.color&255)/255.;
  float tick=t-33.5;
  p.y+=tick*(.48+1.37*arg.x)+.129*sin(t*5.+arg.z*6.28);
  p.xz+=float2(.43,-.55)*sin(t*1.78+6.28*arg.y);
 }
 if(m==76){
   float e=t*6.2831853/60.;
   float sway=sin(e*61.+param.y)+.49*cos(e*123.+param.y*1.37);
   p.x+=param.x*param.x*sway*.285*param.z;
   p.yz+=float2(.87727,.48)*param.x*param.z*.181*sin(e*117.+param.y);
 }
 if(m==11 && dot(param.xy,param.xy)>0.){
    float phase=param.z+9.16*t;
    p.xz+=param.xy*(.18*sin(phase)+.044*sin(phase*1.11));
 }
 if(m==69){
    float3 focus=v.aux;
    float tick=fract(float(v.color&65535)/65536.+t*.14);
    float dt=tick*10.034;
    float drift=float((v.color>>16)&255)/255.-.5;
    p+=float3(.16*dt*dt+drift*1.53*dt,(-.57-1.078*dt)*dt,-dt*(2.71+drift*1.37));
    p+=float3(.69*drift*cos(3.*dt+p.x),.164*sin(t*4.42+p.x),.57*sin(dt+drift*8.2));
 }
 if(m==42){
  float3 arg=float3((v.color>>16)&255,(v.color>>8)&255,v.color&255)/255.;
  float age=fract(t*.72+arg.x)*1.389;
  p+=float3((arg.y-.36)*9.*age,age*(8.2+arg.z*5.8-9.81*age),-age*(1.2+6.1*arg.y));
 }
 if(m==32){
  float phase=fract((t+float(v.color&255)*.027)*.655);
  p.y+=10.-phase*20.;
  p.x-=phase*1.1;
 }
 if(m==27){float k=t-60.*step(30.,t);p+=float3(124.*sin(k*1.77+p.z*.081),-433.*k,0.);}
 if(m>=18&&m<=20){
  float pass=float((v.color>>16)&255)*.05;
  float d=t-pass,weight=float((v.color>>8)&255)/255.,phi=float(v.color&255)*.02464;
  float angle=pass<6.?.198:(pass<8.?-.40:-.265);
  p.xz+=float2(sin(angle),cos(angle))*d*(14.8+1.8*sin(phi));
  p.y+=.136*sin(8.71*d+phi)+1.16*weight*sin(8.71*d+phi-.58*weight)-1.62*d;
  if(abs(d)>3.88)p.y-=13000.;
 }
 float3 k=p-a.p.xyz;
 Out r;r.pos=float4(dot(k,a.r.xyz)/a.p.w,dot(k,a.u.xyz)*a.r.w/a.p.w,.104,dot(k,a.f.xyz));r.world=p;
 r.rgb=float3((v.color>>16)&255,(v.color>>8)&255,v.color&255)*(1./255.);
 if(m>=44&&m<=49)r.rgb=rest;
 if(m==21)r.rgb=float3(float((v.color>>12)&4095),float(v.color&4095),0.)/4095.;
 r.kind=m;r.extra=param;r.info=v.packedN;r.id=v.color;
 uint norm=v.packedN;r.norm=norm?float3(norm&1023,(norm>>10)&1023,(norm>>20)&1023)*(2./1023.)-1.:float3(0.);
 return r;
}
float3 shrine(float3 q,float3 n,float3 ray,float3 pigment,uint kind,constant Push&a,texture2d<float> relief){
 float3 axis=normalize(float3(0.,-.48,.87727)),up=float3(0.,axis.z,-axis.y);
 float3 orig=float3(0.,70.,-170.)-axis*4230.;
 float3 d=(q-orig)/3100.;
 float3 l=float3(d.x,dot(d,up),-dot(d,axis));
 float2 v=l.xy;
 float r=length(v);float ang=atan2(v.y,v.x);
 float t=a.u.w-60.*step(30.,a.u.w);
 float alive=smoothstep(-1.48,-.31,t)*(1.-smoothstep(1.,2.36,t));
 float3 lamp=float3(1.,.387,.121);
 float3 blue=float3(.27,.55,.82);
 float3 dir=normalize(-axis*.42+up*.63-float3(.79,0.,0.));
 float ink=fb((v+l.z*float2(.29,.11))*16.);
 float grit=fb((v+l.z*float2(.33,.24))*291.);
 float ripples=fb(v*float2(13.,1.4)+float2(l.z*3.,t*.085));
 float sky=saturate(dot(n,dir)),edge=pow(saturate(1.+dot(n,ray)),3.);
 float fade=1.-smoothstep(.95,1.72,abs(v.x));
 float haze=pow(saturate(.6*ink+.79*ripples-.26),3.);
 float glow=exp(-abs(r-.392)*5.)*(.71+.29*cos(ang*6.-t*1.99));
 float3 c=0;
 if(kind==21){
  float2 uv=pigment.xy;
  float3 pic=relief.sample(sam,uv).rgb;
  float feather=smoothstep(.0,.147,uv.x)*smoothstep(.0,.072,uv.y)*(1.-smoothstep(.73,.936,uv.x))*(1.-smoothstep(.89,1.,uv.y));
  float rock=smoothstep(-.52,-.01,l.z);
  float face=(1.-smoothstep(.15,.46,length((uv-float2(.495,.124))*float2(1.6,2.2))));
  float wheel=1.-smoothstep(.88,1.116,r);
  float accent=.24+.63*sky+.24*ink+.22*grit;
  float luma=dot(pic,float3(.29,.64,.07));
  float3 albedo=pow(mix(float3(luma),pic,.61),float3(2.06));
  float halo=exp(-abs(r-.998)*28.);
  float3 cold=float3(.41,.738,.981)*(1.34+sky*.17);
  float3 gold=float3(1.6,.873,.39);
  float3 relight=mix(cold,gold,.089+.499*sky);
  relight+=glow*float3(1.61,.612,.127)*(.81+alive*1.14);
  relight+=edge*blue*.27+halo*lamp*.58;
  relight+=face*(float3(2.34,2.14,1.48)*(.76+.71*sky)+blue*.62);
  float fore=.32+.65*rock+.08*ink;
  float3 stone=albedo*accent*relight*fore;
  float hands=exp(-dot((uv-float2(.157,.482))*float2(14.,8.),(uv-float2(.157,.482))*float2(14.,8.)))+exp(-dot((uv-float2(.78,.688))*float2(21.,12.),(uv-float2(.78,.688))*float2(21.,12.)));
  float mask=feather*(.08+.92*max(max(wheel,face),max(rock,hands)))*(1.-smoothstep(1.04,1.47,abs(v.x)));
  stone*=float3(.911,.924,.99)*(.612+face*.681+hands*1.41);
  stone+=hands*float3(.027,.019,.014);
  stone+=float3(.11,.061,.026)*face*(.37+sky)*smoothstep(.095,.31,luma);
  stone*=mix(1.,.517,smoothstep(.94,1.41,r)*(1.-face));
  // Clerestory light catches the cheek, upper drum and knuckles.
  float slit=v.x-.613*v.y;
  float key=exp(-powr(abs((slit+.528)*2.147),2.))*smoothstep(-.248,1.14,v.y);
  float baffle=fb(float2(11.*slit,.22*v.y+.071*t));
  float rake=saturate(dot(n,normalize(-axis*.461+up*.88+float3(.73,0.,0.))));
  stone*=float3(.584,.629,.737)+float3(.99,.671,.346)*key*(.24+.94*baffle+.72*rake);
  stone+=key*float3(.174,.113,.047)*pow(saturate(.66*rake+.38*grit),3.)*(.23+.88*rock);
  stone+=float3(.166,.093,.023)*powr(max(0.,edge),1.83)*smoothstep(.817,1.26,v.y)*face;
  stone*=1.-.41*exp(-r*1.13)*(1.-smoothstep(-.19,.35,v.y));
  float vein=pow(saturate(grit*.69+ink*.63-.28),3.);
  stone+=vein*lamp*(.082+.44*edge)*mask;
  c=mix(float3(.012,.019,.023)*(ink+.72),stone,mask);
  c+=blue*(.027+.23*haze)*mask;
  // Only the existing eye catchlights brighten. Stone features stay still.
  float2 eye1=(uv-float2(.476,.1295))*float2(980,1220);
  float2 eye2=(uv-float2(.568,.175))*float2(980,1220);
  float eyes=exp(-.008*dot(eye1,eye1))+exp(-.012*dot(eye2,eye2));
  c+=lamp*eyes*(.031+.371*alive);
 }else{
  float spec=pow(saturate(dot(reflect(ray,n),dir)),23.);
  float3 metal=pigment*pigment;
  c=metal*(ink*.84+.67*grit+.39)*(.112+.63*sky+edge*.31);
  c+=blue*(.015+.24*edge)*(.34+ink+.22*grit);
  if(kind>=33&&kind<=35){
   float wake=exp(-pow(abs(t+.706)*3.6,2.));
   float3 enamel=mix(float3(.053,.113,.12),float3(.338,.168,.054),pigment.r>.22?1.:0.);
   c=enamel*(.138+1.03*sky+.39*grit+.54*edge);
   if(kind==34)c=float3(.63,.33,.087)*(.36+sky+.84*grit+.69*spec+1.26*wake);
   if(kind==35)c=lamp*(2.+7.*wake);
   if(kind==33&&pigment.r<.128){
      float relief=abs(sin((ang-1.53*r-.074*t)*6.));
      c*=float3(.31,.39,.45);
      c+=float3(.041,.061,.074)*(.4+grit+sky+.64*edge);
      c+=float3(.37,.152,.034)*(.27+.56*spec+.18*sky+.47*wake)*(.3+.55*relief);
   }
   c+=lamp*(pow(saturate(1.-r*2.4),2.)*(.117+1.34*wake)+.31*edge*edge+spec);
  }
  if(kind==23)c+=float3(1.,.652,.22)*(.48*spec+.17*edge+glow*.52)*(.57+grit);
  if(kind==24)c=lamp*(2.+2.52*glow+alive*1.7);
  if(kind==25)c=float3(10.7,3.7,.81)*(.8+.16*sin(q.x*1.7+t*9.)+.14*sin(q.y*3.-t*8.));
  if(kind==26)c*=.53+.42*grit;
  if(kind==27)c=mix(lamp,blue,.2+.59*ink)*(.25+2.32*grit*grit);
  if(kind==28)c=lamp*(.36+(1.+alive*2.32)*(.77+.63*cos(ang*6.-t*3.5)));
  c+=float3(1.,.292,.036)*(.17*ink+.19*sky)*smoothstep(-1.03,-.72,-v.y)*exp(-abs(v.y+.57)*4.6);
 }
 float distanceFromLens=length(q-a.p.xyz)/3100.;
 float lampglow=exp(-abs(v.y+.584)*6.)*smoothstep(.86,1.87,abs(v.x));
 float3 smoke=blue*(.022+haze*.23+.11*pow(saturate(ripples),4.))+.073*lamp*lampglow;
 float mist=(1.-exp(-distanceFromLens*.082))*(1.58-.85*fade);
 float2 wisp=float2(l.x*1.7+l.z*.91,l.y*6.)+float2(.121*t,-.053*t);
 float drift=fb(wisp+fb(wisp*1.37)*1.3);
 float height=exp(-6.1*abs(l.y+.45));
 c+=smoke*mist+float3(.095,.148,.165)*max(0.,drift-.36)*height*2.1;
 if(kind==22||kind==23||kind==26)c*=.56;
 if(kind==22||kind==23||kind==24){
  float candle=powr(max(0.,lampglow),1.38)*(.32+.72*ink);
  c+=float3(.482,.173,.042)*candle*saturate(dot(n,normalize(up+axis*.16)));
  float top=exp(-powr(abs(v.x-.613*v.y+.53)*3.,2.))*smoothstep(.31,1.8,v.y);
  c+=float3(.267,.203,.114)*top*(.35+sky);
 }
 if(kind==21)c+=lamp*exp(-abs(r-.4)*6.28)*exp(-pow(abs(t+.596)*2.42,2.))*(.17+.071*cos(ang*6.-t*.85));
 if(kind==21)c+=blue*.036*pow(saturate(ink*1.27),2.)*smoothstep(.99,1.4,v.y)*fade;
 return c;
}
// Limit framebuffer reads to volume proxies to preserve hidden-surface removal on solid geometry.
fragment half4 vaporPS(Out i[[stage_in]],half4 behind[[color(0)]],constant Push &a[[buffer(0)]],texture3d<float> gas[[texture(7)]],texture3d<float> cumulus[[texture(8)]]){
 float3 p=i.world-a.p.xyz;
 float distance=max(.01,length(p));
 float3 ray=p/distance;
 return volumes(i,a,ray,distance,gas,cumulus,float(behind.a)/max(.001,dot(ray,a.f.xyz)));
}
fragment half4 solidPS(Out i[[stage_in]],constant Push &a[[buffer(0)]],texture2d<float> relief[[texture(0)]],depth2d<float> eclipse[[texture(1)]],depth2d<float> aisle[[texture(2)]],texture2d<float> lettering[[texture(3)]],texture2d_array<float> pages[[texture(4)]],texture2d_array<float> env[[texture(5)]],texture2d_array<float> parts[[texture(6)]],texture3d<float> gas[[texture(7)]],texture3d<float> cumulus[[texture(8)]],texture2d_array<float> collection[[texture(9)]],texture2d<float> mirrorView[[texture(10)]]){
 float3 q=i.world,p=q-a.p.xyz;float dist=max(length(p),.01),z=dot(p,a.f.xyz);float3 ray=p/dist;
 float3 n=normalize(cross(dfdx(p),dfdy(p)));if(dot(n,ray)>0)n=-n;
 float s=atan2(q.z,-q.x)*960.;s=s<-900.?s+6031.858:s;
 float t=a.u.w,outer=a.meta.z,wet=a.f.w;float subTime=t-60.*step(30.,t);
 uint mat=i.kind;
 if(a.pr.w<0.)return half4(half(mat),half((mat*73)%251),0,half(z));
 if(a.pf.w<-.5 && (q.y<-.14||mat==2||mat==68||mat==43||mat==9||mat==13))discard_fragment();
 if(mat>=75&&mat<=78){
   return half4(half3(candleArt(mat,q,n,ray,i.extra,t,pages)),half(z));
 }

 if(dot(i.norm,i.norm)>.06){float3 na=normalize(i.norm);n=dot(na,ray)>0.?-na:na;}
 if(mat==69){
   float sink=1.-smoothstep(-.5,2.4,abs(q.y-.1)*.064);
   if(q.y<.8||dist<2.1||dist>500.||a.sun.w<.12)discard_fragment();
   float shimmer=saturate(dot(ray,a.sun.xyz));
   float3 spec=mix(float3(.215,.36,.45),float3(1.26,1.13,.87),shimmer*shimmer);
   return half4(half3(spec*(.54+.72*i.rgb.r)),half((.28+.71*sink)*a.sun.w*(1.-smoothstep(76.,386.,dist))));
 }
 if(mat==68){
    float2 u=i.extra.xy;
    float2 warp=float2(u.x*1.48+.31*sin(11.*u.y+t),u.y*4.3-t*.94);
    float foam=pages.sample(tiles,warp,18).a;
    float envelope=sin(3.14159*u.x)*(1.-smoothstep(.44,1.,u.y));
    if(foam*envelope<.28)discard_fragment();
    return half4(half3(mix(float3(.086,.14,.17),a.dusk.xyz*.51,foam*envelope)),half(z));
 }
 float alpha=1.;

 if(mat>=44&&mat<=49){
   float2 metalUV=(q.xy+q.zz*float2(.22,.37))*.004;
   float3 polished=timber(pages,env,8,metalUV,q,n,ray,a.sun.xyz,a,.85,bronzeSeat(i.rgb,n,ray,mat,subTime,lettering));
   return half4(half3(polished),half(z));
 }
 if((mat>=21&&mat<=28)||(mat>=33&&mat<=35)){
    float2 stoneUV=mat==21?i.rgb.xy*float2(9.,11.):planeUV(q,n)*.00272;
    uint k=mat==21||mat==22?1:8;
    float4 detail=pages.sample(tiles,stoneUV,k*2);
    if(mat==21||mat==22||mat==23||mat==34)n=mappedNormal(n,q,stoneUV,pages.sample(tiles,stoneUV,k*2+1).rgb,mat==21?.76:.43);
    float3 outc=shrine(q,n,ray,i.rgb,mat,a,relief);
    if(mat==21||mat==22||mat==23||mat==34)outc*=.65+.68*detail.rgb;
    if(mat==21){
      float3 raking=normalize(float3(-.74,.42,-.53));
      float fres=powr(saturate(1.+dot(ray,n)),3.);
      float key=exp(-powr(abs(i.rgb.x-.23-i.rgb.y*.64)*3.7,2.));
      outc+=key*float3(.14,.098,.05)*(.57+fres)*powr(saturate(dot(raking,n)),3.)*smoothstep(.17,.8,detail.r);
    }
    if(mat==21){
       float2 local=ringLocal(q).xy;
       float shadow=length(local-float2(.017,-.026));
       outc*=1.-.71*(1.-smoothstep(.561,.639,shadow));
    }
    return half4(half3(outc),half(z));
 }
 float2 coord=q.xz+q.y*float2(.241,.723);
 float oi=fb(coord*.086);
 float3 sun=a.sun.xyz;float close=1.-smoothstep(69.,293.,dist);
 float3 c=i.rgb*i.rgb;
 float grime=fb(coord*1.69);
 float fade=smoothstep(.15,.74,oi*.44+grime*.56);
 float up=saturate(.45+.55*n.y);
 float nd=max(0.,dot(n,sun));
 float rim=pow(saturate(1+dot(ray,n)),3.);
 float facing=pow(max(0.,dot(reflect(ray,n),sun)),37.);
 float3 golden=a.dusk.xyz;
 float patch=smoothstep(.22,.68,n2(q.xz*.012+q.y*.003)+.1*oi);

 float3 lit=c*(.53+.69*fade)*(.095+.28*up+.29*oi)*(float3(.67,.813,1.1));
 lit+=c*(.35+1.21*fade)*golden*(nd*(.32+1.83*patch));
 lit+=golden*(.16*rim*nd+facing*1.83)*(.28+.72*patch);
 float ledge=fb(float2(q.x*.24+q.z*.39,q.y*2.4));
 if(mat==0||mat==3){lit*=.655+.47*patch+.28*ledge;lit+=float3(.08,.094,.09)*saturate(nd)*grime*.43;}
 if(mat==0&&q.y>20.&&s<900)lit*=.83+.66*smoothstep(.56,.7,ledge);
 float3 direct=0;
 float hot=smoothstep(3060.,3220.,s)*(1-smoothstep(4790.,5200.,s));

 // The foot of the imported crag and the overlaid rock strata share one mineral palette.
 bool apron=mat==37&&i.rgb.x>.32&&q.z< -282.&&q.z> -434.&&q.x> -913.&&q.x< -629.;
 if(mat==88||mat==89||mat==90||apron){
   float2 uv=planeUV(q,n)*.073;
   float rock=fb(float2(q.x*.76-q.z*.43,q.y*.168)+.68*oi);
   float lay=fb(float2(q.x*.078+q.z*.121,q.y*1.14)+.29*rock);
   float3 limestone=pages.sample(tiles,uv,4).rgb;
   float3 growth=pages.sample(tiles,uv*1.68,2).rgb;
   n=mappedNormal(n,q,uv,pages.sample(tiles,uv,5).rgb,.41);
   float face=saturate(dot(n,normalize(float3(.91,.471,.27))));
   float sunward=powr(saturate(dot(n,sun)),1.47);
   float mica=smoothstep(.28,.75,rock*.57+lay*.42);
   float3 mineral=mix(float3(.026,.037,.042),float3(.142,.133,.105),mica);
   float coverage=smoothstep(.41,.843,oi*.5+grime*.23+n.y*.4+.2*rock);
   mineral=mix(mineral*limestone*1.7,float3(.061,.083,.047)*growth*1.6,coverage);
   if(mat==89||mat==90)mineral=(mat==89?float3(.021,.042,.034):float3(.056,.077,.035))*(.41+1.17*grime);
   lit=mineral*(float3(.29,.434,.557)*(.29+.74*up)+golden*(2.19*face+.57*nd+.61*sunward))*(.31+.51*lay+.69*rock);
   lit+=golden*(.21*rim*face+.017*face*lay)*(.31+oi);
 }else if(mat==37){
   float2 rock=float2(q.x-.592*q.z,q.y);
   float rift=fb(rock*float2(.68,.077)+.34*oi),plates=fb(rock*float2(.089,.43)+rift*.118);
   float3 bruise=mix(float3(.025,.038,.057),float3(.214,.191,.146),smoothstep(.21,.83,rift*.66+plates*.34));
   float3 brush=mix(bruise,float3(.046,.089,.054),smoothstep(.36,.83,n.y)*smoothstep(.31,.74,grime));
   float edge=pow(saturate(dot(n,normalize(float3(.923,.267,.33)))),2.);
   lit=brush*(.32+.36*up+.18*grime)*float3(.72,.88,1.15)*(.21+.66*ledge+.59*oi+.34*grime);
   lit+=brush*(2.51*edge+.6*nd)*golden*(.39+1.7*rift);
   lit+=float3(.456,.238,.056)*(.04+.83*edge)*smoothstep(-812.,-659.,q.x)*smoothstep(.18,.88,grime);
   lit+=golden*rim*.33*(.11+.89*edge)*(.29+.76*grime);
 }else if(mat==38||mat==39){
   lit=c*(.25+.33*up+.58*nd+1.26*max(0.,n.x))*(.62+grime)*float3(.87,.79,.72);
   if(mat==39)lit=lit*.73+golden*(.038+.46*rim*nd+.441*pow(saturate(n.x),4.));
 }else if(mat==40){
   lit=float3(.49,.229,.068)*(.14+.89*smoothstep(.23,.67,oi));
 }else if(mat==41){
   float u=i.rgb.x,age=i.rgb.y*11.,pressure=i.rgb.z;
   float falling=age-t*1.54;
   float braid=fb(float2(q.x*.37+q.z*.11,1.41*falling));
   float2 stream=float2((q.x-.19*q.z)*1.72+braid*1.7,falling*2.47);
   float run=fb(stream+oi*.29),churn=fb(stream*2.7+run*1.77);
   float vein=fb(float2(q.x*3.61+q.z*1.13,.124*q.y+1.26*t)+run*.7);
   float tuft=.46*run+.33*churn+.21*vein;
   float thickness=pressure*smoothstep(.0,.26,.5-abs(u-.5));
   float2 bubbles=float2((q.x+.48*q.z)*.296+run*.17,(age-1.54*t)*.36);
   float net=pages.sample(tiles,bubbles,18).a;
   float filament=fb(float2(q.x*.97+q.z*.49+churn*.76,(age-t*1.54)*.85));
   float fracture=smoothstep(.74,6.45,age);
   tuft+=fracture*(.20*(filament-.46)+.13*(net-.23));
   float hole=tuft+.139*thickness-.076*pow(abs(2.*u-1.),2.);
   float opacity=smoothstep(.224,.698,hole)*min(1.,1.21*thickness);
   float strands=fb(float2((q.x-.33*q.z)*7.92+braid*2.7,falling*1.93));
   float chunks=smoothstep(.239,.68,.37*braid+.44*filament+.22*churn+.106*net);
   alpha=opacity*smoothstep(.023,.207,age)*mix(.88,(.17+.76*chunks)*(.33+1.3*strands),.41+.52*fracture);
   if(alpha<.005)discard_fragment();
   float3 frost=mix(float3(.154,.234,.312),float3(.567,.791,.94),smoothstep(.252,.731,tuft));
   lit=frost*(.196+.33*run+.52*churn+.17*vein+strands*.43)*(.62+.84*chunks);
   lit+=float3(.233,.311,.372)*net*chunks;
   lit+=golden*(.19*nd+.45*pow(saturate(vein),4.))*opacity;
 }else if(mat==43){
   if(a.f.w<.06||q.y>-.04||dist<.56||dist>68.)discard_fragment();
   float spec=pow(saturate(dot(reflect(ray,n),normalize(float3(.26,1.,.18)))),5.);
   lit=float3(.15,.51,.59)*(.21+2.*rim+.4*up)+float3(.92,1.31,1.39)*spec;
 }else if(mat==42){
   lit=mix(float3(.44,.66,.89),float3(1.43,1.31,1.16),i.rgb.y);
 }else if(mat==32){
  if(outer>.01||dist<1.2||q.y<0.)discard_fragment();
  lit=float3(.24,.271,.28)*(1.11+nd+pow(saturate(dot(ray,sun)),3.)*2.1);
 }else if(mat==36){
  lit=c*(1.961+.16*cos(q.y))*(.11+1.24*outer);
 }else if(mat==29||mat==30){
  float3 skyfill=normalize(float3(.39,.61,-.44));
  float blu=saturate(dot(n,skyfill))*.57+saturate(.58-n.x*n.x)*.18;
  float scratch=fb(coord*4.92);
  float flake=pow(saturate(oi*.94+scratch*.55),4.3);
  float fireRim=pow(saturate(.867+dot(n,-sun)+rim),4.);
  float3 cold=float3(.029,.074,.106);
  float3 copper=float3(.727,.41,.158);
  if(mat==30){
   lit=lit*.56+cold*(.17+1.15*blu)*(1.18+4.27*rim)*(.68+.62*scratch);
   lit+=float3(.81,.295,.068)*(.46*nd+1.24*rim+.35*up*flake+facing)*(.27+oi);
   lit+=float3(.113,.169,.242)*powr(max(0.,up),1.7)*(.35+1.22*blu)*(.23+scratch);
  }else{
   lit=lit*.69+float3(.113,.169,.277)*(.18+.58*blu)*(.37+grime);
   lit+=copper*(rim*2.41+nd*nd*1.64+.48*flake+facing*.78)*(.12+.69*up);
   float key=saturate(dot(n,normalize(float3(.138,.94,-.29))));
   lit+=float3(.144,.211,.292)*key*key*(.15+grime*1.26);
  }
 }else if(mat==31){
  lit=float3(8.41,1.91,.211)*(.87+.14*oi);
 }else if((mat>=50&&mat<=61)||mat==65||mat==66){
   uint id=(i.id>>16)&255;
   float4 albedo=float4(.52,.49,.44,.58);
   float3 normalTs=float3(.5,.5,1.);
   float2 st=i.extra.xy;
   if(mat==55){albedo=parts.sample(tiles,st,0);normalTs=parts.sample(tiles,st,1).rgb;}
   else if(mat==52){albedo.rgb*=.19+1.4*parts.sample(tiles,st,2).r;}
   else if(mat!=59){
     albedo=collection.sample(tiles,st,id*2);
     normalTs=collection.sample(tiles,st,id*2+1).rgb;
   }
   n=mappedNormal(n,q,st,normalTs,.71);
   nd=saturate(dot(n,sun));up=saturate(n.y*.5+.5);rim=powr(saturate(1.+dot(n,ray)),2.7);
   float3 refl=reflect(ray,n);
   float3 hdr=skyReflection(env,refl,.17+albedo.a*.62,t);
   float3 color=mix(float3(dot(albedo.rgb,float3(.26,.68,.06))),albedo.rgb,.61);
   float accent=powr(saturate(dot(n,normalize(float3(.6,.82,-.47)))),2.);
   float luma=dot(color,float3(.235,.665,.10));
   float3 body=color*color;
   if(mat<=52){
    float cracks=pages.sample(tiles,planeUV(q,n)*.64,2).g;
    float3 charred=mix(float3(.057,.039,.029),float3(.45,.334,.21),saturate(.31*oi+.49*cracks+.18*luma));
    float relic=.54+.71*cracks;
    float side=saturate(dot(n,normalize(float3(.65,.53,.53))));
    lit=charred*(.41+.38*up+.49*accent+.62*nd)*relic;
    lit+=float3(.07,.116,.169)*side*(.35+grime);
    lit+=float3(1.36,.393,.086)*(.12+rim+powr(saturate(-n.y),2.)*.61)*(.24+.85*grime);
    if(mat==52)lit*=.34+.9*luma;
    float plane=smoothstep(.10,.86,dot(normalize(float3(.41,.71,.58)),n));
    lit*=.64+.42*plane;
    lit+=float3(.281,.346,.373)*plane*(.23+.57*relic);
    lit+=float3(.214,.062,.009)*saturate(-n.y);
    if(mat==50||mat==51){
      float cavity=clamp(i.extra.z,.0,1.);
      float ash=pages.sample(tiles,planeUV(q,n)*.23,8).g;
      float3 cool=float3(.267,.232,.196)+float3(.236,.245,.279)*plane;
      float soot=smoothstep(.18,.83,ash*.68+grime*.32);
      float3 grazing=float3(1.,.408,.093)*(.03+.16*rim+.19*powr(saturate(-n.y),4.));
      lit=(lit*cool*(.41+.74*soot)+grazing)*(.051+.947*powr(cavity,1.53));
      if(mat==51)lit*=.85;
    }
   }else if(mat<=55){
    float3 key=normalize(float3(.34,.91,.18));float flash=powr(saturate(dot(refl,key)),17.);
    float ripple=fb(float2(q.x*1.51+q.z*.39,q.y*2.2+t*.37));
    lit=(.023+body)*(float3(.35,.59,.75)+float3(.97,1.43,1.45)*up*up*(.31+.83*ripple));
    lit+=float3(.196,.408,.543)*(.19+2.64*flash+rim)*(.5+.76*luma);
    lit+=hdr*float3(.06,.13,.16)*(.19+1.39*rim);
    if(mat==54)lit=lit*.57+.034*up+.178*rim*float3(.131,.38,.57);
   }else if(mat==56){
    float line=powr(saturate(dot(n,normalize(float3(.63,.42,-.27)))),3.);
    lit=float3(.068,.079,.082)*(.29+.93*line+.81*rim)*(.3+luma*2.);
    lit+=float3(.272,.119,.033)*(.22+line+.44*rim)*(.11+.71*luma);
    lit*=.14+.86*saturate(i.extra.z);
    if(abs(subTime)<3.4)return half4(half3(lit*.75+float3(.059,.061,.054)*powr(saturate(i.extra.z),2.)*(.16+.66*rim+.38*line)),half(z));
   }else if(mat==57){
    lit=body*(.29+.71*up+1.61*nd)*(.55+.64*oi)+hdr*(.027+.116*rim);
    lit+=float3(.139,.051,.009)*smoothstep(1130.,1340.,s)*(.12+(.78-n.y)*.47)*(.36+grime);
   }else if(mat==58){
    float3 taper=float3(.692,.283,.077)*(.19+max(0.,n.y)+.12*rim)*(.28+luma);
    return half4(half3(taper),half(z));
   }else if(mat==59){
    lit=float3(.63,.23,.091)*(.17+rim*.37+.53*saturate(-n.y))+.08*hdr;
   }else if(mat==60){
    float strut=.61+.37*smoothstep(.012,.11,abs(fract(i.extra.z*18.)-.5));
    lit=float3(1.91,.664,.187)*(.386+luma*1.1)*strut*(1.-smoothstep(.101,.221,abs(i.extra.z+.106)))+.09*body;
   }else if(mat==61||mat==65){
    lit=body*(.21+.35*up+nd*.43)+.073*hdr+float3(.176,.235,.352)*(.1+.52*up+1.78*rim);
    lit+=float3(.78,.225,.041)*powr(saturate(-n.y),4.)*(.25+grime*.77);
    float3 oldIron=timber(pages,env,3,st*3.4,q,n,ray,sun,a,1.,lit);
    lit=(.18+.68*i.extra.z)*oldIron*(mat==61?.51:.79)+golden*.15*rim;
   }else lit=body*(.25+.43*up+nd*.28)*float3(.87,.73,.48)+.045*hdr+float3(.561,.22,.062)*rim;
 }else if(mat==91){
    float2 uv=planeUV(q,n)*.057;
    float3 stone=pages.sample(tiles,uv,4).rgb;
    float3 base=mappedNormal(n,q,uv,pages.sample(tiles,uv,5).rgb,.59);
    float run=fb(float2((q.x-q.z)*.41,q.y*.042));
    lit=(float3(.018,.025,.033)+stone*.078+c*.29)*(.32+.69*run+.54*ledge);
    lit*=float3(.388,.615,.872)*(.51+.69*up)+golden*(2.55*saturate(dot(base,sun))+.32*rim);
    lit+=.047*golden*pow(saturate(dot(base,normalize(float3(.2,.4,-.6)))),3.);
    if(hot>.1){
      float2 joint=planeUV(q,n)*.37;
      float3 iron=pages.sample(tiles,joint,6).rgb;
      float fissure=fb(float2(q.x*.79-q.z*.83,q.y*.22)+1.88*iron.r);
      float glow=powr(saturate(dot(reflect(ray,base),normalize(float3(.28,-.95,.56)))),7.);
      lit*=.54+.48*iron+.64*fissure;
      lit+=hot*float3(.53,.16,.038)*glow*(.036+.31*fissure+.29*iron.g);
    }
 }else if(mat>=80&&mat<=87){
   lit=asura(mat,q,n,ray,sun,pages,env,t);
 }else if(mat>=70&&mat<=74){
    lit=hanging(mat,q,n,ray,c,i.extra,t,dist,pages);
 }else if(mat==67){
   lit=c*(.27+.34*up+nd*.53)*float3(.86,.84,.69)+float3(.099,.063,.033)*oi;
 }else if(mat>=18){
  float3 feather=mat==18?float3(.78,.734,.651):mat==19?float3(.041,.037,.048):float3(.76,.069,.011);
  lit=feather*(.27+.76*nd+rim*.25+.23*up)*(.4+.6*patch);
 }else if(mat==1||mat==7||mat==13||mat==17){
  if(mat==1&&dist>355.&&q.y>54.&&t>11.3&&t<18.2)discard_fragment();
  float power=mat==1?2.39:mat==7?4.63:mat==17?1.26:.74;
  lit=c*power*(.9+.08*sin(q.x+subTime*4));
  if(mat==17)lit*=.17+.83*smoothstep(.09,.18,fract(q.y*2.3));
 }else if(mat==2){
  float2 uv=q.xz;
  float city=smoothstep(1030.,1215.,s)*(1.-smoothstep(2075.,2170.,s));
  float wind=1.-.56*city;
  float pix=max(length(dfdx(uv)),length(dfdy(uv)));
  float2 slope=capillary(uv,t,wind,min(pix,.46));
  float2 fine=pages.sample(tiles,uv*.052+t*float2(.025,-.013),19).rg*2.-1.;
  slope+=fine*.021*wind;
  float waves=slope.x,ripple=slope.y;
  n=normalize(float3(-slope.x,1.,-slope.y));
  float3 reflection=reflect(ray,n);
  float mu=saturate(dot(-ray,n));
  float fre=.026+.974*powr(1.-mu,5.);
  float spec=saturate(dot(reflection,sun));
  float3 refl=mix(a.fog.xyz,a.sky.xyz,smoothstep(0.,.55,reflection.y));
  refl=mix(refl,skyReflection(env,reflection,.21,t)*float3(.39,.485,.57),.36);
  float flip=smoothstep(3.81,4.32,t)*(1.-smoothstep(29.8,30.18,t))*smoothstep(.06,1.,a.p.y);
  if(flip>0.){
    float2 sc=.5+.5*float2(dot(p,a.r.xyz),-dot(p,a.u.xyz)*a.r.w)/(max(.025,z)*a.p.w);
    float depth=mirrorView.sample(sam,sc,level(.4)).a;
    float reach=clamp((depth-z)/max(depth,.01),.096,.98);
    float3 dr=reflection-ray*float3(1,-1,1);
    dr.y*=-1.;
    float2 ofs=float2(dot(dr,a.r.xyz),-dot(dr,a.u.xyz)*a.r.w)*.38/a.p.w*mix(.45,1.,reach);
    float2 lookup=sc+ofs;
    float mip=clamp(log2(max(1.,.025*dist))*.46+.62*wind,.18,2.28);
    float3 mirrored=mirrorView.sample(sam,lookup,level(mip)).rgb;
    float edge=max(abs(lookup.x-.5),abs(lookup.y-.5));
    float secure=1.-smoothstep(.47,.535,edge);
    refl=mix(refl,mirrored,secure*flip);
  }
  float3 below=mix(float3(.012,.039,.054),float3(.037,.086,.089),oi)*(.47+.58*patch);
  below*=mix(1.,.75,city);
  float f=.226+.738*fre+.29*city+.02*(1.-mu);
  lit=mix(below,refl*mix(float3(.89,.96,1.),float3(1.16,1.01,.94),city),min(.96,f));
  lit+=golden*(powr(spec,862.)*(.81+2.75*patch)+.41*powr(spec,160.)+.09*powr(spec,19.))*(.82-.66*city);
  lit+=float3(.089,.122,.124)*max(0.,length(slope)-.127)*wind;
  if(a.p.y<0){float r=fb(uv*.25+t*.163);lit=float3(.217,.617,.683)*(.39+.92*r+.6*reflection.y)+float3(.51,.68,.71)*pow(saturate(dot(sun,ray)),8.);}
  if(abs(a.p.y)<5.22 && t>29.77&&t<37.45){
    // Wave slope breaks up the grazing highlight where the surface crosses the lens.
    float2 patchXY=uv*float2(1.7,1.42)+float2(-.31*t,.37*t);
    float fracture=fb(patchXY*.66+.51*waves)-.488;
    float meniscus=2.06+1.56*fracture+.58*ripple;
    if(dist<meniscus)discard_fragment();
    float razor=exp(-(dist-meniscus)*3.26);
    float shimmer=powr(saturate(.42+fracture+.67*ripple),3.4);
    float3 glimmer=mix(float3(.168,.554,.795),float3(1.8,.57,.139),smoothstep(33.,36.,t));
    lit+=glimmer*(razor*(.136+1.88*shimmer)+shimmer*.474)*exp(-.14*dist);
  }else if(abs(a.p.y)<1.6 && dist<2.1)discard_fragment();
  float splash=smoothstep(0.,.38,abs(uv.x))*pow(max(0.,1.-abs(a.p.y)*.166),2.);
  lit+=splash*float3(.12,.19,.176)*pow(grime,3.);
  float ripplefade=smoothstep(.07,.42,abs(ray.y));
  lit*=.75+.26*patch+.33*ripplefade;
  if(t>10.1&&t<30.2){
    float rippleLight=powr(saturate(dot(n,normalize(float3(.19,.902,.411)))),37.);
    lit+=float3(.116,.145,.181)*rippleLight*(.56+.64*patch);
  }
  if(a.sun.w>0.){
    float2 basin=q.xz-float2(-763.,-381.);
    float wash=length(basin*float2(.56,1.));
    float swirl=fb(q.xz*.27+oi+t*.56);
    float crest=sin(wash*1.24-5.31*t+4.*swirl)*.5+.5;
    float sheet=1.-smoothstep(5.,56.,wash-9.*swirl);
    float3 pool=lit*.45+float3(.034,.091,.154)*(.42+.91*oi);
    pool*=mix(.38,1.,smoothstep(67.,180.,abs(basin.x)));
    pool+=sheet*float3(.44,.56,.59)*pages.sample(tiles,basin*.096+t*.18+.15*swirl,18).a;
    pool+=sheet*float3(.28,.44,.58)*(.31+.63*swirl+.34*crest);
    lit=mix(lit,pool,a.sun.w);
  }
 }else if(mat==10){
  float ff=fb(float2((q.x+q.z)*1.22+.52*grime,q.y*.135+subTime*2.71));
  ff+=.34*pow(1.-smoothstep(.0,14.,q.y),2.);
  if(ff<.412)discard_fragment();
  lit=float3(.43,.507,.549)*(.26+.96*ff)*(.47+grime*.92);
 }else if(mat==9){
  float2 uv=q.xz+float2(-.062,.031)*subTime;
  float layer=fb(uv*.167+float2(grime,oi));
  float crust=fb(uv*.102+layer*1.76+.32*grime);
  float cracks=abs(crust-.49);
  float veins=pow(saturate(1.-cracks*(21.-6.*grime)),2.17);
  float inferno=smoothstep(4070.,4240.,s);
  float heat=.018+1.44*pow(saturate((oi-.23)*1.43),1.56);
  float3 rock=float3(.015,.013,.014)+float3(.062,.041,.033)*grime;
  rock+=float3(.27,.21,.199)*(.19+.61*grime)*smoothstep(.57,.78,layer)*(.51+inferno);
  lit=rock+float3(2.77,.393,.063)*heat*(.073+veins+.368*exp(-cracks*47.));
  lit*=1.-.48*inferno;
  lit+=float3(.191,.083,.024)*exp(-cracks*6.)*oi+float3(.084,.111,.148)*pow(grime,2.1)*inferno;
  lit=mix(lit,float3(.509,.119,.039)+oi*float3(.38,.108,.01),smoothstep(209.,762.,dist)*.85);
 }else if(mat==15){
  float edgeNoise=fb(float2((q.x+q.z)*.72+oi*1.62,q.y*.361-subTime*3.));
  float heat=fb(coord*float2(.55,.61)+float2(.31*subTime,-1.85*subTime)+oi*2.23+edgeNoise*.721);
  heat+=.19*edgeNoise-.106;
  heat+=.12*exp(-abs(q.y)*.76);
  if(heat<.438)discard_fragment();
  lit=mix(float3(.27,.041,.006),float3(5.45,1.532,.206),smoothstep(.42,.796,heat));
 }else if(mat==5){
  float3 d=q-a.gate.xyz;
  float2 xy=float2(d.x,-dot(d,float3(0,.959,.283)))/114.;
  float2 uv=float2(364.+232.*xy.x+80.*xy.y,539.+44.*xy.x+326.*xy.y)/float2(800,966);
  float3 p0=relief.sample(sam,uv).rgb;
  lit=p0*p0*float3(1.27,.929,.65)*(.34+.54*abs(n.z))*(.6+.78*oi);
  lit+=float3(.059,.028,.009)+golden*.18*pow(saturate(1.-length(xy)),3.);
 }else if(mat==3){
  lit*=.56+.51*abs(sin((q.x+q.z)*7.3));
 }else if(mat==6)lit+=c*(.088+rim*.4+nd*.15+facing);
 else if(mat==8)lit+=c*(.18+.33*patch);
 else if(mat==11)lit+=float3(.072,.14,.17)*rim*oi*2.1;
 if(mat==0||(mat==37&&!apron)||mat==3||mat==29||mat==30||mat==6||mat==8||mat==9||mat==67||mat==38||mat==39){
   uint k=mat==67?0:mat==37?2:mat==8?5:mat==9?4:mat==6||mat==39?8:mat==29||mat==30?3:mat==3?7:wet>.5?6:s>4100.?3:1;
   float size=mat==37?.082:mat==8?.34:mat==67?.26:mat==9?.207:mat==29?.12:mat==30?.14:.16;
   float2 uv=planeUV(q,n)*size;
   float3 enhanced=timber(pages,env,k,uv,q,n,ray,sun,a,.81,lit);
   lit=mix(lit,enhanced,(1.-smoothstep(360.,960.,dist))*(1.-outer));
   if(mat==29||mat==30){
     float3 reflection=skyReflection(env,reflect(ray,n),.29,t);
     lit+=reflection*(.095+.33*rim)*float3(.74,.83,.91);
     lit+=golden*.312*rim*smoothstep(.34,.77,grime);
   }
 }
 if(mat==91)n=normalize(mix(n,mappedNormal(n,q,planeUV(q,n)*.21,pages.sample(tiles,planeUV(q,n)*.21,5).rgb,.84),hot*.81));
 if(mat!=9&&mat!=15&&mat!=50&&mat!=51&&mat!=52)lit+=hot*float3(.831,.166,.033)*(.22+oi*.76)*saturate(.56-.6*n.y)*exp(-abs(q.y)*.023);
 if(t>3.01&&t<54.98&&mat!=1&&mat!=7&&mat!=13&&mat!=15&&mat!=17&&mat!=31&&(mat<40||mat>=88)){
  float3 sp=localSpace(q+n*.091,a);
  float boundary=max(max(abs(sp.x),abs(sp.y)),abs(sp.z));
  if(boundary<1.){
   constexpr sampler PCF(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::greater_equal);
   float2 uvShadow=sp.xy*float2(.5,-.5)+.5;
   float bias=.00039*(1.8-.56*nd);
   float sunlit=0;
   for(int k=0;k<8;k++){
    float f=float(k)*2.4;
    sunlit+=aisle.sample_compare(PCF,uvShadow+float2(sin(f),cos(f))*(.00036*sqrt(1.+k)),.5+.5*sp.z+bias)*.125;
   }
   float fadeOut=(1.-smoothstep(.66,.991,boundary))*smoothstep(3.1,4.22,t)*(1.-smoothstep(53.,54.87,t));
   float shade=(1.-sunlit)*fadeOut;
   lit*=1.-shade*float3(.521,.446,.324)*mix(1.,.43,hot);
   lit+=float3(.0028,.0048,.011)*shade;
  }
 }
 float3 fog=a.fog.xyz*mix(.68,.91,smoothstep(11.,13.,a.u.w));
 if(mat==8){
  lit*=.42+.46*grime;
  lit*=.752+.25*smoothstep(.04,.17,fract(q.y*.51));
  lit+=c*(.33+.62*patch)*pow(saturate(dot(ray,sun)),9.)*(.34+.7*grime);
 }
 if(mat==6&&s>3830)lit+=float3(.19,.223,.255)*saturate(n.y)*(.22+.63*rim)*patch;
 if(mat==0||mat==6)lit+=float3(.79,.242,.039)*rim*.36*smoothstep(4310.,4520.,s)*(1.-smoothstep(4820.,5020.,s));
 float altitude=saturate(q.y*.021);
 float citylight=smoothstep(20.,22.,a.u.w)*(1.-smoothstep(29.,31.,a.u.w));
 fog+=citylight*float3(.012,.052,.12);
 if(mat==0||mat==4||mat==3)lit+=citylight*float3(.016,.025,.062)*patch;

 float dsun=length(ray-sun);
 fog+=golden*(.26*exp(-dsun*4.61)+.016/(dsun*dsun*7.2+.051));
 float vapor=fb(q.xz*.013+q.y*.002+float2(.31*sin(t*.104719755),.31*cos(t*.104719755)));
 float density=a.realm.z*(.86+.33*vapor)*(1+.96*exp(-abs(q.y-10)*.054)*vapor);
 float air=1.-smoothstep(3.88,5.1,a.u.w)+smoothstep(53.,55.2,a.u.w); density*=mix(.63,.066,air);
 if(mat==30||mat==31)density*=.334;
 if(mat==29)density*=.456;
 if(mat>=80&&mat<=87)density*=.299;
 if(mat>=50&&mat<=52)density*=.515;
 if(mat==70||mat==74)density*=.54;
 float visit=a.sun.w;
 bool pine=mat==0 && abs(i.rgb.g-.2392)<.002 && abs(i.rgb.r-.1451)<.002 && abs(i.rgb.b-.1922)<.002;
 if(pine && visit>.0){
    if(grime<.266)discard_fragment();
    lit=mix(lit,float3(.019,.042,.039)*(.32+1.4*oi)+golden*nd*grime*.091,visit);
 }
 if(mat>=37||pine){
   float ridge=mat==37&&i.rgb.x<.31?1.:0.;
   if(mat>=88||apron)ridge=.041;
   if(mat==91)ridge=.85;
   density=mix(density,.000325+.00032*exp(-abs(q.y-10.)*.042)+.00204*ridge,visit);
 }
 else if(mat!=2)density*=1.+.49*visit;
 float d=exp(-max(0.,dist-1.9)*density);
 float3 col=mix(fog,lit,pow(d,1.14));
 if(mat==36)col=mix(col,fog,.86*(1.-outer));
 if(mat==1&&q.y>157.&&dist>210.&&s>0.)col=mix(col,fog,.63*(1.-outer));
 float temple=(1.-smoothstep(9.,12.8,a.u.w));
 float haze=exp(-abs(q.y-(18.+30.*temple))*.031)*vapor*vapor*smoothstep(6.,96.,dist);
 col=mix(col,fog,haze*(.51+.76*temple)*(1.-visit*.86));
 col+=float3(.37,.27,.174)*pow(saturate(vapor),4.)*temple*(1.-visit*.93)*smoothstep(80.,330.,dist);
 if(mat>=80&&mat<=87){
   col=mix(col,lit,.23);
   float bank=fb(q.xz*.017+float2(.003*q.y,.06*t));
   float seaHaze=exp(-max(0.,q.y-3.)*.056)*smoothstep(39.,147.,dist);
   col=mix(col,fog*.87,seaHaze*(.47+.28*bank));
   col+=golden*(.18+.108*vapor)*exp(-dsun*6.7)*smoothstep(48.,220.,dist);
 }
 if(mat==29||mat==30)col=mix(col,lit*1.15,.251);
 if(mat==30){
  float rimLit=1.-smoothstep(.12,.62,dot(-ray,n));
  float wick=powr(saturate(dot(n,normalize(float3(.33,.88,-.39)))),2.);
  col+=float3(.068,.102,.147)*(.42*up+.57*wick+.54*rimLit)*(.39+.57*oi);
  col+=float3(.216,.065,.012)*saturate(.47-n.y)*powr(oi,1.74);
 }
 float holy=1.-smoothstep(.0,1.,abs(a.u.w-15.46)/4.1);
 col*=1.-.34*holy*smoothstep(165.,380.,dist)*(1.-nd*.26);
 if(wet<.9)col+=float3(.56,.167,.031)*smoothstep(4.,80.,q.y)*rim*rim*.6*smoothstep(40.,42.,t)*(1.-smoothstep(51.7,53.,t));
 if(wet>.0){
  float shaft=fb((ray.xz+ray.yy*.37)*float2(9.,2.1)+a.p.xz*.003+t*.026);
  float3 sea=float3(.017,.167,.184)*(.5+shaft*.81+1.44*max(0.,ray.y))+float3(.23,.449,.453)*pow(saturate(dot(ray,sun)),10.)*shaft;
  float caustic=fb(float2(q.x*.79,q.z*1.03)+float2(.22*t,q.y*.17));
  float rays=fb(float2(ray.x*7.6+ray.z*7.2,ray.y*1.2)+a.p.xz*.006+sin(t*.92)*.18);
  sea+=float3(.091,.421,.454)*pow(saturate(rays*1.125),4.1)*(.27+.99*smoothstep(.1,.45,ray.y));
  float3 animal=lit*float3(.421,.89,1.288)+float3(.038,.17,.213)*pow(saturate(.84-abs(caustic-.49)*3.6),4.)*up;
  float2 pool=(q.xz+float2(q.y*.37,-q.y*.19))*.21+float2(t*.128,-t*.186);
  float causticField=fb(pool+.64*fb(pool*1.67));
  float crestline=powr(max(0.,1.-abs(causticField-.527)*7.26),3.);
  if(mat!=2&&mat!=9&&mat!=43)animal+=float3(.12,.411,.576)*up*crestline*(.22+.79*rays);
  if(mat==11)animal+=float3(.104,.19,.22)*rim*(.33+.94*up);
  float3 seaShade=mix(sea,animal,exp(-((mat==53||mat==54||mat==55)?.0059:mat==11?.0073:(mat==43?.052:.0131))*dist));
  float froth=(1.-smoothstep(0.,.51,abs(t-30.19)))*.76+(1.-smoothstep(0.,.42,abs(t-36.96)))*.33;
  seaShade=mix(seaShade,float3(.28,.574,.64),froth*(.137+.82*causticField)*smoothstep(.1,11.,dist));
  float heat=smoothstep(35.33,37.28,t)*smoothstep(.015,.43,ray.y+.13)*(1.-smoothstep(36.96,37.38,t));
  seaShade=mix(seaShade,float3(.982,.291,.066)*(.22+.8*shaft),heat*.875);
  col=mix(col,seaShade,wet);
 }
 if(wet<.95&&outer<.9){
  float f=0;float3 vap=0;float3 view=normalize(p);
  float fogY=temple*46.*(1.-visit*.73)+6.;
  float width=temple*27.*(1.-visit*.59)+7.;
  float strength=temple*.63+.25;
  for(int j=0;j<6;j++){
   float d1=(float(j)+.7)/6.;
   float3 mid=a.p.xyz+view*(d1*d1*min(dist,420.));
   float b=abs(mid.y-fogY)/(width+.09*dist*d1);
   float grain=n2(mid.xz*.009+float2(mid.y*.007,t*.017))*.64+n2(mid.xz*.036+float2(mid.y*.04-.076*t,-mid.y*.04))*.36;
   f+=saturate(grain*2.29-1.016)*exp2(-1.5*b*b)*d1*.49;
  }
  float layer=saturate(f*strength*smoothstep(14.,187.,dist))*(1.-outer)*(1.-wet);
  col=mix(col,fog*1.52,layer*(1.-.43*visit));
 }
 if(visit>.0001 && !pine && mat<37 && mat!=2 && mat!=5 && mat!=13 && (mat<18||mat>20)){
   float far=visit*smoothstep(335.,938.,dist);
   if(mat==36)far=max(far,visit*.975);
   if(far>.0001){
     float3 distant=skyLight(ray,a);
     col=mix(mix(col,a.fog.xyz*.64,visit*smoothstep(263.,592.,dist)),distant,far);
   }
 }
 if(outer>0.){
  float radius=length(q.xz);
  float3 base=mix(float3(.11,.31,.268),float3(.14,.235,.34),smoothstep(60.,194.,s));
  base=mix(base,float3(.21,.157,.217),smoothstep(970.,1160.,s));
  base=mix(base,float3(.057,.39,.393),smoothstep(2010.,2240.,s));
  base=mix(base,float3(.59,.20,.049),smoothstep(3010.,3180.,s));
  base=mix(base,float3(.30,.066,.037),smoothstep(4030.,4320.,s));
  float3 outc=lit*(.70+.64*up)+base*(.13+.21*oi)*smoothstep(-100.,32.,q.y);
  float3 tone=base;
  float sig=saturate(.37+.56*sin(s/960.));
  float3 morning=float3(.811,.533,.336)*(.2+sig);
  float3 shadow=mix(float3(.108,.17,.224),morning,.18+.74*sig);
  float zMask=smoothstep(-65.,66.,q.y);
  outc+=shadow*(.22+.73*sig)*(.12+.67*pow(vapor,2.))*zMask;
  outc+=morning*pow(max(0.,dot(n,normalize(float3(.11,.36,.82)))),4.)*zMask*.41;
  if(mat==9)outc=mix(outc,base*.42,.57);
  if(mat==1||mat==17)outc*=1.48;
  if(mat==6&&q.y>78.)outc+=float3(.21,.098,.027);
  if(mat==2)outc=base*(.21+.97*vapor)+float3(.11,.091,.086)*oi;
  if(mat==16)outc=lit*.41+float3(.012,.015,.026);
  float sect=abs(fract((s+900.)/1005.31+.5)-.5);
  float ridges=(exp(-sect*124.)*.93+exp(-abs(radius-1503.)*.052)*.98+exp(-abs(radius-277.)*.056)*.34)*zMask;
  float aureole=1.-smoothstep(30.,180.,abs(q.x)*.84+abs(q.z)*.33);
  outc+=float3(.92,.587,.32)*(ridges+.28*aureole);
  float mist=fb(q.xz*.0035+float2(q.y*.003,.1));
  outc+=mix(shadow,base,.27)*pow(mist,2.)*.88*zMask;
  float3 sp=sundial(q);
  float2 shadeUV=sp.xy*float2(.5,-.5)+.5;
  constexpr sampler pcf(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::greater_equal);
  float sunVis=0.;
  for(int u=-1;u<=1;u++)for(int v=-1;v<=1;v++)sunVis+=eclipse.sample_compare(pcf,shadeUV+float2(u,v)*.00044,.5+.5*sp.z+.00088)/9.;
  if(mat!=1&&mat!=7&&mat!=13&&mat!=17&&mat!=5){
   outc*=mix(float3(.204,.257,.34),float3(1.12,1.086,1.),sunVis);
   outc+=.019*float3(.29,.48,.91)*vapor;
  }
  if(mat==5)outc=outc*.78+float3(.56,.28,.054);
  if(mat==0&&q.y>18.&&s>4200.&&s<4980.)outc+=float3(.054,.096,.174)*up;
  if(mat==1&&q.y>90.&&s>4200.&&s<4980.)outc*=.38;
  float3 penumbra=mix(float3(.124,.165,.218),float3(.48,.337,.196),.56*sig);
  float strata=smoothstep(-23.,42.,q.y)*(1.-smoothstep(11.,141.,q.y));
  outc+=penumbra*strata*pow(saturate((vapor-.21)*2.4),3.)*.76;
  outc*=float3(.74,.786,.874);
  if(mat==9)outc*=float3(.51,.47,.391);
  col=mix(col,outc,outer);
 }
 return half4(half3(min(col,float3(12))),half(mat==41?alpha:z));
}

float3 film(float3 c){
 float3 x=max(0.,c-.00364);
 return saturate((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14));
}
// Integrate a bank of wind-driven mist, truncated by the nearest surface.
float n3(float3 pt) {
 float slice=floor(pt.y);
 float phase=fract(pt.y);
 float2 uv=pt.xz+slice*float2(19.,-37.);
 return mix(n2(uv),n2(uv+float2(19.,-37.)),phase*phase*(3.-2.*phase));
}
float drift(float3 pos,float time){
 float3 p=pos-float3(2.22,.33,.39)*time;
 float b=n3(p*.038);
 p=p.yzx*2.3+float3(.27,.32,.64)*b;
 float u=n3(p*.041-.1*time);
 p=p.zxy*2.7+float3(.66,.6,.54)*u;
 float w=n3(p*.041-.075*time);
 return b*.48+u*.312+w*.208;
}
// A local density integral over an ellipsoid, also clipped at the front surface.
float boil(float3 cam,float3 ray,float farZ,float3 centre,float3 size,float t){
 float3 pos=(cam-centre)/size,heading=ray/size;
 float k=rsqrt(dot(heading,heading));
 float mid=-dot(pos,heading)*k*k;
 float d=clamp(mid,.0,farZ);
 float3 x=pos+d*heading;
 float h=dot(x,x);
 if(h>4.)return 0.;
 float3 at=cam+d*ray;
 float amp=drift(at-t*float3(.61,2.14,.73),t*.89);
 float billow=drift(at*2.13+amp*6.7-t*float3(1.32,4.7,.61),t*1.71);
 return exp(-h*1.41)*smoothstep(.158,.663,amp*.46+.54*billow)*smoothstep(-1.58,.2,(farZ-mid)/k)*smoothstep(.0,.37,farZ/k);
}
float3 mountainAir(constant Push &a,float3 color,float3 ray,float z,float noise){
 float t=a.u.w;float3 cam=a.p.xyz;
 float3 light=a.sun.xyz;
 float farZ=z*length(ray);
 ray=normalize(ray);
 float cirrus=0.,low=0.,g=0.;
 float loop=min(farZ,716.);
 float down=saturate(-ray.y);
 if(cam.y+min(ray.y,0.)*loop<122.){
  for(int j=0;j<35;j++){
   float s=(float(j)+.123+.737*noise)/35.;
   float3 p=cam+ray*s*loop;
   if(p.y>121.||p.y<-.32)continue;
   float grain=drift(p*float3(.627,1.027,.627),t*.53);
   float foot=exp2(-powr(abs(p.y-16.)/(10.+grain*12.),2.));
   float band=exp2(-powr(abs(p.y-58.-7.*sin(p.x*.039))/(9.+grain*21.),2.));
   float density=smoothstep(.356,.713,grain);
   low+=foot*density;
   cirrus+=band*smoothstep(.468,.803,grain);
   g+=max(0.,grain-.55)*foot;
  }
 }
 float glow=pow(saturate(dot(ray,light)),7.);
 float distanceFade=smoothstep(4.,129.,loop);
 float opacity=1.-exp2(-distanceFade*loop/35.*(.015*low+.0068*cirrus+.011*g));
 float3 vapor=mix(float3(.379,.516,.638),float3(1.01,.843,.594),pow(glow,1.48));
 color=mix(color,vapor,opacity);
 float white=boil(cam,ray,farZ,float3(-763.,123.,-343.),float3(21.,8.1,14.),t)*2.12;
 white+=boil(cam,ray,farZ,float3(-770.,119.,-354.),float3(24.,4.,13.),t)*1.33;
 white+=boil(cam,ray,farZ,float3(-764.,7.,-383.),float3(43.,15.,26.),t)*2.75;
 white+=boil(cam,ray,farZ,float3(-765.,4.,-394.),float3(85.,5.,35.),t)*1.82;
 white+=boil(cam,ray,farZ,float3(-830.,7.,-381.),float3(23.,24.,17.),t)*2.63;
 white+=boil(cam,ray,farZ,float3(-830.,50.,-382.),float3(14.,48.,17.),t)*.56;
 white+=boil(cam,ray,farZ,float3(-852.,38.,-390.),float3(18.,21.,19.),t)*.51;
 white+=boil(cam,ray,farZ,float3(-862.,39.,-367.),float3(5.,19.,8.),t)*.68;
 white+=boil(cam,ray,farZ,float3(-865.,9.,-373.),float3(19.,14.,15.),t)*1.35;
 white+=boil(cam,ray,farZ,float3(-834.,90.,-343.),float3(51.,10.,34.),t)*.66;
 white+=boil(cam,ray,farZ,float3(-719.,112.,-352.),float3(59.,8.,36.),t)*.42;
 white+=boil(cam,ray,farZ,float3(-766.,49.,-378.),float3(27.,62.,11.),t)*.43;
 color=mix(color,vapor*float3(.91,.997,1.091),1.-exp2(-white));
 return color;
}
// TITLE_FUNCTIONS
kernel void printFilm(constant Push&a[[buffer(0)]],texture2d<half,access::sample> tex[[texture(0)]],texture2d<float,access::write> out[[texture(1)]],texture2d<float> atlas[[texture(2)]],depth2d<float> aisle[[texture(3)]],texture2d<half,access::read_write> exposureSum[[texture(4)]],uint2 gid[[thread_position_in_grid]]){
 if(a.pr.w<0.){
    float2 code=float2(tex.read(gid).rg);
    uint r=uint(round(code.x));
    if(abs(code.x-float(r))>.01||abs(code.y-float((r*73)%251))>.01)r=255;
    out.write(float4(float(r)/255.,0,0,1),gid);return;
 }
 float2 res=a.meta.xy,uv=(float2(gid)+.5)/res;
 float2 centered=uv-.5;float noise=hash(float2(gid)+fract(a.u.w*.937));
 float3 ray=camray(uv,a);
 float4 src=float4(tex.read(gid));float z=src.a;
 float3 k=a.p.xyz-a.pp.xyz+ray*z;
 float2 pre=.5+.5*float2(dot(k,a.pr.xyz),-dot(k,a.pu.xyz)*a.r.w)/(max(.05,dot(k,a.pf.xyz))*a.pp.w);
 float2 v=pre-uv;
 float m=length(v*res);
 v*=min(.77,84./max(.01,m));
 float3 accum=src.rgb;
 float mass=1.;
 if(m>.33){
  for(int j=0;j<16;j++){
   float t=(float(j)+noise)/16.-.5;
   float4 q=float4(tex.sample(sam,uv+v*t,level(0)));
   float wt=mix(.84,.26,smoothstep(1.12,2.22,q.a/z));
   accum+=q.rgb*wt;mass+=wt;
  }
 }
 float3 c=accum/mass;
 if(z<290.&&z>1.1){
  float oc=0.;float base=max(z*.004,.051);
  for(int n=0;n<8;n++){
   float angle=float(n)*2.4;
   float2 ds=float2(cos(angle),sin(angle))*(3.+n*1.7)/res;
   float dz=float(tex.sample(sam,uv+ds,level(1.)).a);
   oc+=smoothstep(base,base*4.,z-dz)*(1.-smoothstep(.031*z,.241*z,z-dz));
  }
  c*=1.-.046*oc;
 }
 float3 l3=float3(tex.sample(sam,uv,level(3)).rgb),l5=float3(tex.sample(sam,uv,level(5)).rgb),l7=float3(tex.sample(sam,uv,level(7)).rgb);
 float3 bloom=max(l3-.45,0.)*.17+max(l5-.32,0.)*.21+max(l7-.21,0.)*.097;
 float3 sun=a.sun.xyz;
 float sz=dot(sun,a.f.xyz);
 if(sz>.33&&a.meta.z<.99){
  float2 sunuv=.5+.5*float2(dot(sun,a.r.xyz),-dot(sun,a.u.xyz)*a.r.w)/(sz*a.p.w);
  float2 step=(sunuv-uv)/22.;
  float sum=0;
  for(int i=0;i<17;i++){
   float4 light=float4(tex.sample(sam,uv+step*(i+noise),level(2.3)));
   sum+=clamp(light.r-.235,0.,2.1)*smoothstep(23.,167.,light.a);
  }
  c+=a.dusk.xyz*sum*.0056*(1.-a.meta.z);
 }
 if(a.sun.w>0.)c=mix(c,mountainAir(a,c,ray,z,noise),a.sun.w);
 // Meru rises through a bank of cloud. Its depth is anchored to the ridge,
 // so the distant fleet fades behind the temple, not in front of the falls.
 float summit=smoothstep(4.08,4.59,a.u.w)*(1.-smoothstep(7.09,7.79,a.u.w));
 if(summit>.0){
   float ridge=dot(float3(-760.,132.,-256.)-a.p.xyz,a.f.xyz);
   float3 h=a.p.xyz+ray*max(332.,ridge+152.);
   float2 plane=float2(h.x+.41*h.z,h.y*1.44-.57*h.z);
   float scud=fb(.0067*plane+.018*a.u.w);
   float wisps=fb(.025*plane+scud*2.);
   float puff=smoothstep(.22,.88,.68*scud+.32*wisps);
   float fog=smoothstep(max(206.,ridge+52.-93.*puff),max(432.,ridge+192.-64.*puff),z);
   float side=smoothstep(-.51,.69,normalize(ray).x+.15*puff);
   float3 grey=mix(float3(.169,.225,.276),float3(.675,.575,.442),side)*(.54+.68*puff+.13*wisps);
   c=mix(c,grey,summit*fog);
 }
 // The camera skims two waterlines. Broken reflections in a shallow film
 // diffuse the lanterns and the approaching fire for only the crossing itself.
 float surf=min(abs(a.u.w-30.19),abs(a.u.w-36.96));
 if(surf<.28){
   float swell=1.-smoothstep(.025,.276,surf);
   float2 P=(uv-.5)*float2(2.387,1.);
   float2 field=(P+.21*ray.xz)*(1.-.284*swell)-float2(0.,a.u.w*1.33);
   float break1=fb(field*float2(4.75,5.61));
   float break2=fb(field.yx*float2(13.72,9.28)+break1);
   float2 bend=float2(break2-.533,break1-.539);
   float2 refractUV=uv+bend*float2(.213,.276)*swell+.064*P*swell;
   float3 wash=float3(tex.sample(sam,refractUV,level(3.68)).rgb);
   float line=powr(saturate(1.-abs(break2+.279*break1-.669)*13.),2.1);
   float grit=powr(saturate(fb(field*float2(32.,47.)+break2*2.)),6.);
   float3 sunlit=mix(float3(.314,.661,.952),float3(1.48,.641,.261),smoothstep(33.,36.,a.u.w));
   float3 spray=mix(float3(.157,.41,.573),float3(.53,.421,.299),smoothstep(33.,36.,a.u.w));
   c=mix(c,wash,swell*(.293+.628*break2));
   c=mix(c,spray,swell*(.077+.285*break1));
   c+=sunlit*swell*(.061*line+grit*.73)*(.426+break1);
 }
 c+=bloom;
 c+=a.meta.z*(max(l5-.095,0.)*.12+l7*.14);
 if(a.gate.w>0.)c+=a.gate.w*(max(l5-.178,0.)*.13+l7*.022);
 c=devotionalLight(c,uv,ray,z,noise,a,aisle);
 // The last ember in the nave catches the bell, then gives way to the open sky.
 float dt=a.u.w-60.*step(30.,a.u.w);
 if(abs(dt)<1.52){
   float shut=closure(dt);
   float3 axis=normalize(float3(0.,-.48,.87727));
   float3 up=float3(0.,axis.z,-axis.y);
   float3 core=float3(0.,70.,-170.)-axis*(4230.+3100.*.147);
   float reach=dot(core-a.p.xyz,axis)/max(.16,dot(ray,axis));
   float3 off=(a.p.xyz+ray*reach-core)/3100.;
   float2 q=float2(off.x,dot(off,up));
   float radius=length(q);
   float toll=exp(-powr(abs(dt+.756)*6.2,2.));
   float breath=exp(-powr(abs(dt-.873)*5.8,2.));
   float intensity=(.37+1.32*toll+.94*breath)*smoothstep(.33,.97,shut)*(1.-smoothstep(1.03,1.39,abs(dt)));
   float halo=exp(-radius*34.);
   float centre=exp(-dot(q,q)*9176.);
   c+=intensity*(float3(1.58,.749,.191)*halo+float3(5.38,3.04,1.19)*centre);
 }
 c=captions(c,uv,a,atlas);
 c=signature(c,ray,a,atlas);
 if(a.pr.w>1.5){
   if(a.pf.w>.5)c+=float3(exposureSum.read(gid).xyz);
   if(a.pf.w+1.5<a.pr.w){
      exposureSum.write(half4(half3(c),1.h),gid);
      return;
   }
   c/=a.pr.w;
 }
 float vign=saturate(dot(centered,centered)*1.28);
 c*=mix(1.083,.47,vign);
 float exposure=mix(.48,.358,a.meta.z);
 exposure*=1.-.32*smoothstep(20.,22.,a.u.w)*(1.-smoothstep(29.,31.,a.u.w));
 c=film(c*exposure);
 float l=dot(c,float3(.24,.67,.09));
 c=mix(float3(l),c,.714);
 c*=float3(1.01,1.013,.986);
 c=pow(saturate(c),float3(.536))+(noise-.5)*.025;
 out.write(float4(c,1.),gid);
}
