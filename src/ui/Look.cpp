/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (NIQUE D0) */
#include "Look.h"
#include "BinaryData.h"
#include <map>

namespace nq
{
using namespace juce;

/* the fonts and the tag: made when first drawn, freed when the last editor closes (UiResources). Never function
 * statics: those are freed while the host unloads the plugin, under Windows' loader lock, where freeing fonts and
 * images can hang the host (FL Studio froze on closing). */
namespace
{
struct Store {
    Typeface::Ptr t[4];
    Image tag;
    std::map<int64, Image> knobs;   /* the rendered knobs, by size, kind and variant */
};
Store *store = nullptr;
Store &get()
{
    if (store == nullptr) {
        store = new Store();
        store->t[0] = Typeface::createSystemTypefaceFor(BinaryData::FiraSansSemiBold_ttf, BinaryData::FiraSansSemiBold_ttfSize);
        store->t[1] = Typeface::createSystemTypefaceFor(BinaryData::FiraSansBold_ttf, BinaryData::FiraSansBold_ttfSize);
        store->t[2] = Typeface::createSystemTypefaceFor(BinaryData::FiraSansExtraBold_ttf, BinaryData::FiraSansExtraBold_ttfSize);
        store->t[3] = Typeface::createSystemTypefaceFor(BinaryData::AnonymousProBold_ttf, BinaryData::AnonymousProBold_ttfSize);
        store->tag = ImageFileFormat::loadFrom(BinaryData::swtdr34mztag_png, BinaryData::swtdr34mztag_pngSize);
    }
    return *store;
}
} // namespace

UiResources::~UiResources()
{
    delete store;
    store = nullptr;
    Typeface::clearTypefaceCache();
}

Font font(Face f, float height) { return Font(FontOptions(get().t[(int)f]).withHeight(height)); }

Look::Look()
{
    setColour(ResizableWindow::backgroundColourId, col::grey);
    setColour(PopupMenu::backgroundColourId, Colour(0xff1b2129));
    setColour(PopupMenu::textColourId, col::print);
    setColour(PopupMenu::highlightedBackgroundColourId, col::accentDark);
    setColour(PopupMenu::highlightedTextColourId, Colours::white);
    setColour(PopupMenu::headerTextColourId, Colour(0xff9aa8b4));
    setColour(TextEditor::backgroundColourId, col::lcd);
    setColour(TextEditor::textColourId, col::lcdText);
    setColour(TextEditor::outlineColourId, Colour(0xff4a5663));
    setColour(AlertWindow::backgroundColourId, Colour(0xff1b2129));
    setColour(AlertWindow::textColourId, col::print);
    setColour(TextButton::buttonColourId, col::greyHi);
    setColour(TextButton::textColourOffId, col::print);
}

Typeface::Ptr Look::getTypefaceForFont(const Font &) { return get().t[0]; }

void Look::drawPopupMenuBackground(Graphics &g, int w, int h)
{
    g.fillAll(findColour(PopupMenu::backgroundColourId));
    g.setColour(Colour(0xff4a5663));
    g.drawRect(0, 0, w, h, 1);
}

/* ------------------------------------------------------------------------------------------- the panel --- */
static constexpr float LIGHT = -2.36f;   /* the light: from the top left (radians, 0 up, clockwise) */

/* a grain at the screen's own pixels: n x n, tiling, speckles of light and dark (powder coat, enamel) */
static Image grain(int n, float amount, uint32 seed)
{
    Image img(Image::ARGB, n, n, true);
    Image::BitmapData bd(img, Image::BitmapData::writeOnly);
    Random rnd((int64)seed);
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++) {
            float v = rnd.nextFloat() * 2.0f - 1.0f;
            v = v * std::fabs(v);        /* mostly faint, now and then a fleck */
            uint8 a = (uint8)jlimit(0, 255, (int)(std::fabs(v) * amount * 255.0f));
            bd.setPixelColour(x, y, (v > 0.0f ? Colours::white : Colours::black).withAlpha(a));
        }
    return img;
}

/* brushed metal at the screen's own pixels: n x n, tiling, long streaks along x (each row its own shade, a slow
 * noise along it) */
static Image brushed(int n, float amount, uint32 seed)
{
    Image img(Image::ARGB, n, n, true);
    Image::BitmapData bd(img, Image::BitmapData::writeOnly);
    Random rnd((int64)seed);
    std::vector<float> row((size_t)n), sm((size_t)n);
    const int W = 28;
    for (int y = 0; y < n; y++) {
        float base = rnd.nextFloat() * 2.0f - 1.0f;
        for (auto &v : row)
            v = rnd.nextFloat() * 2.0f - 1.0f;
        float acc = 0.0f;                /* (a running mean, wrapping round, so the tile joins) */
        for (int k = -W; k < W; k++)
            acc += row[(size_t)((k + n) % n)];
        for (int x = 0; x < n; x++) {
            sm[(size_t)x] = acc / (float)(2 * W);
            acc += row[(size_t)((x + W) % n)] - row[(size_t)((x - W + n) % n)];
        }
        for (int x = 0; x < n; x++) {
            float v = base * 0.55f + sm[(size_t)x] * 2.2f + (rnd.nextFloat() - 0.5f) * 0.25f;
            uint8 a = (uint8)jlimit(0, 255, (int)(std::fabs(v) * amount * 255.0f));
            bd.setPixelColour(x, y, (v > 0.0f ? Colours::white : Colours::black).withAlpha(a));
        }
    }
    return img;
}

/* the plate inside the graphite frame */
Rectangle<float> plateArea(Rectangle<float> r) { return {r.getX() + 7.0f, r.getY() + 6.0f, r.getWidth() - 14.0f, r.getHeight() - 48.0f}; }

