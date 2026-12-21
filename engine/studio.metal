// Surface roughness, bent normals and a separate emissive volume pass.
constexpr sampler tiles(coord::normalized, address::repeat, filter::linear, mip_filter::linear);
constexpr sampler cubeFilter(coord::normalized,address::clamp_to_edge,filter::linear);
float3 lightMap(texture2d_array<float> env,float3 v,uint layer,float lod){
 float2 st=float2(atan2(v.z,v.x)*.15915494+.57,.5-asin(clamp(v.y,-1.f,1.f))*.31830989);
 return env.sample(tiles,st,layer,level(lod)).rgb;
}
float3 skyReflection(texture2d_array<float> env,float3 v,float r,float t){
 float3 a=lightMap(env,v,0,1.+r*6.);
 float3 b=lightMap(env,v,1,1.+r*6.);
 return mix(a,b,smoothstep(7.,13.,t)*(1.-smoothstep(49.,55.,t)));
}
float3 mappedNormal(float3 n,float3 p,float2 uv,float3 map,float power){
 float3 dx=dfdx(p),dy=dfdy(p);
 float2 du=dfdx(uv),dv=dfdy(uv);
 float3 a=cross(dy,n),b=cross(n,dx);
 float3 T=a*du.x+b*dv.x,B=a*du.y+b*dv.y;
 float gain=rsqrt(max(1e-15,max(dot(T,T),dot(B,B))));
 return normalize(n+power*gain*(T*(map.x*2.-1.)-B*(map.y*2.-1.)));
}
float2 planeUV(float3 p,float3 n){
 float3 an=abs(n);
 if(an.y>an.x&&an.y>an.z)return p.xz;
 if(an.z>an.x)return float2(p.x,-p.y);
 return float2(p.z,-p.y);
}
float3 timber(texture2d_array<float> pages,texture2d_array<float> env,uint k,float2 uv,float3 q,thread float3& n,float3 ray,float3 s,constant Push&a,float power,float3 base){
 float4 surf=pages.sample(tiles,uv,2*k);
 float3 normal=pages.sample(tiles,uv,2*k+1).rgb;
 n=mappedNormal(n,q,uv,normal,power);
 float rough=clamp(surf.a*.76,.16,.86);
 float3 r=reflect(ray,n);
 float3 envSpec=skyReflection(env,r,rough,a.u.w);
 float NdotL=saturate(dot(n,s));
 float fres=powr(saturate(dot(ray,n)+1.),3.);
 float polish=powr(saturate(dot(s,r)),mix(152.,13.,rough));
 float3 c=base*mix(float3(1.),surf.rgb*1.59+.17,.94);
 c+=envSpec*(.031+.101*fres)*(.93-.72*rough)*(.36+NdotL);
 c+=a.dusk.rgb*polish*(.046+.21*fres)*(.92-rough);
 return c;
}
float2 gasSample(texture3d<float> gas,float3 g,int f){
 float3 cell=float3(f%8,(f/8)%5,f/40);
 return gas.sample(cubeFilter,(cell*64.+.5+g*63.)/float3(512.,320.,320.),level(0.)).rg;
}
half4 volumes(Out i,constant Push& a,float3 ray,float distance,texture3d<float> gas,texture3d<float> vapor,float opaqueDistance){
 bool cloud=i.kind==63;
 float r=i.info*.001;
 float3 loc=i.extra;
 float3 scale=r*float3(1.,cloud?.41:1.,1.);
 float3 eye=(a.p.xyz-loc)/scale;
 float3 inv=scale/(ray+1.e-8);
 float3 b=(-1.-eye)*inv,e=(1.-eye)*inv;
 float3 l=min(b,e),h=max(b,e);
 float near=max(max(l.x,l.y),l.z),far=min(min(h.x,h.y),h.z);
 if(near>far||far<=.01||abs(distance-near)>abs(distance-far))discard_fragment();
 float t=a.u.w;
 if(cloud&&(t<2.75||t>11.1))discard_fragment();
 if(!cloud&&(t<36.38||t>46.9))discard_fragment();
 // Stop integrating at the first opaque surface, including near the moving crest of the fog.
 far=min(far,opaqueDistance);if(far<=near+.001)discard_fragment();
 int count=cloud?14:23;
 float stepper=(far-near)/float(count);
 float3 c=0.;float tr=1.;
 float gust=.13*float(i.id&255);
 float tm=clamp((t-36.25)*17.55+float(i.id&255)*.072,0.,198.999);
 int frame=int(tm);
 float seed=hash(floor(i.pos.xy));
 for(int j=0;j<count;j++){
  float a1=near+stepper*(float(j)+.22+.56*seed);
  float3 g=(eye+ray/scale*a1)*.5+.5;
  g=clamp(g.xzy,0.,1.);
  if(cloud){
    float3 shift=float3(.028*sin(.54*t+3.*g.z),.021*cos(t*.51+5.*g.x),.012*sin(t*.94+7.*g.y));
    g=clamp(g+shift,0.,1.);
    float3 v=float3((float(i.id&1)*128.+.5+g.x*127.)/256.,g.yz*.986+.007);
    float d=vapor.sample(cubeFilter,v,level(0.)).x;
    float extinction=1.-exp(-d*d*stepper/r*2.75);
    float veil=smoothstep(0.,.15,g.z)*(1.-smoothstep(.81,1.,g.z));
    float2 bounds=smoothstep(.0,.185,g.xy)*(1.-smoothstep(.815,1.,g.xy));
    veil*=bounds.x*bounds.y;
    float scatter=.37+.59*g.z+.41*powr(saturate(dot(ray,a.sun.xyz)),5.);
    c+=tr*extinction*veil*(a.fog.xyz*scatter+float3(.351,.272,.185)*g.z*g.z);
    tr*=1.-extinction*veil;
  }else{
    g.x=clamp(g.x-.073*g.z*sin(t*1.81+gust),0.,1.);
    if((i.id&1)!=0)g.y=1.-g.y;
    float2 tex=mix(gasSample(gas,g,frame),gasSample(gas,g,frame+1),fract(tm));
    float fire=tex.x*tex.x;
    float atten=1.-exp(-(fire*16.+tex.y*.77)*stepper/r);
    float3 warm=mix(float3(.38,.029,.002),float3(4.87,.96,.143),smoothstep(.027,.37,fire));
    warm+=float3(4.2,3.7,1.54)*smoothstep(.39,.96,fire);
    c+=tr*atten*mix(float3(.049,.03,.024),warm,smoothstep(.007,.113,fire));
    tr*=1.-atten;
  }
  if(tr<.025)break;
 }
 float opacity=1.-tr;if(opacity<.006)discard_fragment();
 float show=cloud?(smoothstep(3.4,4.35,t)*(1.-smoothstep(7.4,10.5,t))):(smoothstep(36.7,37.15,t)*(1.-smoothstep(44.2,46.7,t)));
 c/=max(.005,opacity);
 if(!cloud)c=mix(c,a.fog.xyz,smoothstep(35.,351.,distance)*.79);
 return half4(half3(c),half(opacity*show*(cloud?.76:.94)));
}
