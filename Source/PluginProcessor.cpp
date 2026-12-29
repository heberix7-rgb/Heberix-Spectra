#include "PluginProcessor.h"
#include "PluginEditor.h"
SpectraProcessor::SpectraProcessor() : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)) {}
void SpectraProcessor::prepareToPlay(double sr,int) { rate.store(sr); peakL=peakR=rmsL=rmsR=corr=0; }
bool SpectraProcessor::isBusesLayoutSupported(const BusesLayout& l) const { auto x=l.getMainInputChannelSet();return (x==juce::AudioChannelSet::mono()||x==juce::AudioChannelSet::stereo())&&x==l.getMainOutputChannelSet(); }
template<typename T> void SpectraProcessor::process(juce::AudioBuffer<T>& b) {
    const int n=b.getNumSamples(), nc=b.getNumChannels();
    if(nc<1||n==0)return;
    double ssL=0,ssR=0,xy=0; float pl=0,pr=0;
    const auto* l=b.getReadPointer(0);const auto* r=b.getReadPointer(nc>1?1:0);
    for(int i=0;i<n;++i){
        const auto a=std::isfinite(double(l[i]))?float(l[i]):0.f;
        const auto c=std::isfinite(double(r[i]))?float(r[i]):0.f;
        left.push(a);right.push(c);
        pl=std::max(pl,std::abs(a));pr=std::max(pr,std::abs(c));
        ssL+=double(a)*a;ssR+=double(c)*c;xy+=double(a)*c;
    }
    auto storeMax=[](std::atomic<float>& dst,float v){float old=dst.load();while(v>old&&!dst.compare_exchange_weak(old,v)){};};
    storeMax(peakL,pl);storeMax(peakR,pr);
    rmsL.store(float(std::sqrt(ssL/n)));rmsR.store(float(std::sqrt(ssR/n)));
    const double denom=std::sqrt(ssL*ssR);
    corr.store(denom>1e-18?float(std::clamp(xy/denom,-1.0,1.0)):0.f);
    // Intentionally never modify buffer: bit-transparent pass-through.
}
void SpectraProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&) {process(b);}
void SpectraProcessor::processBlock(juce::AudioBuffer<double>& b,juce::MidiBuffer&) {process(b);}
void SpectraProcessor::getStateInformation(juce::MemoryBlock& dest) { juce::MemoryOutputStream s(dest,false);s.writeInt(1);s.writeInt(fftOrder.load()); }
void SpectraProcessor::setStateInformation(const void* data,int size) { if(size<8)return;juce::MemoryInputStream s(data,size,false);if(s.readInt()==1)fftOrder.store(juce::jlimit(10,14,s.readInt())); }
juce::AudioProcessorEditor* SpectraProcessor::createEditor(){return new SpectraEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new SpectraProcessor();}