void drawPanel(Graphics &g, Rectangle<float> r, float sc)
{
    {
        Graphics::ScopedSaveState s(g);
        g.addTransform(AffineTransform::scale(sc));
        /* the frame: dark graphite, anodised */
        g.setGradientFill(ColourGradient(Colour(0xff1f252d), r.getX(), r.getY(), Colour(0xff0f1318), r.getX(), r.getBottom(), false));
        g.fillRect(r);
        auto p = plateArea(r);
        /* the plate: brushed aluminium, blue-grey anodised, the light from the top left */
        g.setColour(Colours::black.withAlpha(0.6f));
        g.fillRoundedRectangle(p.expanded(1.5f), 5.0f);
        g.setGradientFill(ColourGradient(Colour(0xff435160), p.getX(), p.getY(), Colour(0xff2a333e), p.getRight() * 0.7f, p.getBottom(), false));
        g.fillRoundedRectangle(p, 4.5f);
    }
    /* the brushing at the screen's own pixels (made here, not kept in statics: an image freed while the host
       unloads the plugin can hang it) */
    const Image fr = brushed(256, 0.05f, 11), pl = brushed(512, 0.075f, 23);
    {
        Graphics::ScopedSaveState s(g);
        RectangleList<int> outside((r * sc).toNearestInt());
        outside.subtract((plateArea(r) * sc).toNearestInt());
        g.reduceClipRegion(outside);
        g.setTiledImageFill(fr, 0, 0, 1.0f);
        g.fillAll();
    }
    {
        Graphics::ScopedSaveState s(g);
        g.reduceClipRegion((plateArea(r) * sc).toNearestInt());
        g.setTiledImageFill(pl, 0, 0, 1.0f);
        g.fillAll();
    }
    Graphics::ScopedSaveState s(g);
    g.addTransform(AffineTransform::scale(sc));
    auto p = plateArea(r);
    {
        /* a lamp above the top left: its reflection a soft pool and a faint band across the plate, seen only where
           the plate is bare */
        Graphics::ScopedSaveState c(g);
        g.reduceClipRegion(p.toNearestInt());
        g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.13f), p.getX() + p.getWidth() * 0.24f, p.getY() - p.getHeight() * 0.25f,
                                         Colours::transparentWhite, p.getX() + p.getWidth() * 0.24f + p.getWidth() * 0.30f, p.getY(), true));
        g.fillRect(p);
        Path band;
        const float bx = p.getX() + p.getWidth() * 0.58f;
        band.startNewSubPath(bx, p.getY());
        band.lineTo(bx + 150.0f, p.getY());
        band.lineTo(bx + 150.0f - p.getHeight() * 0.55f, p.getBottom());
        band.lineTo(bx - p.getHeight() * 0.55f, p.getBottom());
        band.closeSubPath();
        g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.06f), bx + 20.0f, p.getY(), Colours::transparentWhite,
                                         bx - p.getHeight() * 0.3f, p.getBottom(), false));
        g.fillPath(band);
    }
    g.setColour(Colours::white.withAlpha(0.10f));
    g.drawRoundedRectangle(p.reduced(0.5f), 4.5f, 1.0f);
    g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.08f), r.getX(), r.getY(), Colours::transparentWhite, r.getX(),
                                     r.getY() + 6.0f, false));
    g.fillRect(r.withHeight(6.0f));
    g.setColour(Colours::black.withAlpha(0.6f));
    g.drawRect(r, 1.5f);
}

/* the wear, after the fields and the print, under the controls: dust, a few faint finger smudges, a hair or two */
void drawPatina(Graphics &g, Rectangle<float> r)
{
    auto p = plateArea(r);
    Graphics::ScopedSaveState s(g);
    g.reduceClipRegion(r.toNearestInt());
    Random rnd(4711);
    for (int k = 0; k < 6; k++) {        /* the smudges: soft, a little oily, a few streaks in each */
        float w = 60.0f + rnd.nextFloat() * 90.0f, h = w * (0.35f + rnd.nextFloat() * 0.3f);
        Point<float> c(p.getX() + rnd.nextFloat() * p.getWidth(), p.getY() + 20.0f + rnd.nextFloat() * (p.getHeight() - 40.0f));
        float rot = rnd.nextFloat() * 3.0f;
        g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.035f), c.x, c.y, Colours::transparentWhite, c.x + w * 0.5f, c.y, true));
        Path e;
        e.addEllipse(-w * 0.5f, -h * 0.5f, w, h);
        g.fillPath(e, AffineTransform::rotation(rot).translated(c));
        for (int q = 0; q < 5; q++) {
            Path st;
            float o = (rnd.nextFloat() - 0.5f) * h * 0.7f;
            st.startNewSubPath(-w * 0.35f, o);
            st.quadraticTo(0.0f, o + (rnd.nextFloat() - 0.5f) * 8.0f, w * 0.35f, o + (rnd.nextFloat() - 0.5f) * 6.0f);
            g.setColour(Colours::white.withAlpha(0.008f + rnd.nextFloat() * 0.012f));
            g.strokePath(st, PathStrokeType(2.5f + rnd.nextFloat() * 3.0f), AffineTransform::rotation(rot).translated(c));
        }
    }
    for (int k = 0; k < 320; k++) {      /* the dust: mostly fine and pale, now and then a larger fleck */
        Point<float> c(r.getX() + rnd.nextFloat() * r.getWidth(), r.getY() + rnd.nextFloat() * r.getHeight());
        float d = 0.5f + std::pow(rnd.nextFloat(), 4.0f) * 2.2f;
        bool dark = rnd.nextFloat() < 0.18f;
        g.setColour((dark ? Colour(0xff050608) : Colour(0xffdfe6ea)).withAlpha(0.12f + rnd.nextFloat() * 0.3f));
        g.fillEllipse(Rectangle<float>(d, d * (0.7f + rnd.nextFloat() * 0.6f)).withCentre(c));
    }
    for (int k = 0; k < 2; k++) {        /* a hair or a fibre */
        Point<float> a(p.getX() + rnd.nextFloat() * p.getWidth(), p.getY() + rnd.nextFloat() * p.getHeight());
        Path h;
        h.startNewSubPath(a);
        h.cubicTo(a.translated(8.0f, -6.0f), a.translated(16.0f, 9.0f), a.translated(24.0f + rnd.nextFloat() * 10.0f, 3.0f));
        g.setColour(Colour(0xffd8dde2).withAlpha(0.22f));
        g.strokePath(h, PathStrokeType(0.5f));
    }
}

