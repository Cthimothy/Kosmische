#include "PluginEditor.h"
#include "Parameters.h"
#include "Presets.h"

using namespace juce;

Font Look::font (float height, bool bold, float hscale)
{
    return Font (FontOptions ("Arial", height, bold ? Font::bold : Font::plain)
                     .withHorizontalScale (hscale)
                     .withKerningFactor (0.06f));
}

// ===========================================================================
// Look and feel
// ===========================================================================
KosmischeLookAndFeel::KosmischeLookAndFeel()
{
    setColour (Label::textColourId, Look::ink);
    setColour (ComboBox::backgroundColourId, Colours::black);
    setColour (ComboBox::textColourId, Look::ink);
    setColour (ComboBox::outlineColourId, Colour (0xff555555));
    setColour (ComboBox::arrowColourId, Look::ink);
    setColour (PopupMenu::backgroundColourId, Colour (0xff101010));
    setColour (PopupMenu::textColourId, Look::ink);
    setColour (PopupMenu::highlightedBackgroundColourId, Look::amber.darker (0.3f));
    setColour (PopupMenu::highlightedTextColourId, Colours::black);
    setColour (TextButton::textColourOffId, Look::ink);
    setColour (TextButton::textColourOnId, Colours::black);
    setColour (TooltipWindow::backgroundColourId, Colour (0xff101010));
    setColour (TooltipWindow::textColourId, Look::ink);
    setColour (TooltipWindow::outlineColourId, Colour (0xff555555));
    setColour (BubbleComponent::backgroundColourId, Colours::black);
    setColour (BubbleComponent::outlineColourId, Look::amber);
}

Font KosmischeLookAndFeel::getTextButtonFont (TextButton&, int)  { return Look::font (12.0f); }
Font KosmischeLookAndFeel::getComboBoxFont (ComboBox&)           { return Look::font (12.0f); }
Font KosmischeLookAndFeel::getPopupMenuFont()                    { return Look::font (14.0f, false, 1.0f); }
Font KosmischeLookAndFeel::getLabelFont (Label&)                 { return Look::font (10.5f); }
Font KosmischeLookAndFeel::getSliderPopupFont (Slider&)          { return Look::font (13.0f); }

void KosmischeLookAndFeel::drawBubble (Graphics& g, BubbleComponent&, const Point<float>&, const Rectangle<float>& body)
{
    g.setColour (Colours::black);
    g.fillRect (body);
    g.setColour (Look::amber);
    g.drawRect (body, 1.0f);
}

void KosmischeLookAndFeel::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox& box)
{
    g.setColour (Colours::black);
    g.fillRect (0, 0, w, h);
    g.setColour (Colour (0xff5a5a5a));
    g.drawRect (0, 0, w, h, 1);
    Path tri;
    tri.addTriangle ((float) w - 14, h * 0.4f, (float) w - 6, h * 0.4f, (float) w - 10, h * 0.65f);
    g.setColour (Look::ink.withAlpha (box.isEnabled() ? 1.0f : 0.4f));
    g.fillPath (tri);
}

void KosmischeLookAndFeel::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    g.setGradientFill (ColourGradient (down ? Look::amber.darker (0.2f) : Colour (0xff2a2a2a), r.getX(), r.getY(),
                                       down ? Look::amber.darker (0.6f) : Colour (0xff050505), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, 2.0f);
    g.setColour (highlighted ? Look::silver : Colour (0xff6a6a6a));
    g.drawRoundedRectangle (r, 2.0f, 1.2f);
}

// Bat-handle toggle switch with its label above
void KosmischeLookAndFeel::drawToggleButton (Graphics& g, ToggleButton& b, bool highlighted, bool)
{
    auto area = b.getLocalBounds().toFloat();
    g.setColour (Look::ink);
    g.setFont (Look::font (10.5f));
    g.drawText (b.getButtonText(), area.removeFromTop (14.0f), Justification::centred);

    const bool on = b.getToggleState();
    const auto c = area.getCentre();
    const float nut = jmin (area.getWidth(), area.getHeight()) * 0.16f + 3.0f;

    // ON / OFF markings
    g.setColour (Look::dimInk);
    g.setFont (Look::font (8.5f));
    g.drawText ("ON",  Rectangle<float> (c.x + nut + 2, c.y - nut * 2.2f, 24, 10), Justification::centredLeft);
    g.drawText ("OFF", Rectangle<float> (c.x + nut + 2, c.y + nut * 1.2f, 24, 10), Justification::centredLeft);

    // Hex nut
    Path hex;
    hex.addPolygon (c, 6, nut, 0.0f);
    g.setGradientFill (ColourGradient (Colour (0xffe8e8e8), c.x - nut, c.y - nut, Colour (0xff70757a), c.x + nut, c.y + nut, false));
    g.fillPath (hex);
    g.setColour (Colour (0xff202020));
    g.fillEllipse (c.x - nut * 0.45f, c.y - nut * 0.45f, nut * 0.9f, nut * 0.9f);

    // Lever
    const float len = nut * 2.3f;
    const float dir = on ? -1.0f : 1.0f;
    const Point<float> tip (c.x, c.y + dir * len);
    Path lever;
    lever.startNewSubPath (c);
    lever.lineTo (tip);
    g.setColour (Colour (0xff404448));
    g.strokePath (lever, PathStrokeType (nut * 0.62f, PathStrokeType::curved, PathStrokeType::rounded));
    g.setGradientFill (ColourGradient (Colours::white, tip.x - 3, tip.y, Colour (0xff8a8f94), tip.x + 4, tip.y, false));
    g.strokePath (lever, PathStrokeType (nut * 0.45f, PathStrokeType::curved, PathStrokeType::rounded));
    g.setColour (Colours::white.withAlpha (highlighted ? 0.9f : 0.6f));
    g.fillEllipse (tip.x - nut * 0.32f, tip.y - nut * 0.32f, nut * 0.64f, nut * 0.64f);
}

void KosmischeLookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                                             float startAngle, float endAngle, Slider& s)
{
    const auto bounds = Rectangle<int> (x, y, w, h).toFloat();
    const float angle = startAngle + pos * (endAngle - startAngle);
    const auto choices = s.getProperties()["choices"].toString();

    if (choices.isNotEmpty())
        drawSwitch (g, bounds, angle, startAngle, endAngle, s, StringArray::fromTokens (choices, "|", {}));
    else
        drawKnob (g, bounds, angle, startAngle, endAngle, s);
}

void KosmischeLookAndFeel::drawKnob (Graphics& g, Rectangle<float> b, float angle, float startAngle, float endAngle, Slider& s)
{
    const bool scale = ! (bool) s.getProperties()["noScale"];
    const float r = jmin (b.getWidth(), b.getHeight()) * 0.5f - (scale ? 12.0f : 3.0f);
    const auto c = b.getCentre();
    const float alpha = s.isEnabled() ? 1.0f : 0.4f;

    // Silk-screened 0-10 scale
    if (scale)
    {
        g.setFont (Look::font (8.5f, false, 1.0f));
        const int stepN = r < 32.0f ? 5 : 1;
        for (int i = 0; i <= 10; ++i)
        {
            const float a = startAngle + (endAngle - startAngle) * i / 10.0f;
            const Point<float> dir (std::sin (a), -std::cos (a));
            g.setColour (Look::ink.withAlpha (0.8f * alpha));
            g.drawLine (Line<float> (c + dir * (r + 1.5f), c + dir * (r + 4.0f)), 1.0f);
            if (i % stepN == 0)
            {
                const auto p = c + dir * (r + 9.0f);
                g.drawText (String (i), Rectangle<float> (p.x - 8, p.y - 5, 16, 10), Justification::centred);
            }
        }
    }

    // Shadow
    g.setColour (Colours::black.withAlpha (0.6f));
    g.fillEllipse (c.x - r + 1.5f, c.y - r + 2.5f, r * 2, r * 2);

    // Knurled black skirt
    g.setGradientFill (ColourGradient (Colour (0xff3a3a3a), c.x, c.y - r, Colour (0xff070707), c.x, c.y + r, false));
    g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
    g.setColour (Colour (0xff4a4a4a).withAlpha (alpha));
    for (int i = 0; i < 40; ++i)
    {
        const float a = MathConstants<float>::twoPi * i / 40.0f;
        const Point<float> dir (std::sin (a), -std::cos (a));
        g.drawLine (Line<float> (c + dir * (r * 0.86f), c + dir * (r - 0.5f)), 0.8f);
    }

    // White index line on the skirt
    const Point<float> dir (std::sin (angle), -std::cos (angle));
    g.setColour (Look::ink.withAlpha (alpha));
    g.drawLine (Line<float> (c + dir * (r * 0.62f), c + dir * (r * 0.97f)), jmax (1.5f, r * 0.09f));

    // Polished aluminium cap
    const float cr = r * 0.55f;
    g.setGradientFill (ColourGradient (Colour (0xfff7f7f7), c.x - cr * 0.6f, c.y - cr * 0.6f,
                                       Colour (0xff767b80), c.x + cr, c.y + cr, true));
    g.fillEllipse (c.x - cr, c.y - cr, cr * 2, cr * 2);
    g.setColour (Colours::black.withAlpha (0.5f));
    g.drawEllipse (c.x - cr, c.y - cr, cr * 2, cr * 2, 0.8f);
    g.setColour (Colour (0xff202020).withAlpha (alpha));
    g.drawLine (Line<float> (c + dir * (cr * 0.15f), c + dir * (cr * 0.9f)), 1.4f);

    if (! s.isEnabled())
    {
        g.setColour (Colours::black.withAlpha (0.45f));
        g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
    }
}

