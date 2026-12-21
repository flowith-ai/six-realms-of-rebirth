// Detail is built in local coordinates rather than inferred from image position.
float3 candleArt(uint m,float3 q,float3 n,float3 r,float3 v,float time,texture2d_array<float> pages){
 float3 axis=normalize(float3(0.,-.48,.87727)),up=float3(0.,axis.z,-axis.y);
 float3 z=q*.0027;
 float3 warm=float3(1.,.404,.097);
 float rim=powr(saturate(1.+dot(n,r)),2.);
 float flick=.89+.076*sin(7.4351026*time+v.y*3.7)+.027*cos(13.50885*time+v.y);
 float grain=fb(z.xy+z.z+q.xy*.0009);
 float N=saturate(dot(n,up));
 if(m==76){
   float3 c=mix(float3(.51,.102,.024),float3(12.,6.7,2.2),smoothstep(.015,.44,v.x));
   c=mix(c,float3(10.,2.9,.42),smoothstep(.46,.88,v.x));
   return c*(1.-.78*rim)*flick;
 }
 if(m==75){
   float d=max(.0,v.x);
   float3 honey=mix(float3(.43,.144,.036),float3(.22,.046,.013),saturate(d*.33));
   return honey*(.154+.65*grain+.42*rim+.31*N)+warm*exp(-d*1.08)*(.47+.78*N+.39*rim)*flick;
 }
 float2 st=planeUV(q,n)*.00148;
 float4 f=pages.sample(tiles,st,m==78?2:16);
 float3 a=normalize(float3(q.x>0.?-.42:.42,.64,-.64));
 float line=saturate(dot(a,n)),spec=powr(saturate(dot(reflect(r,n),a)),14.);
 float y=dot(q+axis*4230.-float3(0.,70.,-170.),up)/3100.;
 float kick=exp2(-7.*abs(y+.46));
 float3 brass=mix(float3(.27,.109,.028),float3(.031,.081,.062),smoothstep(.31,.77,grain));
 if(m==78)return float3(.038,.043,.051)*(.18+.34*grain+.47*line)+kick*warm*(.08*N+.06*rim);
 if(m==72)return float3(.016,.008,.007);
 return (brass*(.07+.47*line+.35*rim)+warm*((.04+spec)*.62+kick*(.27*rim+.31*N+.04)))*(.35+f.r+.6*grain);
}
float3 hanging(uint m,float3 q,float3 n,float3 ray,float3 c,float3 attr,float t,float dist,texture2d_array<float> pages){
 float edge=powr(saturate(1.+dot(ray,n)),2.);
 float k=fb(q.xy*8.+q.z);
 float h=saturate(n.y);
 if(m==70){
    float d=abs(attr.y-.5)*2.;
    float vertical=abs(fract(attr.x+.5)-.5);
    float rib=mix(.15,1.,smoothstep(.015,.063,vertical));
    float l=abs(fract(attr.y*17.)-.5);
    float weave=1.-.51*(1.-smoothstep(.037,.178,l));
    float y=abs(fract((attr.y-.5)*1.24+.5)-.5);
    float band=.084+.916*(smoothstep(.008,.026,abs(y-.451)));
    float3 shade=mix(float3(1.59,.277,.061),float3(1.72,.67,.165),smoothstep(.1,1.,attr.z));
    if(attr.z>1.5)shade=float3(1.91,.978,.384);
    float inner=powr(saturate(1.-d*d),1.4);
    float fade=smoothstep(23.,90.,dist);
    float3 body=shade*(.24+.76*inner)*(.61+.68*k)*(.98-.5*edge);
    body+=float3(1.06,.576,.132)*powr(inner,4.)*(1.-edge)*.41;
    return body*mix(band*weave*rib,.59,fade);
 }
 if(m==71)return float3(.45,.171,.032)*(.42+.6*h+.57*k+.37*edge);
 if(m==72)return float3(.056,.019,.008)*(.4+h+k)+float3(.14,.041,.007)*edge;
 if(m==73)return float3(.42,.076,.028)*(.35+.54*k+.41*edge+.55*h);
 float2 u=planeUV(q,n)*.28;
 float4 ox=pages.sample(tiles,u,6);
 float3 nn=mappedNormal(n,q,u,pages.sample(tiles,u,7).rgb,.67);
 float light=powr(saturate(dot(nn,normalize(float3(.49,.76,-.32)))),4.);
 float flare=saturate(dot(nn,normalize(float3(.44,-.83,.12))));
 float side=powr(saturate(dot(reflect(ray,nn),normalize(float3(-.62,.24,-.61)))),17.);
 float3 steel=mix(float3(.048,.056,.062),float3(.136,.064,.038),smoothstep(.32,.68,ox.x));
 return .61*(steel*(.15+.9*light)+float3(.19,.235,.28)*(.83*light+.83*side+.64*edge)+float3(.38,.114,.019)*flare*flare*(.3+edge))*(.185+ox.y+.57*k);
}
float3 asura(uint m,float3 p,float3 n,float3 ray,float3 sun,texture2d_array<float> pages,texture2d_array<float> env,float t){
 float2 st=planeUV(p,n)*.193;
 uint page=m==85?10:m==81||m==83?2:16;
 float3 nm=pages.sample(tiles,st,page+1).rgb;
 float3 surface=pages.sample(tiles,st,page).rgb;
 float var=.056+1.16*surface.g+.217*fb(p.xy*.46+p.z*.29);
 n=mappedNormal(n,p,st,nm,m==81?.36:.55);
 float3 back=normalize(float3(.45,.42,.87));
 float3 key=normalize(float3(-.978,.651,.055));
 float3 sky=normalize(float3(.22,.81,-.45));
 float3 horizon=normalize(float3(-.51,-.15,-.65));
 float3 refl=reflect(ray,n);
 float3 light=float3(1.14,.774,.357);
 float3 fill=float3(.242,.328,.446);
 float fres=powr(1.-saturate(dot(n,-ray)),2.58);
 float rim=saturate(dot(n,back));
 float direct=saturate(dot(n,key));
 float occl=saturate(dot(n,sky));
 float sunspot=powr(saturate(dot(refl,sun)),57.);
 float high=powr(saturate(dot(refl,sky)),27.);
 float3 body=(.012+fill*(.054+.37*occl)+light*.121*direct)*(.36+.76*var);
 body+=light*(fres*(.76*rim+.39*saturate(dot(n,sun)))+.068*sunspot+.076*high);
 body+=fill*(.154+.38*var)*powr(saturate(dot(refl,horizon)),18.);
 if(m==81)return body*(.41+.37*var)+float3(.012,.014,.014)+float3(.083,.042,.021)*smoothstep(.57,.79,var)*direct;
 if(m==83)return body*.24+float3(.053,.072,.095)*fres;
 if(m==84)return float3(1.59,.432,.061);
 if(m==85)return body*.34+float3(.112,.023,.014)*(.32+1.1*direct+1.47*rim)*var;
 if(m==86)return body*.32+float3(.012,.136,.125)*(.21+var+high);
 if(m==87)return body+float3(.67,.48,.257)*(.28+direct);
 float3 brass=m==82?float3(.62,.347,.107):float3(.317,.159,.051);
 float aging=smoothstep(.51,.83,fb(p.xz*.34+p.y*.088));
 brass=mix(brass,float3(.055,.116,.096),.67*aging);
 float3 hdr=skyReflection(env,refl,.21,t);
 return brass*(.094+.39*direct+.214*occl+.17*fres+.62*rim+1.92*high+1.27*sunspot+.426*hdr)*(.17+var)+body*.24;
}
