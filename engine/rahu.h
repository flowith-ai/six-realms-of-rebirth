#pragma once
// Sculptural mask, chignon, chased diadem, stone anatomy and strings of ritual beads.
// The local coordinates coincide with the upturned palm.
constexpr U patina=0x50604b38, flesh=0x51544b45, aureate=0x52c7904c, braids=0x531e1a1b,
      emberEye=0x54ffb948, brocade=0x555c2822, facet=0x563aa595, ivory=0x57c5ad7b;
void emanation(Station god){
 V x=god.x*.4f,b=god.z*.4f,y=Y*.4f;
 auto at=[&](float a,float h,float z){return god(6,-.8)+x*(a-960)+y*h+b*z;};
 // Keep the hands which actually eclipse the sun. Replace the old tubular torso and profile.
 ifstream f("assets/rahu.bin",ios::binary);int hd[3];int id=-1;
 while(f.read((char*)hd,12)){
  ++id;int n=hd[1],k=hd[2];
  if(id<45||id>69){f.seekg(12*n+4*k,ios::cur);continue;}
  vector<V> p(n);f.read((char*)p.data(),12*n);
  U i0=vs.size();
  U c=hd[0]==0?flesh:hd[0]==1?patina:aureate;
  for(auto v:p)vs.push_back({at(960+v.x*3,v.z*3,v.y*3),c});
  size_t o=is.size();is.resize(o+k);f.read((char*)&is[o],4*k);
  for(size_t i=o;i<is.size();i++)is[i]+=i0;
 }
 // A single bell-shaped breastplate with two repoussé panels.
 auto body=[&](float h,float a){
    float w=96+54*bell(h,269,72)+6*bell(h,95,47)-48*ss(305,359,h);
    float d=66+29*bell(h,268,89)-23*ss(299,349,h);
    float s=sinf(a),c=cosf(a);
    float p=19*bell(h,272,39)*bell(abs(s),.42,.36)+8*bell(h,180,57)*bell(abs(s),.19,.18);
    return at(1156-.095f*h+s*w,h,-3-(d+p)*c);
 };
 // The column narrows above the clavicles. A dark outer stola falls into the water.
 bead(at(1118,354,-13),x*62,y*76,b*59,flesh,52);
 for(float side:{-1.f,1.f}){
  bead(at(1131+side*116,295,-11),x*62,y*58,b*62,flesh,48);
  bead(at(1131+side*92,312,-54),x*57,y*36,b*31,flesh,44);
 }
 for(int j=0;j<5;j++){
  V centre=at(1116,331+j*5,-12);
  ring(centre,god.x,god.z,(76-3*j)*.4,1.06,j==1?patina:braids,90,8);
 }
 grid(180,96,flesh,[&](float u,float v){return body(v*413-48,TAU*u);});
 auto robe=[&](float u,float v){
    float a=-2.11f+u*4.22f;
    float h=-36+v*(173+34*sinf(a*1.1f)+11*cosf(a*3));
    float r=11+25*(1-v)+6*sinf(a*31+1.72*v)+2*sinf(a*49-v*5)+5*sinf(7*a+v*2);
    return body(h,a)+(x*sinf(a)-b*cosf(a))*r;
 };
 grid(215,64,brocade,robe);
 for(int j=0;j<4;j++)tubing([&](float u){return robe(u,.96f-.047f*j);},.52,.53,j==1?aureate:patina,230,6);
 auto petal=[&](V start,V reach,V spread,V relief,U c){
   auto surf=[&](float a,float v){float s=a*2-1,w=powf(max(.0001f,sinf(v*3.14159f)),.61f)*(1.3f-.71f*v);
    return start+reach*v+spread*(s*w)+relief*(w*(1.f-abs(s)*.92f)+.27*sinf(TAU*v));};
   grid(10,14,c,surf);
   for(float u:{.02f,.5f,.98f})tubing([&](float v){return surf(u,v);},.62,.24,aureate,13,5);
 };
 // Layered repoussé leaves follow both shoulders and the falling arm.
 for(int s:{-1,1}){
   V centre=at(1132+s*118,297,-8);
   for(int i=0;i<7;i++){
     float t=i/6.f;
     V root=centre+x*(s*(20.f-11*t))+y*(29-54*t)-b*51;
     petal(root,x*(s*(61+19*sinf(4.71*t)))+y*(41-91*t+9.7f*cosf(t*11))+b*(12+16*t),y*26-x*(s*7),b*(-20),patina);
   }
 }
 for(int j=0;j<6;j++){
   auto drape=[&](float t){
     float u=t*2-1;
     float h=313-(1-u*u)*(48+18*j);
     return at(1131+u*(118+2*j),h+u*(j*5-21),-127-9*sinf(3.14*t)+56*u*u);
   };
   tubing(drape,.53,.64,patina,58,6);
   int N=25+j*3;
   for(int l=1;l<N;l++){
    float e=((float)l)/N;V v=drape(e);float r=j==0||j==5?6.36f:j%2==0?3.66f:1.97f;
    bead(v,x*r,y*r,b*r,(j==1||j==5)?braids:((l+3)%5?patina:aureate),12);
   }
 }
 V seal=at(1131,211,-143);
 for(int i=0;i<14;i++){
   float a=i*TAU/14;V d=x*cosf(a)+y*sinf(a);
   petal(seal+d*9,d*20,(x*sinf(a)-y*cosf(a))*5.4f,b*(-6),patina);
 }
 ring(seal,god.x,Y,5.8f,.96,aureate,68,9);
 bead(seal-b*2,x*12,y*15,b*10,facet,24);
 // Flowing folded mantle replaces the former straight black wires.
 for(int j=0;j<8;j++){
  float delta=24*j;
  auto folds=[&](float u,float w){
   float h=309-delta*.73f+(w-.5f)*37;
   V v=body(h,-1.42f+2.74f*u);
   return v-b*(16+7*sinf(8.1f*u+j*.8f)+5*sinf(w*3.14f))+y*(21*sinf(4*u+j*.3f)-68*fabsf(u-.97f));
  };
  if(j>=5){grid(65,8,brocade,folds);tubing([&](float t){return folds(t,0);},.53,.39,aureate,62,6);}
 }
 // Head basis, turned three quarters toward the opening hand.
 V o=at(1112,408,-21);
 V across=x*.839f-b*.544f,front=x*(-.544f)-b*.839f;
 V high=y*.996f-front*.089f;front=front*.996f+y*.089f;
 auto face=[&](float a,float h,float z){return o+across*a+high*h+front*z;};
 piece("face",81,o,across*1470,high*1190,front*1270,0,[](Corner &q){
   q.p.y-=.922f;q.p.z+=.026f;
   float m=bell(q.p.y,-.016,.017)*bell(abs(q.p.x),.021,.009);
   q.p.z+=.0026*m;
   q.p.x*=1.f+.22*bell(q.p.y,-.031,.027);
   return q.p.y>-.091f&&abs(q.p.x)<.064f;
 });
 // A carved expression: heavy eyelids, turned-up brows, stretched ears, an urna and tusks.
 for(int s:{-1,1}){
  auto mark=[&](float t,float l){return face(s*(5+38*t),2+12*t+l+5*sinf(t*3.14f),69-21*t*t+4*sinf(3.14f*t));};
  tubing([&](float t){return mark(t,6);},2.93,1.12,braids,24,9);
  tubing([&](float t){return mark(t,11);},1.4,.12,aureate,19,7);
  V eye=face(21*s,3.8,63.4);
  bead(eye,across*15+high*(s*3),high*5.1,front*4.4,braids,28);
  bead(eye+front*4.3f,across*8.91+high*(s*1.8),high*1.18,front*1.71,emberEye,24);
  tubing([&](float t){return face(s*(36+14*t),1-30*t,54-24*t);},1.17,.31,aureate,18,6);
  tubing([&](float t){return face(s*(20+9*t),-30+23*t,63+9*sinf(t*2.1));},1.49,.04,ivory,16,8);
  V ear=face(s*64,-21,-1);
  bead(ear,across*9,high*26,front*10,flesh,28);
  for(int j=0;j<3;j++)ring(face(s*(68+2*j),-56-j*5,9+j*4),unit(across),unit(high)*1.49f,5.25+.71*j,.63,j==1?patina:aureate,44,7);
  bead(face(66*s,-35,16),across*7,high*8,front*6,aureate,20);
 }
 bead(face(0,17,70),across*5,high*10,front*4,aureate,22);
 bead(face(0,17,74),across*2.4,high*6,front*2,emberEye,16);
 // Half-light on crescent diadem and a broken halo.
 bead(face(0,60,-7),across*71,high*67,front*72,braids,44);
 bead(face(0,117,-18),across*41,high*54,front*42,braids,32);
 for(int i=0;i<5;i++)ring(face(0,29+i*6,0),unit(across),unit(front),26.9+.58*sinf(2*i),i%2?.73:1.52,i%2?aureate:patina,88,8);
 for(int i=0;i<17;i++){
   float a=i*TAU/17;
   V dir=front*cosf(a)+across*sinf(a),ax=across*cosf(a)-front*sinf(a);
   float h=77+16*cosf(3*a)+39*powf(max(0.f,cosf(5*a)),4);
   V foot=face(0,31,0)+dir*66;
   petal(foot,high*h+dir*(14+11*sinf(i)),ax*16,dir*12,patina);
   bead(foot+dir*8+high*25,ax*7,high*9,dir*7,i%3?aureate:facet,16);
   for(int j=0;j<4;j++)bead(foot+ax*(j*6-9)+dir*3,ax*2.1,high*3,dir*3,aureate,8);
 }
 V halo=at(1145,387,71);
 V r=x*.96f-b*.28f;
 for(float rad:{158.f,160.f,169.f,184.f,187.f}){
   ring(halo,unit(r),Y,rad*.4f,rad==160?1.37:.55,rad==169?patina:aureate,174,6);
 }
 for(int i=0;i<94;i++){
  float a=TAU*i/94.f;V rad=r*cosf(a)+y*sinf(a),d=r*sinf(a)-y*cosf(a);
  V root=halo+rad*187;
  if(i%4==0)petal(root,rad*(19+12*sinf(a*7)),d*4,b*(-1.f),patina);
  else trunk(root,root+rad*(7+5*sinf(i)),.57,.05,aureate,5);
  bead(halo+rad*180,rad*2.1,d*1.36,b*2,aureate,7);
 }
 // Strands cast long shadows underneath the jaw, down to the torc.
 for(int j=-14;j<=14;j++){
   float a=j/14.f;
   auto lock=[&](float u){
     float width=(.22f+.78f*fabsf(a));
     return face(38*a+17*u+u*(5*sinf(j*21+u*4)),-34.f+8*a*a-54*(1-a*a*.616f)*u,55-18*a*a+13*sinf(u*3)-12*u);
   };
   tubing(lock,1.96,.074,braids,17,6);
 }
 for(float s:{-1.f,1.f}){
   for(int j=0;j<3;j++)tubing([&](float t){
     return face(s*(1+52*t),-17-10*sinf(3.25*t)+3*j+4*t,62+9*sinf(3.14f*t)-24*t*t);
   },1.36,.07,braids,20,7);
   for(int j=0;j<9;j++){
     tubing([&](float t){return face(s*(51+9*t+10*sinf(6*t+.31*j)),23-122*t+4*j,24-j*5-28*t);},1.46,.52,braids,34,6);
   }
 }
 for(int j=0;j<14;j++){
     float phase=j*.94f,seed=j*.43f;
     auto ribbon=[&](float u,float v){
       float f=1-u, width=(10+5*cosf(phase))*powf(max(.0f,f),.618f);
       return at(1146+(168+4*j)*u,372+j*6.7f-46*u+29*sinf(u*6+phase*.36f)+v*width,12+u*8+27*sinf(u*5+seed)+3.6*sinf(3.14f*v));
     };
     grid(52,5,braids,ribbon);
     tubing([&](float u){return ribbon(u,.5f);},.47,.028,patina,46,5);
 }
 // The left side of the collar overlaps the breastplate, not empty space.
 grid(84,15,brocade,[&](float u,float v){
   float h=331-134*u+(v-.5)*53,ang=-1.f+u*2.11f;
   return body(h,ang)-b*(12+9*sinf(3.14*u)+4*sinf(21*v+3*u));
 });
 for(int j=0;j<25;j++){
  float h=320+6*j,w=11+8*cosf(j*2.56),len=224+70*cosf(j*2.17f);
  auto hair=[&](float t){return at(1148+t*len,h+t*(59-6*j)+36*sinf(t*5+j*.18f)+14*sinf(10*t+j*.56f),21+47*t+22*sinf(t*7+2*j));};
  tubing(hair,.4*w,.018,braids,53,9);
  if(j%3==1)tubing([&](float t){return hair(t)-b*(1-t)*w;},.4,.04,patina,51,6);
 }
 // Articulated vambraces and votive pendants interrupt the outlines of the bare joints.
 for(float side:{-1.f,1.f}){
   V centre=side>0?at(1341,177,5):at(925,258,-17);
   V dir=side>0?unit(x*.62-y*.91):unit(x*(-1)-y*.44);
   V plane=unit(cross(dir,god.z));
   for(int k=0;k<6;k++){
    ring(centre+dir*(k*1.25f),god.z,plane,21-k*.345f,k%3==0?.82:.55,k%3==0?patina:braids,64,8);
   }
   for(int k=0;k<18;k++){
    float a=TAU*k/18;
    V l=plane*cosf(a)+god.z*sinf(a);
    petal(centre+l*21,dir*(15+3*sinf(5*a))-l*3.4,(plane*sinf(a)-god.z*cosf(a))*3.6,l*1.2,patina);
   }
 }
 for(int j=0;j<3;j++){
  auto sash=[&](float t,float v){return at(1226+t*(310+43*j),309-j*27+86*sinf(5*t+j*.56f)+36*sinf(t*11)+(v-.5f)*29*cosf(t*5),-15+42*t+v*8+11*sinf(8*t+v*3));};
  grid(100,6,brocade,sash);tubing([&](float t){return sash(t,.13);},.57,.21,aureate,76,5);
 }
}