void drawSection(Graphics &g, Rectangle<float> r, const String &title)
{
    /* a field milled a little into the plate: darker, its brushing still showing, a shadow under its top edge, a
       hairline round it */
    g.setColour(Colour(0xff0c1116).withAlpha(0.40f));
    g.fillRoundedRectangle(r, 4.0f);
    {
        Graphics::ScopedSaveState s(g);
        Path clip;
        clip.addRoundedRectangle(r, 4.0f);
        g.reduceClipRegion(clip);
        g.setGradientFill(ColourGradient(Colours::black.withAlpha(0.35f), r.getX(), r.getY(), Colours::transparentBlack, r.getX(),
                                         r.getY() + 7.0f, false));
        g.fillRect(r.withHeight(7.0f));
        g.setGradientFill(ColourGradient(Colours::black.withAlpha(0.20f), r.getX(), r.getY(), Colours::transparentBlack, r.getX() + 6.0f,
                                         r.getY(), false));
        g.fillRect(r.withWidth(6.0f));
    }
    g.setColour(Colours::white.withAlpha(0.09f));
    g.drawLine(r.getX() + 4.0f, r.getBottom() - 0.5f, r.getRight() - 4.0f, r.getBottom() - 0.5f, 1.0f);
    g.setColour(col::print.withAlpha(0.13f));
    g.drawRoundedRectangle(r.reduced(0.5f), 4.0f, 0.8f);
    if (title.isNotEmpty()) {            /* the name, top left, a turquoise mark before it */
        auto f = font(Face::logo, 17.0f).withExtraKerningFactor(0.05f);
        auto t = Rectangle<float>(r.getX() + 10.0f, r.getY() - 1.0f, GlyphArrangement::getStringWidth(f, title) + 20.0f, 22.0f);
        g.setColour(col::accent);
        g.fillRoundedRectangle(Rectangle<float>(t.getX() + 3.0f, t.getCentreY() - 6.0f, 3.0f, 12.0f), 1.0f);
        g.setColour(Colours::black.withAlpha(0.35f));
        g.setFont(f);
        g.drawText(title, t.withTrimmedLeft(10.0f).translated(0.0f, 1.5f), Justification::centredLeft, false);
        g.setColour(col::print);
        g.drawText(title, t.withTrimmedLeft(10.0f).translated(0.0f, 0.5f), Justification::centredLeft, false);
    }
}

void drawSub(Graphics &g, Rectangle<float> r, const String &title)
{
    auto f = font(Face::title, 13.5f);
    auto t = Rectangle<float>(GlyphArrangement::getStringWidth(f, title) + 12.0f, 16.0f).withCentre({r.getCentreX(), r.getY()});
    {
        Graphics::ScopedSaveState s(g);
        if (title.isNotEmpty())
            g.excludeClipRegion(t.toNearestInt());
        g.setColour(col::print.withAlpha(0.38f));
        g.drawRoundedRectangle(r, 3.0f, 1.0f);
    }
    if (title.isNotEmpty()) {
        g.setColour(col::print.withAlpha(0.9f));
        g.setFont(f);
        g.drawText(title, t, Justification::centred, false);
    }
}

/* ------------------------------------------------------------------------------------------- the knobs --- */
static constexpr float A0 = MathConstants<float>::pi * 0.75f, ASPAN = MathConstants<float>::pi * 1.5f;   /* 7 to 5 o'clock */

/* ------------------------------------------------------------- a knob, rendered pixel by pixel under a lamp --- */
/* body radius R (pixels). From the outside in: a soft drop shadow and a contact shadow; the skirt, a low cone,
 * anodised (black, or turquoise on FREQ); a knurled crown, its ridges catching the lamp; a polished chamfer; the
 * top, turned on a lathe: rings of tool marks and the bright streak such a face throws towards a lamp.
 * variant: each knob a little its own (the shade of the metal, where the lamp sits, its tool marks). */
