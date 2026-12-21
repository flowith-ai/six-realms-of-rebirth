#pragma once
// Upload immutable texture arrays. All files have an exact headerless layout.
id<MTLTexture> materialPages(NSString *file,int w,int h,int n,MTLPixelFormat fmt,int bpp,bool volume=false){
 auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:!volume];
 d.textureType=volume?MTLTextureType3D:MTLTextureType2DArray;
 if(volume)d.depth=n;else d.arrayLength=n;
 d.storageMode=MTLStorageModeShared;d.usage=MTLTextureUsageShaderRead;
 auto img=[dev newTextureWithDescriptor:d];must(img!=nil,file);
 @autoreleasepool{
  NSData* bytes=[NSData dataWithContentsOfFile:file options:NSDataReadingMappedIfSafe error:nil];
  size_t row=w*bpp,plane=row*h;must(bytes&&bytes.length==plane*n,file);
  for(int j=0;j<(volume?1:n);j++){
    [img replaceRegion:MTLRegionMake3D(0,0,0,w,h,volume?n:1) mipmapLevel:0 slice:j withBytes:(const char*)bytes.bytes+j*plane bytesPerRow:row bytesPerImage:plane];
  }
 }
 return img;
}
