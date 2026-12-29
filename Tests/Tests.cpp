#include "Analysis.h"
#include <cassert>
#include <cmath>
int main(){
 const float a[]={1.f,-1.f,1.f,-1.f};
 assert(std::abs(spectra::rms(a,4)-1.0)<1e-6);
 assert(std::abs(spectra::correlation(a,a,4)-1.0)<1e-6);
 const float b[]={-1.f,1.f,-1.f,1.f};
 assert(std::abs(spectra::correlation(a,b,4)+1.0)<1e-6);
 spectra::Ring ring;ring.push(0.25f);float v=0;assert(ring.pop(&v,1)==1&&v==0.25f);
}