static Image renderKnob(int R, bool accent, int variant)
{
    const int pad = (int)std::ceil((float)R * 0.32f) + 2, n = 2 * (R + pad);
    Image img(Image::ARGB, n, n, true);
    Image::BitmapData bd(img, Image::BitmapData::writeOnly);
    Random rnd((int64)(variant * 977 + 13));
    const float tone = (rnd.nextFloat() - 0.5f) * 0.10f, rot = (rnd.nextFloat() - 0.5f) * 0.35f;
    /* the lamp: high, to the top left (screen y down); the eye straight above */
    float lx = -0.50f, ly = -0.62f, lz = 0.61f;
    { float c = std::cos(rot), s = std::sin(rot); float x = lx * c - ly * s, y = lx * s + ly * c; lx = x; ly = y; }
    float hx = lx, hy = ly, hz = lz + 1.0f;
    { float l = std::sqrt(hx * hx + hy * hy + hz * hz); hx /= l; hy /= l; hz /= l; }
    /* the tool marks: a shade per ring */
    const int rings = jmax(8, (int)((float)R * 0.70f / 0.6f));
    std::vector<float> ring((size_t)rings + 1);
    for (auto &v : ring)
        v = (rnd.nextFloat() - 0.5f);
    for (int k = 1; k < rings; k++)      /* (a little smoothed: marks, not noise) */
        ring[(size_t)k] = ring[(size_t)k] * 0.6f + ring[(size_t)k - 1] * 0.4f;
    const int ridges = jmax(28, (int)((float)R * 1.7f));
    const float rTop = 0.66f, rCh = 0.70f, rKn = 0.86f;
    const float c0 = (float)n * 0.5f;
    auto smooth = [](float e0, float e1, float x) { x = jlimit(0.0f, 1.0f, (x - e0) / (e1 - e0)); return x * x * (3.0f - 2.0f * x); };
    for (int py = 0; py < n; py++)
        for (int px = 0; px < n; px++) {
            float accR = 0, accG = 0, accB = 0, accA = 0;
            for (int sy = 0; sy < 2; sy++)
                for (int sx = 0; sx < 2; sx++) {
                    const float x = ((float)px + 0.25f + 0.5f * (float)sx - c0) / (float)R;
                    const float y = ((float)py + 0.25f + 0.5f * (float)sy - c0) / (float)R;
                    const float r = std::sqrt(x * x + y * y);
                    const float th = std::atan2(y, x);
                    float cr, cg, cb, a;
                    if (r > 1.0f) {      /* outside: the shadows */
                        float dx = x - 0.07f, dy = y - 0.13f;
                        float drop = 1.0f - smooth(0.92f, 1.30f, std::sqrt(dx * dx + dy * dy));
                        float contact = 1.0f - smooth(1.0f, 1.07f, r);
                        a = jmax(drop * 0.50f, contact * 0.70f);
                        cr = cg = cb = 0.0f;
                    } else {
                        float nx, ny, nz;  /* the surface's normal here */
                        float ar, ag, ab, spec, gloss;
                        const float ux = r > 1e-4f ? x / r : 0.0f, uy = r > 1e-4f ? y / r : 0.0f;
                        if (r > rKn) {   /* the skirt: a low cone, satin anodised */
                            const float tilt = 0.42f;
                            nx = ux * tilt; ny = uy * tilt; nz = 1.0f;
                            if (accent) { ar = 0.10f; ag = 0.62f; ab = 0.58f; }
                            else { ar = 0.055f; ag = 0.060f; ab = 0.070f; }
                            spec = 0.22f; gloss = 18.0f;
                        } else if (r > rCh) {   /* the knurled crown: steep, ridged */
                            const float ph = th * (float)ridges;
                            const float saw = std::sin(ph);
                            const float tilt = 0.95f;
                            const float tx = -uy, ty = ux;   /* (along the rim) */
                            nx = ux * tilt + tx * saw * 0.75f; ny = uy * tilt + ty * saw * 0.75f; nz = 1.0f;
                            const float groove = 0.55f + 0.45f * std::fabs(std::cos(ph * 0.5f));
                            ar = 0.60f * groove; ag = 0.62f * groove; ab = 0.66f * groove;
                            spec = 0.95f; gloss = 46.0f;
                            const float edge = smooth(rKn - 0.012f, rKn, r);   /* (a dark seam to the skirt) */
                            ar *= 1.0f - edge * 0.7f; ag *= 1.0f - edge * 0.7f; ab *= 1.0f - edge * 0.7f;
                        } else if (r > rTop) {   /* the chamfer: polished */
                            const float tilt = 0.85f;
                            nx = ux * tilt; ny = uy * tilt; nz = 1.0f;
                            ar = 0.66f; ag = 0.69f; ab = 0.73f;
                            spec = 1.3f; gloss = 70.0f;
                        } else {         /* the top: flat, turned */
                            nx = ny = 0.0f; nz = 1.0f;
                            float m = ring[(size_t)jlimit(0, rings, (int)(r / rTop * (float)rings))];
                            ar = 0.56f + m * 0.07f; ag = 0.585f + m * 0.07f; ab = 0.62f + m * 0.07f;
                            spec = 0.0f; gloss = 0.0f;
                        }
                        const float nl = std::sqrt(nx * nx + ny * ny + nz * nz);
                        nx /= nl; ny /= nl; nz /= nl;
                        const float dif = jmax(0.0f, nx * lx + ny * ly + nz * lz);
                        float sp;
                        if (r <= rTop) {   /* the lathe's marks run round: the light streaks across them, towards the lamp */
                            const float tx = r > 1e-4f ? -uy : 1.0f, ty = r > 1e-4f ? ux : 0.0f;
                            const float th2 = tx * hx + ty * hy;
                            const float s1 = std::sqrt(jmax(0.0f, 1.0f - th2 * th2));
                            float m = ring[(size_t)jlimit(0, rings, (int)(r / rTop * (float)rings))];
                            sp = (std::pow(s1, 90.0f) * 0.55f + std::pow(s1, 10.0f) * 0.20f) * (1.0f + m * 0.8f);
                            sp *= 0.35f + 0.65f * smooth(0.0f, 0.25f, r);   /* (the very middle: the lathe's centre) */
                        } else {
                            const float nh = jmax(0.0f, nx * hx + ny * hy + nz * hz);
                            sp = spec * std::pow(nh, gloss);
                        }
                        const float amb = 0.30f, k = (1.0f + tone);
                        cr = (ar * (amb + 0.85f * dif) * k + sp);
                        cg = (ag * (amb + 0.85f * dif) * k + sp);
                        cb = (ab * (amb + 0.85f * dif) * k + sp * 1.03f);
                        /* (the rim of each part a hair darker: where two surfaces meet) */
                        for (float e : {rTop, rCh}) {
                            float d = std::fabs(r - e) * (float)R;
                            if (d < 0.8f) { float f = 0.75f + 0.25f * d / 0.8f; cr *= f; cg *= f; cb *= f; }
                        }
                        a = 1.0f - smooth(1.0f - 1.2f / (float)R, 1.0f, r);   /* (its edge, smooth) */
                        if (a < 1.0f) {   /* where the knob thins out, the shadow under it shows */
                            float sh = 0.70f * (1.0f - a);
                            cr *= a; cg *= a; cb *= a;
                            a = a + sh;
                            if (a > 0.0f) { cr /= a; cg /= a; cb /= a; }
                        }
                    }
                    /* (premultiplied for the sum) */
                    accR += jlimit(0.0f, 1.0f, cr) * a; accG += jlimit(0.0f, 1.0f, cg) * a; accB += jlimit(0.0f, 1.0f, cb) * a; accA += a;
                }
            if (accA <= 0.0f)
                continue;
            const float A = accA * 0.25f;
            auto to8 = [](float v) { return (uint8)jlimit(0, 255, (int)(std::pow(jlimit(0.0f, 1.0f, v), 1.0f / 1.25f) * 255.0f + 0.5f)); };
            bd.setPixelColour(px, py, Colour(to8(accR / accA), to8(accG / accA), to8(accB / accA), (uint8)jlimit(0, 255, (int)(A * 255.0f + 0.5f))));
        }
    return img;
}

