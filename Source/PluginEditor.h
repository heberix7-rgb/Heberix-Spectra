#pragma once
#include "PluginProcessor.h"
#include <juce_dsp/juce_dsp.h>
class SpectraEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
 explicit SpectraEditor(SpectraProcessor&);
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 void timerCallback() override;
 SpectraProcessor& proc;
 juce::dsp::FFT fft{12};
 std::array<float,4096> input{};
 std::array<float,8192> fftData{};
 std::array<float,2049> db{};
 juce::TextButton hold{"HOLD"}, reset{"RESET"};
 juce::ComboBox resolution;
 bool frozen=false;
 float peakL=0,peakR=0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectraEditor)
};
