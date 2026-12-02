/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (SÜDPOL 1A) */
/* SÜDPOL 1A's look, after the instrument: a red enamel frame round an anthracite plate, grey sections with white
 * print and their names in tabs; tall black fluted knobs with a white line and a printed 0-10 (a red top on FREQ), a
 * green morph LED by each knob that can morph; grey and black rubber keys with red LEDs; red 7-segment displays; a
 * wooden pitch stick. Drawn as vectors, the background at the screen's own pixel density (sharp up to 8K). Fonts embedded (Fira Sans, Anonymous Pro: SIL OFL, fonts/). */
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

namespace nq
{
namespace col
{
/* the frame's colour and all that goes with it (the section tabs, the FREQ cap, the LEDs, the displays): one of two
 * palettes, switched in the strip at the bottom - 0 SIGNAL ORANGE (amber light), 1 PETROL (ice-blue light) */
inline juce::Colour accent, accentDark, frameHi, frameLo, capHi, capLo, led, ledOff, lcd, lcdText, lcdOff, lcdHi, lcdLo;
inline int paletteNow = -1;
inline void setPalette(int p)
{
    paletteNow = p == 1 ? 1 : 0;
    if (paletteNow == 1) {
        accent = juce::Colour(0xff1c7aa3); accentDark = juce::Colour(0xff10506d); frameHi = juce::Colour(0xff2287b3);
        frameLo = juce::Colour(0xff135f80); capHi = juce::Colour(0xff3fb2e0); capLo = juce::Colour(0xff0b3f58);
        led = juce::Colour(0xff40dcff); ledOff = juce::Colour(0xff0b2a35); lcd = juce::Colour(0xff031a23);
        lcdText = juce::Colour(0xff62e6ff); lcdOff = juce::Colour(0xff0b2c38); lcdHi = juce::Colour(0xff05222d); lcdLo = juce::Colour(0xff02121a);
    } else {
        accent = juce::Colour(0xffe46a1c); accentDark = juce::Colour(0xffa9480c); frameHi = juce::Colour(0xffee7a24);
        frameLo = juce::Colour(0xffc45812); capHi = juce::Colour(0xfff59446); capLo = juce::Colour(0xff8a3806);
        led = juce::Colour(0xffffa024); ledOff = juce::Colour(0xff3d2508); lcd = juce::Colour(0xff1c0f03);
        lcdText = juce::Colour(0xffffa82e); lcdOff = juce::Colour(0xff3a2208); lcdHi = juce::Colour(0xff2a1604); lcdLo = juce::Colour(0xff160b02);
    }
}
const juce::Colour grey{0xff2c2e33}, greyHi{0xff3a3d43}, frame{0xffeeeeee}, print{0xfff2f2f2}, bar{0xff141518},
    green{0xff46ff62}, greenOff{0xff12301a};
}

enum class Face { label, title, logo, mono };

/* the editors' fonts and pictures: they live while an editor is open (a SharedResourcePointer in each) and go when
 * the last one closes, on the message thread, never while the host unloads the plugin (that can hang a host) */
struct UiResources {
    UiResources() = default;
    ~UiResources();
};
juce::Font font(Face f, float height);
constexpr float TEXT = 1.45f;           /* the print's size against the first panel (readable on a laptop and a 1080p screen) */

class Look : public juce::LookAndFeel_V4
{
public:
    Look();
    void paletteChanged();   /* (the colours it took from the palette) */
    
    juce::Typeface::Ptr getTypefaceForFont(const juce::Font &) override;
    juce::Font getPopupMenuFont() override { return font(Face::label, 15.0f); }
    void drawPopupMenuBackground(juce::Graphics &, int w, int h) override;
};

void drawPanel(juce::Graphics &, juce::Rectangle<float> r, float sc);   /* sc: the screen's pixels per unit (not scaled yet) */
juce::Rectangle<float> plateArea(juce::Rectangle<float> r);
void drawSection(juce::Graphics &, juce::Rectangle<float> r, const juce::String &title);
void drawSub(juce::Graphics &, juce::Rectangle<float> r, const juce::String &title);   /* a part of a section */
/* a knob: pos 0..1; morph: where the morph takes it (-1: none shown); scale: the printed 0-10 */
void drawKnob(juce::Graphics &, juce::Rectangle<float> r, float pos, bool accentCap, bool scale, float morphTo,
              bool bipolar);
void drawEndless(juce::Graphics &, juce::Rectangle<float> r, float angle);
void drawKey(juce::Graphics &, juce::Rectangle<float> r, bool down, bool grey = false);
void drawLed(juce::Graphics &, juce::Point<float> c, float r, float level, juce::Colour on = juce::Colour());   /* (none given: the palette's LED colour) */
void drawDisplay(juce::Graphics &, juce::Rectangle<float> r, const juce::String &text, int cells);   /* 7 segments */
void drawLcd(juce::Graphics &, juce::Rectangle<float> r);
void drawLabel(juce::Graphics &, const juce::String &, juce::Rectangle<float>, float size = 11.0f,
               juce::Justification j = juce::Justification::centred, juce::Colour c = col::print);
void drawLogo(juce::Graphics &, juce::Rectangle<float> r);
void drawTag(juce::Graphics &, juce::Rectangle<float> r);
void drawScrew(juce::Graphics &, juce::Point<float> c, float r);
void drawWheel(juce::Graphics &, juce::Rectangle<float> r, float pos, bool spring);
} // namespace nq
