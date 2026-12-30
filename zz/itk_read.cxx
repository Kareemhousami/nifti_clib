// writes pairs of different images that share a base name, reads each back through ITK
#include "itkImageFileReader.h"
#include "itkImageFileWriter.h"
#include "itkNiftiImageIOFactory.h"
#include <cstdio>
#include <sys/stat.h>
using I = itk::Image<short, 3>;
static void wr(const std::string & f, int v, unsigned n){ auto im=I::New(); im->SetRegions(I::SizeType{{n,n,n}}); im->Allocate(); im->FillBuffer(v); itk::WriteImage(im,f); }
int main(){
  itk::NiftiImageIOFactory::RegisterOneFactory(); int bad=0, k=0;
  const char * P[][2]={{"A.nii","A.nii.gz"},{"A.img","A.img.gz"},{"A.hdr","A.hdr.gz"},{"A.hdr","A.img.gz"},{"A.nii","A.img.gz"},{"A.img","A.nii.gz"}};
  for(auto & p:P) for(int sw=0;sw<2;++sw) for (unsigned n : {5u,9u}){ std::string d="d"+std::to_string(k++)+"/"; mkdir(d.c_str(),0755); wr(d+p[sw],11,5); wr(d+p[!sw],22,n);
    for(int j=0;j<2;++j){ const char * f=p[j?!sw:sw]; int e=j?22:11; unsigned m=j?n:5; std::string r;
      try{ auto im=itk::ReadImage<I>(d+f); auto s=im->GetBufferedRegion().GetSize()[0]; int v=im->GetPixel(I::IndexType{{(long)s-1,(long)s-1,(long)s-1}}); r=(v==e&&s==m)?"ok":"WRONG value "+std::to_string(v)+" size "+std::to_string(s)+", expected "+std::to_string(e)+" size "+std::to_string(m);}catch(itk::ExceptionObject & x){ r=std::string("WRONG exception ")+std::string(x.GetDescription()).substr(0,80);} 
      if(r!="ok") ++bad; std::printf("CASE %s + %s : read %s -> %s\n",p[sw],p[!sw],f,r.c_str()); } }
  std::printf("CASE wrong reads: %d of %d\n",bad,2*k); return 0; }