// Chicken-head rotary switch with labelled positions
void KosmischeLookAndFeel::drawSwitch (Graphics& g, Rectangle<float> b, float angle, float startAngle, float endAngle,
                                       Slider& s, const StringArray& labels)
{
    int maxChars = 1;
    for (auto& l : labels) maxChars = jmax (maxChars, l.length());
    const float r = jmax (6.0f, jmin (b.getWidth() * 0.5f - 9.0f - maxChars * 2.8f, b.getHeight() * 0.5f - 14.0f));
    const auto c = b.getCentre();
    const int n = labels.size();
    const int sel = (int) std::lround (s.getValue() - s.getMinimum());

    g.setFont (Look::font (8.5f, true, 0.9f));
    for (int i = 0; i < n; ++i)
    {
        const float a = n > 1 ? startAngle + (endAngle - startAngle) * i / (float) (n - 1) : 0.0f;
        const Point<float> dir (std::sin (a), -std::cos (a));
        g.setColour (i == sel ? Look::ink : Look::dimInk);
        g.fillEllipse (Rectangle<float> (2.2f, 2.2f).withCentre (c + dir * (r + 2.5f)));
        const auto p = c + dir * (r + 9.0f);
        g.drawText (labels[i], Rectangle<float> (p.x - 14, p.y - 5, 28, 10), Justification::centred);
    }

    // Round black base
    const float br = r * 0.8f;
    g.setGradientFill (ColourGradient (Colour (0xff3c3c3c), c.x, c.y - br, Colour (0xff080808), c.x, c.y + br, false));
    g.fillEllipse (c.x - br, c.y - br, br * 2, br * 2);

    // Pointer ("chicken head")
    Path ptr;
    ptr.startNewSubPath (0.0f, -r * 0.98f);
    ptr.lineTo (r * 0.26f, -r * 0.1f);
    ptr.quadraticTo (r * 0.3f, r * 0.45f, 0.0f, r * 0.5f);
    ptr.quadraticTo (-r * 0.3f, r * 0.45f, -r * 0.26f, -r * 0.1f);
    ptr.closeSubPath();
    const auto t = AffineTransform::rotation (angle).translated (c);
    g.setColour (Colours::black.withAlpha (0.6f));
    g.fillPath (ptr, t.translated (1.5f, 2.0f));
    g.setGradientFill (ColourGradient (Colour (0xff4a4a4a), c.x - r * 0.3f, c.y - r * 0.3f, Colour (0xff050505), c.x + r * 0.4f, c.y + r * 0.4f, false));
    g.fillPath (ptr, t);
    g.setColour (Look::ink);
    g.drawLine (Line<float> (Point<float> (0, -r * 0.9f).transformedBy (t), Point<float> (0, -r * 0.25f).transformedBy (t)), 1.6f);
}

// ===========================================================================
// Step lamp
// ===========================================================================
void StepLamp::paint (Graphics& g)
{
    const auto b = getLocalBounds().toFloat();
    const auto c = b.getCentre();
    const float r = jmin (b.getWidth(), b.getHeight()) * 0.28f;

    if (lit)
    {
        ColourGradient glow (Look::amber.withAlpha (0.55f), c.x, c.y, Look::amber.withAlpha (0.0f), c.x + r * 2.6f, c.y, true);
        g.setGradientFill (glow);
        g.fillEllipse (c.x - r * 2.6f, c.y - r * 2.6f, r * 5.2f, r * 5.2f);
    }

    // Chrome bezel
    g.setGradientFill (ColourGradient (Colour (0xffe0e0e0), c.x - r, c.y - r, Colour (0xff505458), c.x + r, c.y + r, false));
    g.fillEllipse (c.x - r * 1.3f, c.y - r * 1.3f, r * 2.6f, r * 2.6f);

    // Lens
    if (lit)
    {
        ColourGradient lens (Colour (0xfffff4c8), c.x - r * 0.3f, c.y - r * 0.3f, Colour (0xffd35a00), c.x + r, c.y + r, true);
        lens.addColour (0.45, Look::amber);
        g.setGradientFill (lens);
    }
    else
    {
        g.setGradientFill (ColourGradient (Colour (0xff6a3c0c), c.x - r * 0.3f, c.y - r * 0.3f, Look::amberDark, c.x + r, c.y + r, true));
    }
    g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
    g.setColour (Colours::white.withAlpha (lit ? 0.7f : 0.25f));
    g.fillEllipse (c.x - r * 0.55f, c.y - r * 0.6f, r * 0.45f, r * 0.35f);
}