/* the knob's picture for this size on this screen (rendered once, kept while an editor is open) */
static void paintKnobBody(Graphics &g, Point<float> c, float body, bool accent, int variant)
{
    const float phys = jlimit(1.0f, 8.0f, (float)g.getInternalContext().getPhysicalPixelScaleFactor());
    const int R = jlimit(6, 700, (int)std::round(body * phys));
    auto &cache = get().knobs;
    const int64 key = ((int64)R << 8) | ((int64)accent << 4) | (int64)variant;
    auto it = cache.find(key);
    if (it == cache.end()) {
        if (cache.size() > 96)
            cache.clear();
        it = cache.emplace(key, renderKnob(R, accent, variant)).first;
    }
    const Image &img = it->second;
    const float sz = (float)img.getWidth() * body / (float)R;
    Graphics::ScopedSaveState s(g);
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    g.drawImage(img, Rectangle<float>(sz, sz).withCentre(c), RectanglePlacement::stretchToFit);
}

/* the knob: machined aluminium, low; a knurled rim, a brushed top (its rings turned on the lathe), a dark engraved
 * line; FREQ wears a turquoise anodised collar. No two quite alike: each its own shade, its own turning marks, the
 * lamp caught a little differently. */
void drawKnob(Graphics &g, Rectangle<float> r, float pos, bool accentCap, bool scale, float morphTo, bool bipolar, int variant)
{
    const float d = jmin(r.getWidth(), r.getHeight());
    auto c = r.getCentre();
    const float rad = d * 0.5f;
    const bool numbers = scale && d > 66.0f;
    const float body = scale ? (numbers ? rad - 20.0f : rad - 9.0f) : rad * 0.9f;
    const float PI_ = MathConstants<float>::pi;
    Random rnd((int64)(std::floor(c.x * 7.0f) * 7919.0f + std::floor(c.y * 13.0f) + d));   /* (its own, every time the same) */
    const float tone = (rnd.nextFloat() - 0.5f) * 0.08f, glint = (rnd.nextFloat() - 0.5f) * 0.5f;
    if (scale) {                         /* the printed scale: 0 .. 10, a figure at each step on the larger ones */
        g.setColour(col::print.withAlpha(0.92f));
        float fs = jlimit(10.0f, 13.0f, body * 0.42f);
        g.setFont(font(Face::title, fs));
        for (int k = 0; k <= 10; k++) {
            float a = -A0 + ASPAN * (float)k / 10.0f;
            if (numbers) {
                auto p = c.getPointOnCircumference(body + 11.0f, a);
                g.drawText(String(k), Rectangle<float>(18.0f, 13.0f).withCentre(p), Justification::centred, false);
            } else {
                auto p1 = c.getPointOnCircumference(body + 3.0f, a), p2 = c.getPointOnCircumference(body + (k % 5 == 0 ? 7.5f : 5.5f), a);
                g.drawLine({p1, p2}, k % 5 == 0 ? 1.5f : 1.0f);
            }
        }
    }
    if (morphTo >= 0.0f) {               /* the morph's reach: an amber arc */
        float a1 = -A0 + ASPAN * pos, a2 = -A0 + ASPAN * morphTo;
        Path arc;
        arc.addCentredArc(c.x, c.y, body + 3.5f, body + 3.5f, 0.0f, jmin(a1, a2), jmax(a1, a2), true);
        g.setColour(col::morph.withAlpha(0.3f));
        g.strokePath(arc, PathStrokeType(6.0f, PathStrokeType::curved, PathStrokeType::rounded));
        g.setColour(col::morph);
        g.strokePath(arc, PathStrokeType(2.4f, PathStrokeType::curved, PathStrokeType::rounded));
        g.fillEllipse(Rectangle<float>(5.5f, 5.5f).withCentre(c.getPointOnCircumference(body + 3.5f, a2)));
    }
    (void)bipolar;
    paintKnobBody(g, c, body, accentCap, variant >= 0 ? variant % 6 : rnd.nextInt(6));
    const float rk = body * 0.86f, rt = body * 0.66f;
    (void)PI_; (void)tone; (void)glint;
    if (pos < 0.0f)                      /* (an endless knob: no line) */
        return;
    /* the line: engraved, dark, from near the middle over the rim; its far wall catches the light */
    float a = -A0 + ASPAN * jlimit(0.0f, 1.0f, pos);
    auto p1 = c.getPointOnCircumference(rt * 0.22f, a), p2 = c.getPointOnCircumference(rt * 0.97f, a);
    float lw = jmax(1.8f, body * 0.085f);
    g.setColour(Colours::white.withAlpha(0.55f));   /* (the groove's far wall, lit) */
    g.drawLine(Line<float>(p1.translated(0.45f, 0.65f), p2.translated(0.45f, 0.65f)), lw * 0.8f);
    g.setColour(Colour(0xff0a0c0f).withAlpha(0.92f));
    g.drawLine({p1, p2}, lw);
    g.setColour(Colours::black.withAlpha(0.35f));   /* (its near wall, in shade) */
    g.drawLine(Line<float>(p1.translated(-0.4f, -0.5f), p2.translated(-0.4f, -0.5f)), lw * 0.5f);
    (void)rk;
}

