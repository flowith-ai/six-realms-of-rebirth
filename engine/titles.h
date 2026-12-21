#pragma once
#import <CoreText/CoreText.h>
#import <CoreGraphics/CoreGraphics.h>
// Vector outlines are taken from the system fonts at draw time. No fonts are copied.
id<MTLTexture> titleAtlas(){
 constexpr int W=4096,H=2048;
 vector<uint8_t> pixels(W*H);
 auto gray=CGColorSpaceCreateDeviceGray();
 auto ctx=CGBitmapContextCreate(pixels.data(),W,H,8,W,gray,kCGImageAlphaNone);
 if(!ctx)throw runtime_error("title texture");
 CGContextSetGrayFillColor(ctx,1.,1.);
 CGContextSetShouldAntialias(ctx,true);
 CGContextSetShouldSmoothFonts(ctx,false);
 auto face=[&](CFStringRef post,double size){
   CTFontRef f=CTFontCreateWithName(post,size,nullptr);
   auto actual=CTFontCopyPostScriptName(f);
   if(!CFEqual(actual,post))throw runtime_error("Missing title font");
   CFRelease(actual);return f;
 };
 auto glyph=[&](CTFontRef f,UniChar u){
   CGGlyph g;
   if(!CTFontGetGlyphsForCharacters(f,&u,&g,1)||!g)throw runtime_error("Missing glyph");
   return g;
 };
 auto draw=[&](CTFontRef f,CGGlyph g,double x,double y){
   auto path=CTFontCreatePathForGlyph(f,g,nullptr);
   CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,x,H-y);
   CGContextAddPath(ctx,path);CGContextFillPath(ctx);
   CGContextRestoreGState(ctx);CGPathRelease(path);
 };
 const char *lang=getenv("FILM_LANG");
 const bool english=lang&&string(lang)=="en";
 fprintf(stderr,"titles %s\n",english?"en":"zh");
 if(english){
   // Above row 1152 the English atlas has three columns of 1360 x 384.
   // Shape complete lines before measuring the ink, including italic overhangs.
   constexpr double em=2.5;
   auto roman=face(CFSTR("Baskerville-SemiBold"),54.*em);
   auto italic=face(CFSTR("Baskerville-SemiBoldItalic"),37.*em);
   auto closing=face(CFSTR("Baskerville-SemiBold"),36.*em);
   NSArray<NSString*> *names=@[@"HEAVEN",@"ASURAS",@"HUMANS",@"ANIMALS",
                               @"HUNGRY GHOSTS",@"HELL",@"SIX REALMS"];
   NSArray<NSString*> *verses=@[@"Clouds part over Meru",@"Rahu pursues the sun",
                                @"Ten thousand lanterns glow",@"Adrift on the tide",
                                @"Hunger burns without end",@"Bound in karma’s chains",@"OF REBIRTH"];
   uint8_t widths[7]={};
   for(int j=0;j<7;j++){
     auto typeset=[&](NSString *text,CTFontRef font,double track,double baseline){
       NSDictionary *attrs=@{(__bridge NSString *)kCTFontAttributeName:(__bridge id)font,
                             (__bridge NSString *)kCTKernAttributeName:@(track*em),
                             (__bridge NSString *)kCTForegroundColorFromContextAttributeName:@YES};
       NSAttributedString *str=[[NSAttributedString alloc] initWithString:text attributes:attrs];
       CTLineRef row=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)str);
       CGRect box=CTLineGetBoundsWithOptions(row,kCTLineBoundsUseGlyphPathBounds);
       // Fit the long fifth title uniformly. Keep the left ink edge and baseline fixed.
       double fit=min(1.,458.*em/CGRectGetWidth(box));
       double x=(j%3)*1360.+96.-fit*CGRectGetMinX(box);
       double y=H-((j/3)*384.+192.+baseline*em);
       CGContextSaveGState(ctx);
       CGContextTranslateCTM(ctx,x,y);
       CGContextScaleCTM(ctx,fit,fit);
       CGContextSetTextMatrix(ctx,CGAffineTransformIdentity);
       CGContextSetTextPosition(ctx,0,0);
       CTLineDraw(row,ctx);
       CGContextRestoreGState(ctx);
       CFRelease(row);
       return fit*CGRectGetWidth(box)/em;
     };
     double a=typeset(names[j],roman,j==4?2.4:4.25,-16.);
     double b=typeset(verses[j],j==6?closing:italic,j==6?6.1:.34,41.);
     widths[j]=uint8_t(ceil(max(a,b)*.5));
     fprintf(stderr,"title %d %s / %s  %.1f %.1f\n",j,names[j].UTF8String,verses[j].UTF8String,a,b);
   }
   CFRelease(roman);CFRelease(italic);CFRelease(closing);
   CGContextFlush(ctx);
   // Reserved margin, mip zero. 1 flag + 7 widths in two-pixel units.
   pixels[0]=255;
   for(int j=0;j<7;j++)pixels[1+j]=widths[j];
 }else{
 auto main=face(CFSTR("STSongti-SC-Regular"),63.*3);
 auto note=face(CFSTR("STSongti-SC-Bold"),34.*3);
 NSArray<NSString*> *realm=@[@"天道",@"阿修罗道",@"人间道",@"畜生道",@"饿鬼道",@"地狱道",@"六道轮回"];
 NSArray<NSString*> *line=@[@"云开须弥",@"罗睺逐日",@"万家灯火",@"随流浮沉",@"饥火难息",@"业锁缠身",@""];
 for(int j=0;j<7;j++){
  for(int k=0;k<2;k++){
    auto f=k?note:main;
    NSString *txt=k?line[j]:realm[j];
    for(int b=0;b<(int)txt.length;b++){
      CGGlyph g=glyph(f,[txt characterAtIndex:b]);
      auto bounds=CTFontGetBoundingRectsForGlyphs(f,kCTFontOrientationHorizontal,&g,nullptr,1);
      float x=(j*192+(k?52:(j==6?96:126)))*3;
      float y=(192+(b-.5f*(txt.length-1))*(k?47.f:79.f))*3;
      draw(f,g,x-CGRectGetMidX(bounds),y+CGRectGetMidY(bounds));
    }
  }
 }
 CFRelease(main);CFRelease(note);
 }
 // Align the last o of each domain with the aperture. The iris supplies its outline.
 NSString* word=english?@"flowith.io":@"floflo.me";
 fprintf(stderr,"iris %s\n",word.UTF8String);
 auto serif=face(CFSTR("Baskerville"),90.*4);
 auto o=glyph(serif,'o');
 auto bounds=CTFontGetBoundingRectsForGlyphs(serif,kCTFontOrientationHorizontal,&o,nullptr,1);
 const double scale=4.*39./CGRectGetHeight(bounds);
 double px=480*4-CGRectGetMidX(bounds)*scale;
 double baseline=1152+100*4+CGRectGetMidY(bounds)*scale;
 if(english){
 for(int k=(int)word.length-2;k>=0;k--){
   auto g=glyph(serif,[word characterAtIndex:k]);CGSize adv;
   CTFontGetAdvancesForGlyphs(serif,kCTFontOrientationHorizontal,&g,&adv,1);
   px-=adv.width*scale+4.*(k==8?2.8:(k==0?.3:3.5));
   CGContextSaveGState(ctx);
   CGContextTranslateCTM(ctx,px,H-baseline);CGContextScaleCTM(ctx,scale,scale);
   auto path=CTFontCreatePathForGlyph(serif,g,nullptr);
   CGContextAddPath(ctx,path);CGContextFillPath(ctx);
   CGPathRelease(path);CGContextRestoreGState(ctx);
 }
 if(px<8)throw runtime_error("wordmark overflow");
 }else{
   // The second o is the eye. Keep both fl pairs clear of each other and
   // give the dot enough weight against the rotating bronze leaves.
   double pen[9]={},advance[9]={};
   for(int k=0;k<9;k++){
     auto g=glyph(serif,[word characterAtIndex:k]);CGSize adv;
     CTFontGetAdvancesForGlyphs(serif,kCTFontOrientationHorizontal,&g,&adv,1);
     advance[k]=adv.width*scale;
   }
   pen[5]=px;
   for(int k=4;k>=0;k--)pen[k]=pen[k+1]-advance[k]-4.*((k==0||k==3)?7.12:(k==4?3.5:2.8));
   for(int k=6;k<9;k++)pen[k]=pen[k-1]+advance[k-1]+4.*(k==6?5.:3.8);
   for(int k=0;k<9;k++){
     if(k==5)continue;
     auto g=glyph(serif,[word characterAtIndex:k]);
     double magnify=k==6?1.12:1.;
     double x=pen[k]+(1.-magnify)*advance[k]*.5;
     double sx=scale*magnify*((k==0||k==3)?.799:1.);
     auto b=CTFontGetBoundingRectsForGlyphs(serif,kCTFontOrientationHorizontal,&g,nullptr,1);
     if(x+CGRectGetMinX(b)*sx<4.*(480.-256.)||x+CGRectGetMaxX(b)*sx>4.*(480.+200.))
       throw runtime_error("wordmark exceeds particle bounds");
     CGContextSaveGState(ctx);
     CGContextTranslateCTM(ctx,x,H-baseline);
     CGContextScaleCTM(ctx,sx,scale*magnify);
     auto path=CTFontCreatePathForGlyph(serif,g,nullptr);
     CGContextAddPath(ctx,path);CGContextFillPath(ctx);
     CGPathRelease(path);CGContextRestoreGState(ctx);
   }
 }
 CFRelease(serif);CGContextRelease(ctx);CGColorSpaceRelease(gray);
 auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:W height:H mipmapped:YES];
 desc.storageMode=MTLStorageModeShared;desc.usage=MTLTextureUsageShaderRead;
 auto tex=[dev newTextureWithDescriptor:desc];
 [tex replaceRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:W];
 return tex;
}
