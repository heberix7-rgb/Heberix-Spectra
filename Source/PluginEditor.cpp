#include "PluginEditor.h"
#include <cmath>
SpectraEditor::SpectraEditor(SpectraProcessor& p):AudioProcessorEditor(&p),proc(p) {
 setSize(1100,700);
 addAndMakeVisible(hold);hold.onClick=[this]{frozen=!frozen;hold.setToggleState(frozen,juce::dontSendNotification);};
 addAndMakeVisible(reset);reset.onClick=[this]{proc.peakL=0;proc.peakR=0;peakL=peakR=0;};
 addAndMakeVisible(resolution);resolution.addItem("FFT 4096",1);resolution.setSelectedId(1);resolution.setEnabled(false);
 startTimerHz(30);
}
void SpectraEditor::resized(){auto top=getLocalBounds().removeFromTop(70);resolution.setBounds(top.removeFromRight(130).reduced(8));reset.setBounds(top.removeFromRight(100).reduced(8));hold.setBounds(top.removeFromRight(100).reduced(8));}
void SpectraEditor::timerCallback(){
 if(frozen)return;
 std::array<float,4096> incoming{};
 auto n=proc.left.pop(incoming.data(),incoming.size());
 if(n){
  if(n>=input.size())std::copy(incoming.end()-input.size(),incoming.end(),input.begin());
  else {std::move(input.begin()+n,input.end(),input.begin());std::copy_n(incoming.begin(),n,input.end()-n);}
  fftData.fill(0);
  for(int i=0;i<4096;++i){const float w=0.5f-0.5f*std::cos(juce::MathConstants<float>::twoPi*i/4095.f);fftData[(size_t)i]=input[(size_t)i]*w;}
  fft.performFrequencyOnlyForwardTransform(fftData.data());
  for(int k=0;k<=2048;++k){const float mag=fftData[(size_t)k]/1023.75f;const float d=juce::Decibels::gainToDecibels(mag,-100.f);db[(size_t)k]=0.65f*db[(size_t)k]+0.35f*d;}
 }
 peakL=std::max(peakL,proc.peakL.load());peakR=std::max(peakR,proc.peakR.load());repaint();
}
void SpectraEditor::paint(juce::Graphics& g){
 g.fillAll(juce::Colour(0xff14191d));
 auto area=getLocalBounds();auto header=area.removeFromTop(70);
 g.setColour(juce::Colour(0xff222b30));g.fillRect(header);
 g.setColour(juce::Colours::white);g.setFont(28);g.drawText("HEBERIX  SPECTRA",20,8,500,40,juce::Justification::centredLeft);
 g.setFont(12);g.setColour(juce::Colour(0xff9fb4b6));g.drawText("Spectrum Analyzer | FFT 4096 | v0.1",22,45,400,20,juce::Justification::centredLeft);
 auto plot=juce::Rectangle<float>(28.f,100.f,float(getWidth()-150),float(getHeight()-210));
 g.setColour(juce::Colour(0xff0b1013));g.fillRoundedRectangle(plot,6);
 g.setColour(juce::Colour(0xff2b383e));
 for(int d=-90;d<=0;d+=6){float y=plot.getY()+plot.getHeight()*float(-d)/90.f;g.drawHorizontalLine(int(y),plot.getX(),plot.getRight());}
 for(float f:{20.f,40.f,60.f,100.f,200.f,400.f,1000.f,2000.f,4000.f,10000.f,20000.f}){
  float x=plot.getX()+plot.getWidth()*std::log(f/20.f)/std::log(1000.f);
  g.drawVerticalLine(int(x),plot.getY(),plot.getBottom());
  g.setColour(juce::Colour(0xffa8b4b8));g.setFont(11);g.drawText(f>=1000?juce::String(f/1000.f,0)+"k":juce::String(int(f)),int(x)-16,int(plot.getBottom())+5,40,18,juce::Justification::centred);g.setColour(juce::Colour(0xff2b383e));
 }
 juce::Path path;path.startNewSubPath(plot.getX(),plot.getBottom());
 const double sr=proc.rate.load();
 for(int px=0;px<int(plot.getWidth());++px){
  const float f=20.f*std::pow(1000.f,float(px)/plot.getWidth());
  const int bin=juce::jlimit(0,2048,int(std::round(f*4096.0/sr)));
  const float d=juce::jlimit(-90.f,0.f,db[(size_t)bin]);
  const float y=plot.getY()+(-d/90.f)*plot.getHeight();
  path.lineTo(plot.getX()+float(px),y);
 }
 path.lineTo(plot.getRight(),plot.getBottom());path.closeSubPath();
 g.setColour(juce::Colour(0x995f980e));g.fillPath(path);
 g.setColour(juce::Colour(0xff9cce1d));g.strokePath(path,juce::PathStrokeType(1.5f));
 auto meters=juce::Rectangle<float>(float(getWidth()-106),100.f,80.f,plot.getHeight());
 g.setColour(juce::Colour(0xff253037));g.fillRoundedRectangle(meters,5);
 auto meter=[&](float level,float x){float d=juce::Decibels::gainToDecibels(level,-60.f);float frac=juce::jlimit(0.f,1.f,(d+60.f)/66.f);auto rect=juce::Rectangle<float>(x,meters.getBottom()-10-(meters.getHeight()-20)*frac,22,(meters.getHeight()-20)*frac);g.setColour(juce::Colour(0xff8dbb21));g.fillRect(rect);};
 meter(proc.rmsL.load(),meters.getX()+12);meter(proc.rmsR.load(),meters.getX()+46);
 g.setColour(juce::Colours::white);g.setFont(14);g.drawText("L",int(meters.getX()+12),int(meters.getBottom()+2),22,20,juce::Justification::centred);g.drawText("R",int(meters.getX()+46),int(meters.getBottom()+2),22,20,juce::Justification::centred);
 auto stats=juce::Rectangle<int>(28,getHeight()-80,getWidth()-56,60);
 g.setColour(juce::Colour(0xff273137));g.fillRoundedRectangle(stats.toFloat(),6);
 g.setColour(juce::Colours::white);g.setFont(16);
 g.drawText("RMS L: "+juce::String(juce::Decibels::gainToDecibels(proc.rmsL.load(),-100.f),1)+" dBFS",stats.getX()+12,stats.getY()+10,230,35,juce::Justification::centredLeft);
 g.drawText("RMS R: "+juce::String(juce::Decibels::gainToDecibels(proc.rmsR.load(),-100.f),1)+" dBFS",stats.getX()+250,stats.getY()+10,230,35,juce::Justification::centredLeft);
 g.drawText("Correlation: "+juce::String(proc.corr.load(),2),stats.getX()+510,stats.getY()+10,250,35,juce::Justification::centredLeft);
}