void drawEndless(Graphics &g, Rectangle<float> r, float angle, int variant)
{
    /* an endless knob: as the others, no line, a dimple */
    auto c = r.getCentre();
    const float body = jmin(r.getWidth(), r.getHeight()) * 0.46f;
    drawKnob(g, Rectangle<float>(body * 2.0f / 0.9f, body * 2.0f / 0.9f).withCentre(c), -1.0f, false, false, -1.0f, false, variant);
    auto dc = c.getPointOnCircumference(body * 0.38f, angle);
    g.setColour(Colour(0xff3c434c));
    g.fillEllipse(Rectangle<float>(5.0f, 5.0f).withCentre(dc));
    g.setColour(Colours::white.withAlpha(0.5f));
    g.drawEllipse(Rectangle<float>(5.0f, 5.0f).withCentre(dc).translated(0.3f, 0.5f), 0.6f);
}

/* a machined key: light satin aluminium (the program's and the tools') or dark graphite (the selectors' and
 * switches'); flat, a chamfered edge that catches the light */
void drawKey(Graphics &g, Rectangle<float> r, bool down, bool grey)
{
    auto k = r.translated(0.0f, down ? 1.0f : 0.0f);
    const float rr = jmin(3.0f, k.getHeight() * 0.18f);
    g.setColour(Colours::black.withAlpha(0.6f));   /* the well round it, the shadow */
    g.fillRoundedRectangle(r.expanded(1.6f).translated(0.0f, 0.8f), rr + 1.5f);
    if (!down) {
        g.setColour(Colours::black.withAlpha(0.3f));
        g.fillRoundedRectangle(r.translated(1.0f, 2.5f), rr);
    }
    Colour hi = grey ? Colour(0xffd2d8de) : Colour(0xff3d4651), lo = grey ? Colour(0xff8c959f) : Colour(0xff161a1f);
    if (down) {
        hi = hi.darker(0.22f);
        lo = lo.darker(0.22f);
    }
    g.setGradientFill(ColourGradient(hi, k.getX(), k.getY(), lo, k.getX(), k.getBottom(), false));
    g.fillRoundedRectangle(k, rr);
    auto face = k.reduced(2.0f, 2.0f);  /* the flat face, brushed across */
    g.setGradientFill(ColourGradient(hi.interpolatedWith(lo, 0.25f), face.getX(), face.getY(), hi.interpolatedWith(lo, 0.55f),
                                     face.getRight(), face.getBottom(), false));
    g.fillRoundedRectangle(face, jmax(1.0f, rr - 1.0f));
    Random rnd((int64)(k.getX() * 31.0f + k.getY()));
    for (float y = face.getY() + 1.0f; y < face.getBottom() - 1.0f; y += 1.3f) {
        g.setColour((rnd.nextBool() ? Colours::white : Colours::black).withAlpha(grey ? 0.05f : 0.04f));
        g.drawHorizontalLine((int)y, face.getX() + 1.0f, face.getRight() - 1.0f);
    }
    g.setColour(Colours::white.withAlpha(grey ? 0.55f : 0.16f));   /* the chamfer's lit top edge */
    g.drawLine(k.getX() + rr, k.getY() + 0.6f, k.getRight() - rr, k.getY() + 0.6f, 1.0f);
    g.setColour(Colours::black.withAlpha(0.55f));
    g.drawRoundedRectangle(k, rr, 0.8f);
}

void drawLed(Graphics &g, Point<float> c, float r, float level, Colour on)
{
    level = jlimit(0.0f, 1.0f, level);
    Colour off = on == col::morph ? col::morphOff : col::ledOff;
    if (level > 0.02f) {
        g.setColour(on.withAlpha(0.28f * level));
        g.fillEllipse(Rectangle<float>(r * 4.4f, r * 4.4f).withCentre(c));
    }
    g.setColour(off.interpolatedWith(on, level));
    g.fillEllipse(Rectangle<float>(r * 2.0f, r * 2.0f).withCentre(c));
    g.setColour(Colours::white.withAlpha(0.25f + 0.45f * level));
    g.fillEllipse(Rectangle<float>(r * 0.8f, r * 0.8f).withCentre(c.translated(-r * 0.3f, -r * 0.3f)));
    g.setColour(Colours::black.withAlpha(0.5f));
    g.drawEllipse(Rectangle<float>(r * 2.0f, r * 2.0f).withCentre(c), 0.8f);
}

