#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

namespace Look
{
    const juce::Colour panel     { 0xff161616 };
    const juce::Colour panelEdge { 0xff050505 };
    const juce::Colour ink       { 0xffeeeae0 };   // white panel lettering
    const juce::Colour dimInk    { 0xff9a968c };
    const juce::Colour amber     { 0xffffa726 };
    const juce::Colour amberDark { 0xff3a2208 };
    const juce::Colour silver    { 0xffcfd2d4 };
    juce::Font font (float height, bool bold = true, float hscale = 0.92f);
}

class KosmischeLookAndFeel : public juce::LookAndFeel_V4
{
public:
    KosmischeLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool highlighted, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getLabelFont (juce::Label&) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    juce::Font getSliderPopupFont (juce::Slider&) override;
    void drawBubble (juce::Graphics&, juce::BubbleComponent&, const juce::Point<float>&, const juce::Rectangle<float>&) override;

private:
    void drawKnob (juce::Graphics&, juce::Rectangle<float>, float angle, float startAngle, float endAngle,
                   juce::Slider&);
    void drawSwitch (juce::Graphics&, juce::Rectangle<float>, float angle, float startAngle, float endAngle,
                     juce::Slider&, const juce::StringArray& labels);
};

// Incandescent step lamp
class StepLamp : public juce::Component
{
public:
    void setLit (bool l) { if (l != lit) { lit = l; repaint(); } }
    void paint (juce::Graphics&) override;
private:
    bool lit = false;
};

// Everything lives on this fixed-size panel, which the editor scales to fit.
class KosmischePanel : public juce::Component
{
public:
    static constexpr int W = 1400, H = 912;
    explicit KosmischePanel (KosmischeProcessor&);
    ~KosmischePanel() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void refresh();   // called by the editor's timer

private:
    using APVTS = juce::AudioProcessorValueTreeState;
    struct Knob   { juce::Slider slider; juce::Label label; std::unique_ptr<APVTS::SliderAttachment> att; };
    struct Toggle { juce::ToggleButton button; std::unique_ptr<APVTS::ButtonAttachment> att; };
    struct Combo  { juce::ComboBox box; juce::Label label; std::unique_ptr<APVTS::ComboBoxAttachment> att; };

    Knob&   knob   (const juce::String& id, const juce::String& label, const juce::String& tip);
    Knob&   rotarySwitch (const juce::String& id, const juce::String& label, const juce::StringArray& positions,
                          const juce::String& tip);
    Toggle& toggle (const juce::String& id, const juce::String& label, const juce::String& tip);
    Combo&  combo  (const juce::String& id, const juce::String& label, const juce::StringArray& items,
                    const juce::String& tip);

    juce::Rectangle<int> module (juce::Rectangle<int> r, const juce::String& title);
    void place (const juce::String& id, juce::Rectangle<int> cell);
    void placeRow (juce::Rectangle<int> r, std::initializer_list<juce::String> ids);
    void buildCaches();

    KosmischeProcessor& proc;
    KosmischeLookAndFeel lnf;
    juce::TooltipWindow tooltips { this, 700 };

    std::map<juce::String, std::unique_ptr<Knob>>   knobs;
    std::map<juce::String, std::unique_ptr<Toggle>> toggles;
    std::map<juce::String, std::unique_ptr<Combo>>  combos;
    std::array<StepLamp, 16> lamps;

    juce::ComboBox presetBox;
    juce::TextButton prevButton { "<" }, nextButton { ">" }, randomButton { "RANDOM" };
    juce::MidiKeyboardComponent keyboard;

    struct Module { juce::Rectangle<int> r; juce::String title; };
    std::vector<Module> modules;
    juce::Rectangle<int> rail, stepArea;
    juce::Image woodLeft, woodRight, railImage;
    int lastLength = -1;
};

class KosmischeEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit KosmischeEditor (KosmischeProcessor&);
    void resized() override;
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::black); }
private:
    void timerCallback() override { panel.refresh(); }
    KosmischePanel panel;
};
