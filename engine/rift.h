#pragma once
// Buttresses break the cylindrical silhouette of the original flat-topped mountain.
// Measure the silhouette in the same east/north/elevation datum as the falls.
constexpr U bedded=0x5857544d,cedar=0x5925342b,lichen=0x5a3f4c27;
void juniper(V p,float s,float yaw){
 V ax=X*cosf(yaw)+Z*sinf(yaw),out=cross(ax,Y);
 auto trunkAt=[&](float v){return p+Y*(v*s)+ax*(s*(v*.44f+.1f*sinf(v*6.4f)));};
 tubing(trunkAt,.068*s,.011*s,0x32261d,8,5);
 for(int i=0;i<6;i++){
  float v=.34f+.123f*i;
  V q=trunkAt(v);
  V m=unit(ax*cosf(2.4*i)+out*sinf(2.4*i));
  float w=(1.09f-.7f*v)*s;
  V tip=q+m*(w*.61f)+Y*(s*.139f);
  trunk(q,tip,w*.047,w*.016,0x33251b,4);
  for(int n=-1;n<=1;n++)bead(tip+out*(n*w*.14)+Y*(n*.035*w),ax*(w*.30f),Y*(w*.124f),out*(w*.275),i%3==0?lichen:cedar,6);
 }
}
void geology(){
 auto preserve=rng;rng.seed(129492);
 auto rock=[&](float x,float z,float top,float r,float foot,float lean,bool canopy,bool far){
    V anchor=cliff(x,z,foot);
    float seed=ran(0,6.28),h=(top-foot)*scaleM;
    float gap=10000;
    for(int j=195;j<=348;j++){
      V k=path11(j/30.f)-anchor;
      gap=min(gap,hypotf(k.x,k.z));
    }
    if(gap<36 || (anchor.x< -870.f && anchor.z> -355.f && anchor.z<70.f && gap<100))return;
    r=min(r,(gap-21.f)/(scaleM*2.32f));
    if(r<6.41f)return;
    if(far)canopy=false;
    if(x>300&&z<110&&z> -338)return;
    if(x>216&&z<110&&z> -338){
       h*=.796f;r*=.88f;lean*=.46f;
    }
    if(z>310)lean*=.67f;
    float foundation=fmax(0.f,anchor.y+61.f);
    group(anchor+Y*(.5f*(h-foundation)),.66f*(h+foundation)+r*.49f,far?1450:1100);
    float az=ran(0,6.28),w=r*scaleM;
    V ax=X*cosf(az)+Z*sinf(az),cross1=cross(ax,Y);
    auto surface=[&](float a,float t){
       a*=TAU;
       float u=cosf(a),v=sinf(a),off=seed+t*1.78f;
       float e=t*15+seed+.24f*u-.13f*v;
       float facet=.19f*sinf(a*3+seed)+.098f*cosf(7*a+.53f*off)+.054f*sinf(17*a+.55f*off)+.038f*cosf(27*a+off*3.1f);
       float shelf=.057f*sinf(e*3.11)+.044f*sinf(e*6.72f)+.032f*sinf(11.1*e+v*6.3);
       float width=(1.28f-.58f*t+.36f*(1-t)*(1-t))*(1+facet+shelf);
       if(far)width*=1-.59f*ss(.39,1.01,t);
       float y=h*t+w*((.26f*v-.245f*u)+.096f*sinf(a*3+off*4.71)+.056f*cosf(a*8+e))*ss(.04,.74,t);
       float reach=1.f-ss(.922f,1.f,t);
       y=mixv(y,h,ss(.94,1,t));
       return anchor+Y*y+ax*(w*lean*t*t)+(ax*u+cross1*(v*.78f))*(w*width*reach);
    };
    grid(far?39:54,far?46:66,far?0x253d4145:bedded,surface);
    // Extend each outcrop below the fog. Match every edge vertex of the upper surface.
    if(foundation>.2f)grid(far?39:54,10,far?0x253d4145:bedded,[&](float u,float v){
      V r0=surface(u,0)-anchor;
      float s=1-v;
      float step=.12f*sinf(26*s+seed+2.0f*cosf(TAU*u))+.041f*sinf(34*u+21*s);
      return anchor+r0*(1.f+s*(.13f+step))-Y*(s*foundation);
    });
    if(canopy){
     for(int j=0;j<10;j++){
      float u=ran(),v=ran(.82,.979);
      V q=surface(u,v);
      float sz=ran(.65,2.54);
      bead(q,ax*(sz*.95),Y*(sz*.63),cross1*sz,cedar,7);
      if(j<3)juniper(q-Y*.48,sz*ran(1.3,2.71),seed+2.39*j);
     }
    }
 };
 // Natural asymmetry, broken stairs of rock instead of a single podium beneath the temple.
 for(int j=0;j<36;j++){
   float a=(j+.5f)*3.14159f/36;
   float x=-162+cosf(a)*319,z=-sinf(a)*247;
   if(abs(x+177)<59)continue;
   rock(x,z,ran(891,1062),ran(31,77),ran(359,673),ran(-.4,.41),j%2==1,false);
 }
 for(int j=0;j<27;j++){
   float a=j*3.14f/27, x=-162+441*cosf(a),z=-sinf(a)*382;
   if(abs(x+174)<81||abs(x+478)<38||abs(x+51)<24||abs(x-201)<31)continue;
   rock(x,z,ran(755,951),ran(41,94),301,ran(-.44,.37),true,false);
 }
 for(int j=0;j<36;j++){
   float x=ran(-575,280);
   if(abs(x+174)<88||abs(x+475)<41||abs(x+52)<32||abs(x-201)<40)continue;
   rock(x,ran(-459,-371),ran(468,891),ran(19,74),337,ran(-.56,.5),true,false);
 }
 for(float k:{-1.f,1.f}){
   for(int j=0;j<12;j++){
    float x=-162+k*ran(412,858),z=ran(-299,128);
    rock(x,z,ran(621,1082),ran(59,133),330,ran(-.81,.62),true,j%3==0);
   }
 }
 for(int j=0;j<36;j++){
   float x=ran(-1660,1340),z=ran(391,1350);
   float level=1157+234*cosf(x*.008f)+115*sinf(x*.014f);
   if(abs(x+252)<271)level*=.72f;
   rock(x,z,level+ran(-220,145),ran(92,248),261,ran(-1.21f,.82f),false,true);
 }
 // Separate the central monastery from the skyline with a tapering, stacked spire.
 rock(-453,187,1291,113,361,.43f,true,false);
 rock(-519,124,1221,80,417,.146f,true,false);
 rock(-554,99,1117,72,366,.034f,true,false);
 rock(166,-30,1067,79,341,-.123f,true,false);
 // Overhanging ledges at the waterfall's lips. Preserve water lanes.
 for(int k=0;k<42;k++){
    float x=ran(-583,332),z=ran(-455,-390);
    if(abs(x+174)<82||abs(x+51)<31||abs(x+488)<48||abs(x-201)<28)continue;
    rock(x,z,ran(536,852),ran(8,32),366,.275f,true,false);
 }
 // Broken buttresses and ribbons of scrub are rooted below the waterline.
 for(int j=0;j<33;j++){
    float x=ran(-539.f,244.f);
    if(abs(x+174)<99||abs(x+492)<31||abs(x+46)<15||abs(x-202)<26)continue;
    float top=714+148*cosf(.026*x)+ran(-24,34);
    rock(x,ran(-521,-455),top,ran(21,59),226,.24f*sinf(x),true,false);
 }
 for(int j=0;j<9;j++){
   float x=201+34*j;
   rock(x,ran(-344,-284),949-44*j+84*sinf(5*j),ran(49,99),151,.15f*sin(j),true,false);
 }
 for(int j=0;j<16;j++){
   float x=-616+17*j;
   rock(x,-243+111*cosf(.04*x),875+102*sinf(x*1.123),37+16*sin(x*.27),276,.235f,true,false);
 }
 // A grove along the high cyclopean parapet.
 for(int i=0;i<72;i++){
    float a=TAU*(i+.12f)/72;
    V q=cliff(-162+181*cosf(a),-21+153*sinf(a),1157.4);
    group(q,8,712);
    juniper(q,ran(1.37,3.54),a);
 }
 // Stagger the breaks between the lower altar and the original stepped platform.
 for(int side=0;side<2;side++){
    float start=side?174.f:-428.f;
    for(int k=0;k<(side?10:13);k++){
       float x=start+k*(side?15.f:13.f);
       float h=(side?621.f:609.f)+52*cosf(1.41*k)+27*sinf(k*4.52f);
       rock(x,-556.f+21.f*sinf(2.43*k),h,23.f+8.f*cosf(3.24*k),179.f,.12f*cosf(k),k%3==0,false);
    }
 }
 rng=preserve;
}