/* the 7-segment LED display: a segment's bits a b c d e f g, a decimal point after any figure */
static int segBits(juce_wchar ch)
{
    switch (CharacterFunctions::toUpperCase(ch)) {
    case '0': case 'O': case 'D': return 0x3f;
    case '1': case 'I': return 0x06;
    case '2': case 'Z': return 0x5b;
    case '3': return 0x4f;
    case '4': return 0x66;
    case '5': case 'S': return 0x6d;
    case '6': case 'G': return 0x7d;
    case '7': return 0x07;
    case '8': case 'B': return 0x7f;
    case '9': return 0x6f;
    case 'A': return 0x77;
    case 'C': return 0x39;
    case 'E': return 0x79;
    case 'F': return 0x71;
    case 'H': case 'K': case 'X': return 0x76;
    case 'J': return 0x1e;
    case 'L': return 0x38;
    case 'M': case 'N': return 0x37;
    case 'P': return 0x73;
    case 'Q': return 0x67;
    case 'R': return 0x50;
    case 'T': return 0x78;
    case 'U': case 'V': case 'W': return 0x3e;
    case 'Y': return 0x6e;
    case '-': return 0x40;
    case '_': return 0x08;
    default: return 0;
    }
}
/* lower case where a 7-segment display shows it so (b, d, n, o, r, t, u, h, c, q) */
static int segLower(juce_wchar ch)
{
    switch (ch) {
    case 'b': return 0x7c;
    case 'c': return 0x58;
    case 'd': return 0x5e;
    case 'h': return 0x74;
    case 'n': return 0x54;
    case 'o': return 0x5c;
    case 'q': return 0x67;
    case 'r': return 0x50;
    case 't': return 0x78;
    case 'u': return 0x1c;
    case 'i': return 0x04;
    default: return segBits(ch);
    }
}

static void drawDigit(Graphics &g, Rectangle<float> c, int bits, bool dp, Colour on, Colour off)
{
    const float w = c.getWidth(), h = c.getHeight(), t = jmax(1.6f, w * 0.17f), sl = 0.10f;   /* thickness, slant */
    auto P = [&](float x, float y) { return Point<float>(c.getX() + x + (h - y) * sl, c.getY() + y); };
    auto hseg = [&](float y) {
        Path p;
        float x0 = t * 0.55f, x1 = w - t * 0.55f;
        p.startNewSubPath(P(x0, y));
        p.lineTo(P(x0 + t * 0.5f, y - t * 0.5f));
        p.lineTo(P(x1 - t * 0.5f, y - t * 0.5f));
        p.lineTo(P(x1, y));
        p.lineTo(P(x1 - t * 0.5f, y + t * 0.5f));
        p.lineTo(P(x0 + t * 0.5f, y + t * 0.5f));
        p.closeSubPath();
        return p;
    };
    auto vseg = [&](float x, float y0, float y1) {
        Path p;
        y0 += t * 0.55f;
        y1 -= t * 0.55f;
        p.startNewSubPath(P(x, y0));
        p.lineTo(P(x + t * 0.5f, y0 + t * 0.5f));
        p.lineTo(P(x + t * 0.5f, y1 - t * 0.5f));
        p.lineTo(P(x, y1));
        p.lineTo(P(x - t * 0.5f, y1 - t * 0.5f));
        p.lineTo(P(x - t * 0.5f, y0 + t * 0.5f));
        p.closeSubPath();
        return p;
    };
    const float m = h * 0.5f, top = t * 0.5f, bot = h - t * 0.5f, l = t * 0.5f, rgt = w - t * 0.5f;
    Path s[7] = {hseg(top), vseg(rgt, top, m), vseg(rgt, m, bot), hseg(bot), vseg(l, m, bot), vseg(l, top, m), hseg(m)};
    for (int k = 0; k < 7; k++) {
        bool lit = (bits >> k) & 1;
        if (lit) {                       /* the glow, then the segment */
            g.setColour(on.withAlpha(0.22f));
            g.strokePath(s[k], PathStrokeType(t * 0.9f, PathStrokeType::curved, PathStrokeType::rounded));
        }
        g.setColour(lit ? on : off);
        g.fillPath(s[k]);
    }
    auto dpc = P(w + t * 0.55f, h - t * 0.4f);
    g.setColour(dp ? on : off);
    g.fillEllipse(Rectangle<float>(t * 1.05f, t * 1.05f).withCentre(dpc));
}

void drawDisplay(Graphics &g, Rectangle<float> r, const String &text, int cells)
{
    g.setColour(Colour(0xff05080b));     /* the bezel and the dark blue glass */
    g.fillRoundedRectangle(r.expanded(2.5f), 3.5f);
    g.setGradientFill(ColourGradient(Colour(0xff072029), r.getX(), r.getY(), Colour(0xff030f15), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle(r, 2.0f);
    /* the figures and their points */
    std::vector<std::pair<int, bool>> figs;
    for (int i = 0; i < text.length(); i++) {
        juce_wchar ch = text[i];
        if ((ch == '.' || ch == ',') && !figs.empty())
            figs.back().second = true;
        else if (ch == ' ')
            figs.push_back({0, false});
        else
            figs.push_back({segLower(ch), false});
    }
    cells = jmax(cells, (int)figs.size());
    const float ch = r.getHeight() * 0.68f, cw = ch * 0.52f, gap = cw * 0.42f;
    const float total = (float)cells * cw + (float)(cells - 1) * gap;
    float x = r.getCentreX() - total * 0.5f - ch * 0.05f;
    const float y = r.getCentreY() - ch * 0.5f;
    int pad = cells - (int)figs.size();  /* (right-aligned, as a display does) */
    for (int k = 0; k < cells; k++) {
        auto f = k < pad ? std::pair<int, bool>{0, false} : figs[(size_t)(k - pad)];
        drawDigit(g, {x, y, cw, ch}, f.first, f.second, col::lcdText, Colour(0xff0b2a33));
        x += cw + gap;
    }
    g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.09f), r.getX(), r.getY(), Colours::transparentWhite, r.getX(),
                                     r.getY() + r.getHeight() * 0.45f, false));
    g.fillRoundedRectangle(r, 2.0f);
}

void drawLcd(Graphics &g, Rectangle<float> r)
{
    g.setColour(Colour(0xff050505));
    g.fillRoundedRectangle(r.expanded(2.0f), 3.0f);
    g.setColour(col::lcd);
    g.fillRoundedRectangle(r, 2.0f);
    g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.06f), r.getX(), r.getY(), Colours::transparentWhite, r.getX(),
                                     r.getCentreY(), false));
    g.fillRoundedRectangle(r, 2.0f);
}

