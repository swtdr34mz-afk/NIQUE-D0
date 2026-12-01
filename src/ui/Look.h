/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (NIQUE D0) */
/* NIQUE D0's own look, POLAR: a graphite frame round a brushed blue-grey aluminium plate, inset fields with ice-white
 * print and a turquoise mark by each name; machined aluminium knobs with a knurled rim and a dark line (a turquoise
 * collar on FREQ), an amber morph arc and LED; machined keys with turquoise LEDs; ice-blue 7-segment displays; two
 * wheels (pitch with a centre mark). Dust, a few faint smudges on the plate and a lamp's reflection, seen only in places. Drawn as vectors, the background at the screen's own pixel density (sharp up to 8K). Fonts embedded (Fira Sans, Anonymous Pro: SIL OFL, fonts/). */
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

namespace nq
{
namespace col
{
const juce::Colour accent{0xff2fd8cc}, accentDark{0xff178a83}, grey{0xff262d36}, greyHi{0xff36404c}, frame{0xff161a20},
    print{0xffe6eef3}, bar{0xff11151a}, led{0xff3ff3e4}, ledOff{0xff0c2827}, morph{0xffffad33}, morphOff{0xff33230c},
    lcd{0xff03121a}, lcdText{0xff6ff2ff};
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
    juce::Typeface::Ptr getTypefaceForFont(const juce::Font &) override;
    juce::Font getPopupMenuFont() override { return font(Face::label, 15.0f); }
    void drawPopupMenuBackground(juce::Graphics &, int w, int h) override;
};

void drawPanel(juce::Graphics &, juce::Rectangle<float> r, float sc);   /* sc: the screen's pixels per unit (not scaled yet) */
juce::Rectangle<float> plateArea(juce::Rectangle<float> r);
void drawPatina(juce::Graphics &, juce::Rectangle<float> r);   /* dust and smudges, after the fields, under the controls */
void drawSection(juce::Graphics &, juce::Rectangle<float> r, const juce::String &title);
void drawSub(juce::Graphics &, juce::Rectangle<float> r, const juce::String &title);   /* a part of a section */
/* a knob: pos 0..1; morph: where the morph takes it (-1: none shown); scale: the printed 0-10 */
void drawKnob(juce::Graphics &, juce::Rectangle<float> r, float pos, bool accentCap, bool scale, float morphTo,
              bool bipolar, int variant = -1);   /* variant: which of the knobs' small differences (-1: by place) */
void drawEndless(juce::Graphics &, juce::Rectangle<float> r, float angle, int variant = -1);
void drawKey(juce::Graphics &, juce::Rectangle<float> r, bool down, bool grey = false);
void drawLed(juce::Graphics &, juce::Point<float> c, float r, float level, juce::Colour on = col::led);
void drawDisplay(juce::Graphics &, juce::Rectangle<float> r, const juce::String &text, int cells);   /* 7 segments */
void drawLcd(juce::Graphics &, juce::Rectangle<float> r);
void drawLabel(juce::Graphics &, const juce::String &, juce::Rectangle<float>, float size = 11.0f,
               juce::Justification j = juce::Justification::centred, juce::Colour c = col::print);
void drawLogo(juce::Graphics &, juce::Rectangle<float> r);
void drawTag(juce::Graphics &, juce::Rectangle<float> r);
void drawScrew(juce::Graphics &, juce::Point<float> c, float r);
void drawWheel(juce::Graphics &, juce::Rectangle<float> r, float pos, bool spring);
} // namespace nq