// ===========================================================================
// Panel
// ===========================================================================
KosmischePanel::KosmischePanel (KosmischeProcessor& p)
    : proc (p), keyboard (p.keyboardState, MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&lnf);

    // ---- Oscillators
    const StringArray waves { "SAW", "SQR", "TRI", "PLS" };
    const StringArray feet  { "32'", "16'", "8'", "4'", "2'" };
    for (int n = 1; n <= 3; ++n)
    {
        rotarySwitch (PID::oscOct (n), "RANGE", feet, "Octave range in organ footage: 16' is one octave below 8'.");
        rotarySwitch (PID::oscWave (n), "WAVEFORM", waves, "Sawtooth, square, triangle or narrow pulse.");
        knob (PID::oscFine (n), "FREQUENCY", "Fine tuning (cents). Detune oscillators against each other for that thick, beating sound.");
        knob (PID::oscLevel (n), "VOLUME", "Oscillator level into the filter.");
    }

    // ---- Mixer / controller
    knob (PID::noise, "NOISE", "White noise into the filter.");
    knob (PID::glide, "GLIDE", "Portamento between notes.");
    combo (PID::keyMode, "KEYS", Choices::keyMode,
           "Transpose seq: hold a key to transpose the running sequence (lowest key wins).\nPlay voice: keys play the voice directly.");
    knob (PID::seqLevel, "SEQ VOICE", "Level of the sequenced voice.");
    knob (PID::padLevel, "ENSEMBLE", "Level of the string/choir ensemble (played by your keys).");
    knob (PID::master, "MASTER", "Master output.");

    // ---- Filter
    knob (PID::cutoff, "CUTOFF FREQUENCY", "Ladder filter cutoff. The heart of the sound: sweep it slowly while the sequence runs.");
    knob (PID::reso, "EMPHASIS", "Resonance. Near 10 the filter starts to whistle.");
    knob (PID::envAmt, "CONTOUR AMT", "How far the filter contour opens the filter on each step.");
    knob (PID::keyTrack, "KBD TRACK", "Filter follows pitch, so high notes stay bright.");
    knob (PID::drive, "DRIVE", "Overdrives the ladder input for a fatter, grittier tone.");

    // ---- Envelopes
    knob (PID::fA, "ATTACK", "Filter contour attack");
    knob (PID::fD, "DECAY", "Filter contour decay. Short = plucky sequence.");
    knob (PID::fS, "SUSTAIN", "Filter contour sustain level");
    knob (PID::fR, "RELEASE", "Filter contour release");
    knob (PID::aA, "ATTACK", "Loudness attack");
    knob (PID::aD, "DECAY", "Loudness decay");
    knob (PID::aS, "SUSTAIN", "Loudness sustain");
    knob (PID::aR, "RELEASE", "Loudness release");

    // ---- Ensemble
    knob (PID::padMix, "STR/CHOIR", "Blend from string machine to choir.");
    rotarySwitch (PID::padOctave, "RANGE", Choices::padOctave, "Octave of the ensemble.");
    knob (PID::padBright, "TONE", "Darker to brighter.");
    knob (PID::padEnsemble, "CHORUS", "The swirling string-ensemble chorus.");
    knob (PID::padWow, "TAPE WOW", "Wobbly tape-replay pitch drift, like an old tape-loop keyboard.");
    knob (PID::padAttack, "ATTACK", "Fade-in time");
    knob (PID::padRelease, "RELEASE", "Fade-out time");

    // ---- Effects
    toggle (PID::phaserOn, "PHASER", "Slow-sweeping phaser");
    knob (PID::phaserRate, "RATE", "Phaser speed");
    knob (PID::phaserDepth, "DEPTH", "Phaser sweep range");
    knob (PID::phaserFb, "FEEDBACK", "Phaser intensity");
    toggle (PID::echoOn, "ECHO", "Tape echo");
    rotarySwitch (PID::echoTime, "TIME", StringArray { "1/16", "1/8", "3/16", "1/4", "3/8", "1/2" },
                  "Echo time, locked to the sequencer tempo. 3/16 (dotted eighth) is the classic cascading sequence echo.");
    knob (PID::echoFb, "REPEATS", "Echo feedback. High settings build up and saturate like tape.");
    knob (PID::echoWow, "WOW/FLUTTER", "Tape speed wobble on the echoes.");
    knob (PID::echoMix, "ECHO LEVEL", "Echo level");
    toggle (PID::verbOn, "REVERB", "Reverb");
    knob (PID::verbSize, "SIZE", "Room size");
    knob (PID::verbDamp, "DAMPING", "Darkens the reverb tail");
    knob (PID::verbMix, "LEVEL", "Reverb level");

    // ---- Sequencer controls
    toggle (PID::seqRun, "RUN", "Run the sequencer continuously. Off: it runs while you hold a key.");
    toggle (PID::seqLatch, "LATCH", "Keep running after you let go of the keys.");
    toggle (PID::seqSync, "SYNC", "Follow Bitwig's tempo and transport.");
    knob (PID::seqBpm, "TEMPO", "Sequencer tempo (BPM)");
    rotarySwitch (PID::seqRate, "RATE", StringArray { "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32" }, "Step length");
    knob (PID::seqLength, "LENGTH", "Number of steps (1-16)");
    rotarySwitch (PID::seqDir, "DIRECTION", StringArray { "FWD", "BWD", "P-P", "RND" }, "Forward, backward, ping-pong or random");
    knob (PID::seqGate, "GATE", "Note length within each step");
    rotarySwitch (PID::seqOctave, "OCTAVE", Choices::seqOctave, "Octave of the sequence");
    combo (PID::seqScale, "SCALE", Choices::seqScale, "Scale used by the RANDOM button");
    knobs[PID::seqLength]->slider.getProperties().set ("noScale", false);

    randomButton.setTooltip ("Make a new random pattern in the chosen scale");
    randomButton.onClick = [this] { proc.randomisePattern(); };
    addAndMakeVisible (randomButton);

    for (int i = 0; i < PID::steps; ++i)
    {
        auto& k = knob (PID::stepPitch (i), {}, "Step " + String (i + 1) + " pitch (semitones)");
        k.slider.getProperties().set ("noScale", true);
        rotarySwitch (PID::stepRatchet (i), {}, StringArray { "1", "2", "3", "4" }, "Step " + String (i + 1) + " repeats (ratchet)");
        toggle (PID::stepGate (i), {}, "Step " + String (i + 1) + " on/off");
        addAndMakeVisible (lamps[(size_t) i]);
    }

    // ---- Presets
    const auto& presets = getFactoryPresets();
    for (int i = 0; i < (int) presets.size(); ++i)
        presetBox.addItem (presets[(size_t) i].name, i + 1);
    presetBox.onChange = [this] {
        const int idx = presetBox.getSelectedId() - 1;
        if (idx >= 0 && idx != proc.getCurrentProgram()) proc.setCurrentProgram (idx);
    };
    prevButton.onClick = [this] { proc.setCurrentProgram ((proc.getCurrentProgram() + proc.getNumPrograms() - 1) % proc.getNumPrograms()); };
    nextButton.onClick = [this] { proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % proc.getNumPrograms()); };
    for (auto* c : std::initializer_list<Component*> { &presetBox, &prevButton, &nextButton })
        addAndMakeVisible (c);

    // ---- Keyboard
    keyboard.setAvailableRange (24, 96);
    keyboard.setLowestVisibleKey (24);
    keyboard.setColour (MidiKeyboardComponent::whiteNoteColourId, Colour (0xfff1e9d6));
    keyboard.setColour (MidiKeyboardComponent::blackNoteColourId, Colour (0xff111111));
    keyboard.setColour (MidiKeyboardComponent::keySeparatorLineColourId, Colour (0xff6e6658));
    keyboard.setColour (MidiKeyboardComponent::keyDownOverlayColourId, Look::amber.withAlpha (0.8f));
    keyboard.setColour (MidiKeyboardComponent::mouseOverKeyOverlayColourId, Look::amber.withAlpha (0.25f));
    keyboard.setColour (MidiKeyboardComponent::shadowColourId, Colours::black.withAlpha (0.5f));
    addAndMakeVisible (keyboard);

    buildCaches();
    setSize (W, H);      // lays everything out; must come after all controls exist
    refresh();
}