void drawLabel(Graphics &g, const String &s, Rectangle<float> r, float size, Justification j, Colour c)
{
    g.setColour(c);
    g.setFont(font(Face::label, size * TEXT));
    /* (the box as tall as the print, around its middle, and no wider than the control it is drawn in: a long name is
       squeezed a little rather than cut at the control's edge) */
    const auto clip = g.getClipBounds().toFloat();
    r = r.withLeft(juce::jmax(r.getX(), clip.getX())).withRight(juce::jmin(r.getRight(), clip.getRight()));
    g.drawFittedText(s, r.withSizeKeepingCentre(r.getWidth(), juce::jmax(r.getHeight(), size * TEXT + 2.0f)).toNearestInt(), j, 2, 0.75f);
}

void drawLogo(Graphics &g, Rectangle<float> r)
{
    /* NIQUE in heavy white, D0 boxed */
    auto f = font(Face::logo, r.getHeight() * 0.95f).withExtraKerningFactor(-0.02f);
    String a = "NIQUE";
    float wa = GlyphArrangement::getStringWidth(f, a);
    g.setColour(Colours::black.withAlpha(0.25f));
    g.setFont(f);
    g.drawText(a, r.translated(1.5f, 2.0f), Justification::centredLeft, false);
    g.setColour(Colours::white);
    g.drawText(a, r, Justification::centredLeft, false);
    auto box = Rectangle<float>(r.getX() + wa + 12.0f, r.getY() + r.getHeight() * 0.08f, r.getHeight() * 1.55f, r.getHeight() * 0.86f);
    g.setColour(col::accent);
    g.fillRoundedRectangle(box, 4.0f);
    g.setColour(Colour(0xff0d1a1f));
    g.setFont(font(Face::logo, r.getHeight() * 0.78f));
    g.drawText("D0", box, Justification::centred, false);
}

void drawTag(Graphics &g, Rectangle<float> r)
{
    const Image &tag = get().tag;
    if (tag.isNull())
        return;
    auto fit = RectanglePlacement(RectanglePlacement::centred).appliedTo(tag.getBounds().toFloat(), r);
    g.setOpacity(0.92f);
    g.drawImage(tag, fit);
    g.setOpacity(1.0f);
}

void drawScrew(Graphics &g, Point<float> c, float r)
{
    g.setColour(Colours::black.withAlpha(0.4f));
    g.fillEllipse(Rectangle<float>(r * 2.0f, r * 2.0f).withCentre(c.translated(0.6f, 1.0f)));
    g.setGradientFill(ColourGradient(Colour(0xffd8d8d8), c.x - r, c.y - r, Colour(0xff6a6a6a), c.x + r, c.y + r, false));
    g.fillEllipse(Rectangle<float>(r * 2.0f, r * 2.0f).withCentre(c));
    g.setColour(Colour(0xff3a3a3a));
    g.drawLine(c.x - r * 0.6f, c.y, c.x + r * 0.6f, c.y, 1.3f);
    g.drawLine(c.x, c.y - r * 0.6f, c.x, c.y + r * 0.6f, 1.3f);
}

/* a wheel in its slot: dark rubber, ribbed, turning with it, a white line at its value; the pitch wheel springs back
 * to the middle, turquoise marks beside the slot there */
void drawWheel(Graphics &g, Rectangle<float> r, float pos, bool spring)
{
    g.setColour(Colour(0xff040507));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(Colours::white.withAlpha(0.10f));
    g.drawRoundedRectangle(r.reduced(0.5f), 4.0f, 0.8f);
    auto w = r.reduced(6.0f, 8.0f);
    g.setGradientFill(ColourGradient(Colour(0xff1a1f25), w.getX(), w.getY(), Colour(0xff2a3139), w.getCentreX(), w.getY(), false));
    g.fillRoundedRectangle(w, 3.0f);
    for (int k = 0; k < 28; k++) {       /* the ribs, turning with it */
        float t = std::fmod((float)k / 28.0f + pos * 0.6f, 1.0f);
        float y = w.getY() + w.getHeight() * (0.5f - 0.5f * std::cos(t * MathConstants<float>::pi));
        float shade = std::sin(t * MathConstants<float>::pi);
        g.setColour(Colour(0xff58626d).withAlpha(0.18f + 0.6f * shade));
        g.fillRect(w.getX() + 1.0f, y, w.getWidth() - 2.0f, 1.2f);
    }
    if (spring) {
        g.setColour(col::accent);
        float my = r.getCentreY();
        g.fillRect(r.getX() - 5.0f, my - 1.0f, 4.0f, 2.0f);
        g.fillRect(r.getRight() + 1.0f, my - 1.0f, 4.0f, 2.0f);
    }
    float y = w.getBottom() - w.getHeight() * pos;
    g.setColour(Colours::white.withAlpha(0.9f));
    g.fillRoundedRectangle(Rectangle<float>(w.getX(), y - 2.0f, w.getWidth(), 4.0f), 1.5f);
    g.setGradientFill(ColourGradient(Colours::black.withAlpha(0.85f), w.getX(), w.getY(), Colours::transparentBlack, w.getX(),
                                     w.getY() + 26.0f, false));
    g.fillRect(w.withHeight(26.0f));
    g.setGradientFill(ColourGradient(Colours::transparentBlack, w.getX(), w.getBottom() - 26.0f, Colours::black.withAlpha(0.85f),
                                     w.getX(), w.getBottom(), false));
    g.fillRect(w.withTrimmedTop(w.getHeight() - 26.0f));
    g.setGradientFill(ColourGradient(Colours::white.withAlpha(0.10f), w.getX(), w.getY(), Colours::transparentWhite, w.getRight(),
                                     w.getY(), false));
    g.fillRect(w.withWidth(w.getWidth() * 0.4f));
}
} // namespace nq
