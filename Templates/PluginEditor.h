/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class Params_overviewAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    Params_overviewAudioProcessorEditor (Params_overviewAudioProcessor&);
    ~Params_overviewAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    Params_overviewAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Params_overviewAudioProcessorEditor)
};