KosmischePanel::~KosmischePanel() { setLookAndFeel (nullptr); }

// ---------------------------------------------------------------------------
KosmischePanel::Knob& KosmischePanel::knob (const String& id, const String& label, const String& tip)
{
    auto k = std::make_unique<Knob>();
    k->slider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    k->slider.setPopupDisplayEnabled (true, true, this);
    k->slider.setTooltip (tip);
    k->att = std::make_unique<APVTS::SliderAttachment> (proc.state, id, k->slider);
    if (auto* p = proc.state.getParameter (id))
        k->slider.setDoubleClickReturnValue (true, p->convertFrom0to1 (p->getDefaultValue()));
    addAndMakeVisible (k->slider);
    if (label.isNotEmpty())
    {
        k->label.setText (label, dontSendNotification);
        k->label.setJustificationType (Justification::centred);
        addAndMakeVisible (k->label);
    }
    auto& ref = *k;
    knobs[id] = std::move (k);
    return ref;
}

KosmischePanel::Knob& KosmischePanel::rotarySwitch (const String& id, const String& label,
                                                    const StringArray& positions, const String& tip)
{
    auto& k = knob (id, label, tip);
    k.slider.getProperties().set ("choices", positions.joinIntoString ("|"));
    const float half = positions.size() <= 3 ? 0.42f : (positions.size() <= 4 ? 0.34f : 0.72f);
    k.slider.setRotaryParameters (MathConstants<float>::twoPi - MathConstants<float>::pi * half,
                                  MathConstants<float>::twoPi + MathConstants<float>::pi * half, true);
    k.slider.setPopupDisplayEnabled (false, false, nullptr);
    return k;
}

KosmischePanel::Toggle& KosmischePanel::toggle (const String& id, const String& label, const String& tip)
{
    auto t = std::make_unique<Toggle>();
    t->button.setButtonText (label);
    t->button.setTooltip (tip);
    t->att = std::make_unique<APVTS::ButtonAttachment> (proc.state, id, t->button);
    addAndMakeVisible (t->button);
    auto& ref = *t;
    toggles[id] = std::move (t);
    return ref;
}

KosmischePanel::Combo& KosmischePanel::combo (const String& id, const String& label, const StringArray& items, const String& tip)
{
    auto c = std::make_unique<Combo>();
    c->box.addItemList (items, 1);
    c->box.setTooltip (tip);
    c->att = std::make_unique<APVTS::ComboBoxAttachment> (proc.state, id, c->box);
    addAndMakeVisible (c->box);
    c->label.setText (label, dontSendNotification);
    c->label.setJustificationType (Justification::centred);
    addAndMakeVisible (c->label);
    auto& ref = *c;
    combos[id] = std::move (c);
    return ref;
}

