#pragma once
// High-detail actors are placed in world space. All are outside the certified flight corridor.
size_t firstAtmos,lastAtmos;
void supplicant(float s,float off,float h,float turn,int pose){
 Station a(s);V z=unit(a.z*(-cosf(turn))+a.x*sinf(turn)),x=cross(Y,z);
 V p=a(off,h>=35.f?-.667f*h:-.41f);group(p+Y*h*.5,h*1.3,560);
 auto local=[=](float u,float v,float w){return p+x*(h*u)+Y*(h*v)+z*(h*w);};
 float lean=pose==1?.168f:.119f;
 piece("bones1",51,local(0,.445,0),x*h,Y*h,z*h,0,[=](Corner &v){
   if(v.slot>=9)return false;
   float f=ss(.06f,.41f,v.p.y);
   if(v.slot==0)return false;
   v.p.z+=lean*f;v.p.y-=f*.032f;
   return true;
 });
 // Tapered paired bones articulate the reach. Finger length and curl decrease towards the outer hand.
 for(float j:{-1.f,1.f}){
   float reach=j*off>0?-1.f:1.f;
   V shoulder=local(.088*j,.746,lean-.016f),elbow=local(j*.177,.633,lean+.055);
   V palm=local(j*(reach>0?.233f:.162f),.749f+reach*.047f,lean+.186f);
   V fore=unit(palm-elbow),across=unit(cross(fore,z)),back=cross(across,fore);
   U oldbone=0x464036;
   auto longBone=[&](V a,V b,float d){
    trunk(a,b,h*d,h*d*.79f,oldbone,9);
    bead(a,x*(d*h*1.32),Y*(d*h*1.22),z*(d*h*1.3),oldbone,10);
    bead(b,x*(d*h*1.14),Y*(d*h*1.33),z*(d*h*1.1),oldbone,9);
   };
   longBone(shoulder,elbow,.014f);
   for(float direction:{-1.f,1.f})longBone(elbow+across*(h*direction*.01),palm+across*(h*direction*.009),.006f);
   for(int d=0;d<5;d++){
    float l=(d-2)*.5f;float reach=(1.-.21*l*l)*(d==0?.64f:1.f);
    V knuckle=palm+fore*(h*.045*reach)+across*(l*.036*h);
    longBone(palm+across*(l*h*.011f),knuckle,.0049f);
    V u=unit(fore+across*(l*.34f)-back*(d==0?1.f:.14f));
    for(int b=0;b<3;b++){
     V next=knuckle+u*(reach*h*(b==0?.027:b==1?.017:.013));
     longBone(knuckle,next,.0046f-b*.00073f);knuckle=next;u=unit(u-back*(.45f+.12f*d));
    }
   }
 }
 V head=local(-.008f,.858f,lean+.014f);
 float tilt=h>=35.f?-.154f:pose==1?-.12f:.21f;
 V look=unit(z+Y*tilt+x*(.21f*turn)),side=unit(cross(Y,look)),up=cross(look,side);
 float d=(h>=35.f?.159f:.146f)*h;
 float cant=pose==0?.123f:pose==1?-.175f:.34f;
 side=unit(side*cosf(cant)+up*sinf(cant));up=cross(look,side);
 if(pose==3)piece("skull",52,head,side*(d*1.16),up*(d*1.31),look*d);
 else piece("skull7",50,head,side*d,up*d,look*d);
 // Scorched undercloth, shoulder stole and the votive cord.
 for(int j:{-1,1}){
  auto point=[&](float f){return local(j*.118*(1.13-.4*f)+.011*sin(f*9),.795-.521*f,lean*.69f+.055f-.15f*f+.051f*sinf(f*4));};
  grid(4,23,col(pose==1?0x493c32:0x502928,Silk),[&](float u,float v){return point(v)+x*((u-.5f)*h*.071f)+z*(.015f*h*sinf(v*14+u*3));});
 }
 grid(30,8,0x2c2928,[&](float u,float v){u*=TAU;return local(cosf(u)*(.145-.04*v),.247+.245*v+.025*sin(4*u+v),sinf(u)*(.115-.044*v));});
 for(int i=0;i<30;i++){float f=i/29.f; V b=local(.12*cosf(3.14159*f),.752f-.165f*sinf(f*3.14159),lean+.045f+.024*sinf(3.14159*f));bead(b,x*(.009*h),Y*(.009*h),z*(.009*h),bronze,7);}
}
void livingWater(){
 // Fish cross in loose arcs. Keep the jaw rigid and bend the caudal third in the vertex stage.
 for(int j=0;j<8;j++){
  float s=2228+j*106+17*sinf(j*2.);Station a(s);
  int k=j%2?1:-1;
  V p=a(k*(j==1?5.8f:7.5f),a.h+1.42*sinf(j*2.6f));
  group(p,37,330);
  V z=unit(a.x*(-.85f*k)+a.z*.526f+Y*(.19f*cosf(j*1.5f))),x=unit(cross(Y,z)),up=cross(z,x);
  for(int i=0;i<5;i++){
    float w=(i==0?5.48f:3.6f)*(1+.24*cosf(i*8.7+j));
    V b=p+a.z*(i*3.4)+a.x*(k*i*2.6f)+Y*(4.1*sinf(i*1.47f+j*.4f));
    piece("water1",53,b,x*w,up*w,z*w,fmodf(.77f*j+2.28f*i,6.28f));
  }
  for(int i=0;i<32;i++){
    float f=.93f*i+4.2f*j;
    float size=1.58f+.62f*cosf(3.2f*f);
    V b=p+a.x*(k*(3.8f+i*.57f))+a.z*(i*.916f)+Y*(6*sinf(f)+1.71*cosf(f*3));
    piece("fish",55,b,x*size,up*size,z*(-size),fmodf(f,6.28f));
  }
 }
 for(int j=0;j<3;j++){
  float s=j==0?2398:j==1?2762:2974;
  float sign=j==1?-1.f:1.f;
  Station a(s);
  float w=j==2?42:j==1?81:84;
  V p=a(j==0?4:j==1?-6:32,j==0?-29.8f:j==1?-12.8f:-15.f);
  // Model faces -X in bind pose.
  V dir=unit(a.x*(-.957f*sign)+a.z*(-.31f)+Y*.021f);
  group(p,w*1.16,750);
  piece("whale1",54,p,dir*(-w),Y*(.86*w),cross(dir,Y)*(-w),j*1.65f);
 }
}
void incense(V centre,float size,bool cloud,int slot){
 group(centre,size*1.4f,cloud?1560:365);
 U at=vs.size();box(centre,X*size,Y*(size*(cloud?.41f:1.f)),Z*size,(cloud?0x3f000000:0x3e000000)|(slot&255));
 for(auto j=at;j<vs.size();j++){vs[j].coord=centre;vs[j].normal=U(size*1000);}
}
void worldDetails(){
 auto st=rng;
 livingWater();
 supplicant(3304,-22,50,.36,1);supplicant(3416,16,46,-.20,0);supplicant(3511,-24,52,.12,2);
 supplicant(3630,21,23,-.72,3);supplicant(3803,22,69,-.39,1);supplicant(3950,-24,39,.44,0);
 // Two monumental sentinels at the last gate.
 for(float s:{4333.f,4568.f,4847.f}){
  Station a(s);
  for(int k:{-1,1}){
   V p=a(k*(s==4568?51:46),31);
   group(p,68,560);piece("pillar0",56,p,a.x*(k*78),Y*76,a.z*(-78));
  }
 }
 // The far pagodas sit on separate spurs. Remove the square presentation plane.
 auto shrine=[](V p,float w){
   group(p,w*1.2,1380);
   piece("temple2",57,p+Y*(w*.366f),X*w,Y*w,Z*w,0,[](Corner &v){return v.p.y>-.385f&&v.slot!=0;});
   trunk(p-Y*28,p+Y*(w*.033f),w*.28,w*.23,shale,14);
 };
 shrine({-827,106,-284},56);shrine({-715,91,-306},41);
 for(int j:{-1,1}){Station a(1344+j*122);shrine(a(43*j,14),62);}
 for(int j=0;j<6;j++){
   Station a(4168+124*j);
   for(int k:{-1,1}){
    V p=a(k*(j==4?68:58.f),61);
    group(p,125,506);
    piece("chain4",61,p,a.x*79,Y*103+a.z*(k*13)+a.x*(k*4),a.z*79,float(j));
   }
  }
  Station h(4779);
  for(int k:{-1,1}){
   V p=h(-112.f,h.h+84.f,24*k);
   group(p,94,960);piece("ram0",65,p,h.x*(-57),Y*(-68),h.z*(-68*k));
  }
  for(int j=0;j<10;j++){
   Station a(1275+78*j);float k=(j&1)?1:-1;
   V p=a(k*12.4f,.18f);
   group(p,12,255);
   box(p-Y*.39,a.x*2.7,Y*.39,a.z*3.8,0x43251e);
   trunk(p-Y*4,p,.24,.219,dark);
   V rx=a.z*(-k),rz=a.x*(-k);
   piece("people2",66,p+Y*1.084f,rx*2.12,Y*2.09,rz*2.12);
   piece("face",59,p+Y*2.187f,rx*2.4,Y*2.4,rz*2.4,0,[](Corner& v){v.p.y-=.935f;v.p.z+=.026f;return v.p.y>-.108f;});
   bead(p+Y*2.28f-rz*.072f,rx*.161,Y*.174,rz*.168,dark,14);
   bead(p+Y*2.47f-rz*.091f,rx*.084,Y*.086,rz*.084,dark,12);
   beam(p+rx*.61,p+rx*.61+Y*3.26,.041,bronze);
   piece("lan1",60,p+rx*.61+Y*2.316,rx*1.64,Y*1.93,rz*1.64);
  }
 firstAtmos=batches.size();
 for(int j=0;j<27;j++){
  float s=3171+34.8*j;Station a(s);float r=4.7f+3.7f*(.5+.5*cosf(j*3.7f));
  V centre=a((j%2?-1:1)*(18.5+r*1.24),r*.91f);
  incense(centre,r,false,(j*19)%199);
 }
 incense({-789,16,-347},55,true,0);incense({-715,5,-292},68,true,1);
 incense({-868,105,-179},80,true,1);incense({-613,12,-326},68,true,0);
 incense({-530,28,-213},90,true,1);incense({-1044,67,-175},87,true,0);
 lastAtmos=batches.size();
 rng=st;
}