// ---------------------------------------------------------------------------
void KosmischePanel::refresh()
{
    const int cur = proc.getCurrentStep();
    const int len = (int) proc.state.getRawParameterValue (PID::seqLength)->load();
    for (int i = 0; i < PID::steps; ++i)
        lamps[(size_t) i].setLit (i == cur);

    if (len != lastLength)
    {
        lastLength = len;
        for (int i = 0; i < PID::steps; ++i)
        {
            const float a = i < len ? 1.0f : 0.35f;
            knobs[PID::stepPitch (i)]->slider.setAlpha (a);
            knobs[PID::stepRatchet (i)]->slider.setAlpha (a);
            toggles[PID::stepGate (i)]->button.setAlpha (a);
            lamps[(size_t) i].setAlpha (a);
        }
    }

    const bool playMode = proc.state.getRawParameterValue (PID::keyMode)->load() > 0.5f;
    toggles[PID::seqLatch]->button.setEnabled (! playMode);

    if (presetBox.getSelectedId() != proc.getCurrentProgram() + 1)
        presetBox.setSelectedId (proc.getCurrentProgram() + 1, dontSendNotification);
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------
Rectangle<int> KosmischePanel::module (Rectangle<int> r, const String& title)
{
    modules.push_back ({ r, title });
    return r.reduced (10, 8).withTrimmedTop (22);
}

void KosmischePanel::place (const String& id, Rectangle<int> cell)
{
    if (auto it = knobs.find (id); it != knobs.end())
    {
        auto& k = *it->second;
        if (k.label.getText().isNotEmpty())
            k.label.setBounds (cell.removeFromTop (14));
        k.slider.setBounds (cell);
    }
    else if (auto t = toggles.find (id); t != toggles.end())
        t->second->button.setBounds (cell);
    else if (auto c = combos.find (id); c != combos.end())
    {
        c->second->label.setBounds (cell.removeFromTop (14));
        c->second->box.setBounds (cell.withSizeKeepingCentre (cell.getWidth() - 4, 24));
    }
}

void KosmischePanel::placeRow (Rectangle<int> r, std::initializer_list<String> ids)
{
    const int w = r.getWidth() / (int) ids.size();
    for (auto& id : ids)
        place (id, r.removeFromLeft (w));
}

void KosmischePanel::resized()
{
    modules.clear();
    constexpr int cheek = 28, gap = 6;
    auto area = getLocalBounds().withTrimmedLeft (cheek).withTrimmedRight (cheek).reduced (0, 8);

    // ---- Top rail: name + program selector
    rail = area.removeFromTop (44);
    {
        auto r = rail.reduced (14, 9);
        auto right = r.removeFromRight (380);
        nextButton.setBounds (right.removeFromRight (28));
        right.removeFromRight (4);
        presetBox.setBounds (right.removeFromRight (270));
        right.removeFromRight (4);
        prevButton.setBounds (right.removeFromRight (28));
    }
    area.removeFromTop (gap);

    keyboard.setBounds (area.removeFromBottom (62));
    keyboard.setKeyWidth (keyboard.getWidth() / 43.0f);   // 43 white keys from C1 to C7
    area.removeFromBottom (gap);

    // ---- Row 1: oscillators, mixer, filter, contours
    auto row1 = area.removeFromTop (272);
    for (int n = 1; n <= 3; ++n)
    {
        auto m = module (row1.removeFromLeft (168), "OSCILLATOR " + String (n));
        row1.removeFromLeft (gap);
        auto top = m.removeFromTop (m.getHeight() / 2);
        place (PID::oscOct (n), top.removeFromLeft (top.getWidth() / 2));
        place (PID::oscWave (n), top);
        place (PID::oscFine (n), m.removeFromLeft (m.getWidth() / 2));
        place (PID::oscLevel (n), m);
    }
    {
        auto m = module (row1.removeFromLeft (214), "MIXER");
        row1.removeFromLeft (gap);
        auto keys = m.removeFromBottom (40);
        auto& kc = *combos[PID::keyMode];
        kc.label.setBounds (keys.removeFromLeft (44));
        kc.box.setBounds (keys.withSizeKeepingCentre (keys.getWidth(), 24));
        auto top = m.removeFromTop (m.getHeight() / 2);
        placeRow (top.withTrimmedLeft (top.getWidth() / 6).withTrimmedRight (top.getWidth() / 6), { PID::noise, PID::glide });
        placeRow (m, { PID::seqLevel, PID::padLevel, PID::master });
    }
    {
        auto m = module (row1.removeFromLeft (282), "LOW PASS FILTER");
        row1.removeFromLeft (gap);
        auto top = m.removeFromTop (m.getHeight() * 11 / 20);
        place (PID::cutoff, top.removeFromLeft (top.getWidth() * 3 / 5));
        place (PID::reso, top);
        placeRow (m, { PID::envAmt, PID::keyTrack, PID::drive });
    }
    {
        auto m = module (row1, "CONTOUR GENERATORS");
        auto top = m.removeFromTop (m.getHeight() / 2);
        top.removeFromTop (12);
        m.removeFromTop (12);
        placeRow (top, { PID::fA, PID::fD, PID::fS, PID::fR });
        placeRow (m, { PID::aA, PID::aD, PID::aS, PID::aR });
    }
    area.removeFromTop (gap);

    // ---- Row 2: ensemble + effects
    auto row2 = area.removeFromTop (186);
    {
        auto m = module (row2.removeFromLeft (452), "STRING ENSEMBLE");
        row2.removeFromLeft (gap);
        m.removeFromTop (8);
        placeRow (m, { PID::padMix, PID::padOctave, PID::padBright, PID::padEnsemble, PID::padWow, PID::padAttack, PID::padRelease });
    }
    auto fxModule = [&] (int width, const String& title, const String& onId, std::initializer_list<String> ids)
    {
        auto r = width > 0 ? row2.removeFromLeft (width) : row2;
        auto m = module (r, title);
        if (width > 0) row2.removeFromLeft (gap);
        toggles[onId]->button.setButtonText ({});
        m.removeFromTop (8);
        const int cw = m.getWidth() / (int) (ids.size() + 1);
        toggles[onId]->button.setBounds (m.removeFromLeft (cw).withTrimmedTop (6).withSizeKeepingCentre (cw, 70));
        placeRow (m, ids);
    };
    fxModule (250, "PHASER", PID::phaserOn, { PID::phaserRate, PID::phaserDepth, PID::phaserFb });
    fxModule (380, "TAPE ECHO", PID::echoOn, { PID::echoTime, PID::echoFb, PID::echoWow, PID::echoMix });
    fxModule (0, "REVERB", PID::verbOn, { PID::verbSize, PID::verbDamp, PID::verbMix });
    area.removeFromTop (gap);

    // ---- Row 3: sequencer
    {
        auto m = module (area, "SEQUENTIAL CONTROLLER - 16 STEPS");
        auto left = m.removeFromLeft (300);
        auto bottom = left.removeFromBottom (30);
        place (PID::seqScale, bottom.removeFromLeft (150).withTrimmedTop (-14));
        combos[PID::seqScale]->label.setBounds (combos[PID::seqScale]->label.getBounds());
        bottom.removeFromLeft (10);
        randomButton.setBounds (bottom.reduced (4, 2));
        left.removeFromBottom (6);
        const int rh = left.getHeight() / 3;
        placeRow (left.removeFromTop (rh), { PID::seqRun, PID::seqLatch, PID::seqSync });
        placeRow (left.removeFromTop (rh), { PID::seqBpm, PID::seqRate, PID::seqLength });
        placeRow (left, { PID::seqDir, PID::seqGate, PID::seqOctave });

        m.removeFromLeft (52);                     // row captions painted here
        stepArea = m;
        const int cw = m.getWidth() / PID::steps;
        for (int i = 0; i < PID::steps; ++i)
        {
            auto col = m.removeFromLeft (cw);
            col.removeFromTop (14);                // step number painted
            lamps[(size_t) i].setBounds (col.removeFromTop (30).withSizeKeepingCentre (30, 30));
            knobs[PID::stepPitch (i)]->slider.setBounds (col.removeFromTop (66).reduced (4, 2));
            knobs[PID::stepRatchet (i)]->slider.setBounds (col.removeFromTop (76));
            toggles[PID::stepGate (i)]->button.setBounds (col.withSizeKeepingCentre (cw, jmin (60, col.getHeight())));
        }
    }
}

// ---------------------------------------------------------------------------
// Painting
// ---------------------------------------------------------------------------
void KosmischePanel::buildCaches()
{
    // Walnut cabinet cheeks
    auto makeWood = [] (int seed)
    {
        Image img (Image::RGB, 28, H, true);
        Graphics g (img);
        g.setGradientFill (ColourGradient (Colour (0xff4a2a14), 0, 0, Colour (0xff6b3f1f), 28, 0, false));
        g.fillAll();
        Random rng (seed);
        for (int i = 0; i < 70; ++i)
        {
            const float x0 = rng.nextFloat() * 28.0f;
            const float amp = 0.6f + rng.nextFloat() * 2.2f;
            const float freq = 0.004f + rng.nextFloat() * 0.01f;
            const float phase = rng.nextFloat() * 6.28f;
            Path p;
            p.startNewSubPath (x0, 0);
            for (int y = 0; y <= H; y += 8)
                p.lineTo (x0 + amp * std::sin (y * freq + phase), (float) y);
            g.setColour ((rng.nextBool() ? Colour (0xff2a160a) : Colour (0xff8a5a32)).withAlpha (0.15f + rng.nextFloat() * 0.25f));
            g.strokePath (p, PathStrokeType (0.6f + rng.nextFloat() * 1.4f));
        }
        g.setGradientFill (ColourGradient (Colours::white.withAlpha (0.08f), 0, 0, Colours::black.withAlpha (0.25f), 28, 0, false));
        g.fillAll();
        return img;
    };
    woodLeft = makeWood (7);
    woodRight = makeWood (19);

    // Brushed aluminium rail
    railImage = Image (Image::RGB, W - 56, 44, true);
    {
        Graphics g (railImage);
        g.setGradientFill (ColourGradient (Colour (0xffdfe2e5), 0, 0, Colour (0xffa9adb1), 0, 44, false));
        g.fillAll();
        Random rng (3);
        for (int i = 0; i < 400; ++i)
        {
            const float y = rng.nextFloat() * 44.0f;
            g.setColour ((rng.nextBool() ? Colours::white : Colours::black).withAlpha (0.03f + rng.nextFloat() * 0.05f));
            g.drawHorizontalLine ((int) y, rng.nextFloat() * 200.0f, (float) railImage.getWidth());
        }
    }
}

void KosmischePanel::paint (Graphics& g)
{
    g.fillAll (Colour (0xff050505));
    g.drawImageAt (woodLeft, 0, 0);
    g.drawImageAt (woodRight, W - 28, 0);

    auto screw = [&g] (float x, float y, float angle)
    {
        g.setGradientFill (ColourGradient (Colour (0xffeeeeee), x - 3, y - 3, Colour (0xff60656a), x + 3, y + 3, false));
        g.fillEllipse (x - 3.6f, y - 3.6f, 7.2f, 7.2f);
        g.setColour (Colour (0xff2a2a2a));
        g.drawLine (Line<float> (x - 2.6f * std::cos (angle), y - 2.6f * std::sin (angle),
                                 x + 2.6f * std::cos (angle), y + 2.6f * std::sin (angle)), 1.0f);
    };

    // Rail
    g.drawImageAt (railImage, rail.getX(), rail.getY());
    g.setColour (Colour (0xff1a1a1a));
    g.setFont (Font (FontOptions ("Arial", 26.0f, Font::bold).withKerningFactor (0.28f)));
    g.drawText ("KOSMISCHE", rail.withTrimmedLeft (30).withWidth (260), Justification::centredLeft);
    g.setFont (Look::font (10.5f, true, 1.0f));
    g.setColour (Colour (0xff3a3a3a));
    g.drawText ("SEQUENZER-SYNTHESIZER SYSTEM - MODEL 16", rail.withTrimmedLeft (300).withWidth (320),
                Justification::centredLeft);
    g.drawText ("PROGRAM", rail.withTrimmedRight (404).withTrimmedLeft (rail.getWidth() - 480), Justification::centredRight);
    screw ((float) rail.getX() + 12, (float) rail.getCentreY(), 0.6f);
    screw ((float) rail.getRight() - 12, (float) rail.getCentreY(), 2.1f);

    // Modules
    int idx = 0;
    for (const auto& m : modules)
    {
        auto r = m.r.toFloat();
        g.setGradientFill (ColourGradient (Colour (0xff1e1e1e), 0, r.getY(), Look::panel, 0, r.getBottom(), false));
        g.fillRect (r);
        g.setColour (Colours::white.withAlpha (0.07f));
        g.drawHorizontalLine (m.r.getY(), r.getX(), r.getRight());
        g.setColour (Look::panelEdge);
        g.drawRect (r, 1.0f);

        const float a = 0.4f + 0.9f * (float) ((idx * 37) % 7);
        screw (r.getX() + 7, r.getY() + 7, a);
        screw (r.getRight() - 7, r.getY() + 7, a + 1.1f);
        screw (r.getX() + 7, r.getBottom() - 7, a + 2.0f);
        screw (r.getRight() - 7, r.getBottom() - 7, a + 0.5f);
        ++idx;

        g.setColour (Look::ink);
        g.setFont (Font (FontOptions ("Arial", 12.5f, Font::bold).withKerningFactor (0.14f).withHorizontalScale (0.95f)));
        g.drawText (m.title, m.r.withHeight (26).withTrimmedTop (6), Justification::centred);
        const float tw = jmin (r.getWidth() - 40.0f, GlyphArrangement::getStringWidth (g.getCurrentFont(), m.title) + 30.0f);
        g.setColour (Look::ink.withAlpha (0.6f));
        g.drawHorizontalLine (m.r.getY() + 27, r.getCentreX() - tw / 2, r.getCentreX() + tw / 2);
    }

    // Contour row captions
    if (auto* k = knobs[PID::fA].get())
    {
        g.setFont (Look::font (9.5f));
        g.setColour (Look::dimInk);
        auto lr = k->label.getBounds();
        g.drawText ("FILTER CONTOUR", lr.getX(), lr.getY() - 14, 200, 12, Justification::centredLeft);
        auto ar = knobs[PID::aA]->label.getBounds();
        g.drawText ("LOUDNESS CONTOUR", ar.getX(), ar.getY() - 14, 200, 12, Justification::centredLeft);
    }

    // Sequencer step numbers + row captions
    if (! stepArea.isEmpty())
    {
        g.setFont (Look::font (11.0f));
        const int cw = stepArea.getWidth() / PID::steps;
        for (int i = 0; i < PID::steps; ++i)
        {
            g.setColour (i < lastLength ? Look::ink : Look::dimInk.withAlpha (0.5f));
            g.drawText (String (i + 1), stepArea.getX() + i * cw, stepArea.getY(), cw, 14, Justification::centred);
        }
        g.setFont (Look::font (9.5f));
        g.setColour (Look::dimInk);
        auto cap = [&] (const String& t, const Component& ref)
        {
            g.drawText (t, stepArea.getX() - 52, ref.getBounds().getCentreY() - 6, 50, 12, Justification::centredRight);
        };
        cap ("STEP", lamps[0]);
        cap ("PITCH", knobs[PID::stepPitch (0)]->slider);
        cap ("REPEAT", knobs[PID::stepRatchet (0)]->slider);
        cap ("GATE", toggles[PID::stepGate (0)]->button);
    }
}

// ===========================================================================
// Editor (scales the fixed-size panel)
// ===========================================================================
KosmischeEditor::KosmischeEditor (KosmischeProcessor& p)
    : AudioProcessorEditor (p), panel (p)
{
    addAndMakeVisible (panel);
    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) KosmischePanel::W / KosmischePanel::H);
    setResizeLimits (KosmischePanel::W / 2, KosmischePanel::H / 2, KosmischePanel::W * 3 / 2, KosmischePanel::H * 3 / 2);
    setSize ((int) (KosmischePanel::W * 0.9), (int) (KosmischePanel::H * 0.9));
    startTimerHz (30);
}

void KosmischeEditor::resized()
{
    const float s = (float) getWidth() / (float) KosmischePanel::W;
    panel.setTransform (AffineTransform::scale (s));
}
