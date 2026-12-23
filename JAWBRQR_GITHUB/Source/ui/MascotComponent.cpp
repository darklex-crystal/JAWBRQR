/*
    JAWBRQR — LEX EDITION  ·  v2.1
    MascotComponent.cpp — tracé procédural de la mascotte de la planche
    « MASCOT EXPRESSION SHEET — JAWBREAKER / 10 STAGES ».

    Correspondance avec la référence :
      0 %  CHILL     jaune, gros sourire ouvert, joues roses
      10 % CLENCH    dents serrées grille complète
      20 % TENSION   dents serrées, sourcils froncés
      40 % ANGRY     orange, vapeur sur les côtés
      50 % RAGE      orange/rouge, gouttes de sueur
      60 % FURIOUS   rouge, aura de pointes violettes
      70 % OVERHEAT  rouge vif, éclairs, pointes violettes
      80 % POSSESSED rouge sombre puis brun, éclairs cyan/lime
      90 % CRITICAL  visage pâle façon crâne, yeux en X lime
*/

#include "MascotComponent.h"

namespace jwui
{

using namespace juce;

MascotComponent::MascotComponent()
{
    startTimerHz (30);
}

void MascotComponent::timerCallback()
{
    const float prev = intensity;
    intensity += (targetIntensity - intensity) * 0.16f;
    pulse += 0.05f + intensity * 0.14f + (active ? 0.05f : 0.0f);
    if (std::abs (intensity - prev) > 0.0004f)
        repaint();
}

String MascotComponent::getExpressionName() const
{
    const float v = intensity * 100.0f;
    if (v < 5.0f)   return "CHILL";
    if (v < 15.0f)  return "CLENCH";
    if (v < 30.0f)  return "TENSION";
    if (v < 45.0f)  return "ANGRY";
    if (v < 55.0f)  return "RAGE";
    if (v < 65.0f)  return "FURIOUS";
    if (v < 75.0f)  return "OVERHEAT";
    if (v < 90.0f)  return "POSSESSED";
    return "CRITICAL";
}

namespace
{
// Couleur de peau selon l'intensité (jaune -> orange -> rouge -> brun -> pâle)
Colour skinColour (float t)
{
    struct Stop { float at; Colour c; };
    static const Stop stops[] =
    {
        { 0.00f, Colour (0xffffd23e) },
        { 0.35f, Colour (0xffff9a1f) },
        { 0.55f, Colour (0xfff06414) },
        { 0.75f, Colour (0xffe81e26) },
        { 0.88f, Colour (0xff7a2418) },
        { 1.00f, Colour (0xffe9e2cf) }
    };
    const int nSt = (int) (sizeof (stops) / sizeof (stops[0]));
    for (int i = 1; i < nSt; ++i)
    {
        if (t <= stops[i].at)
        {
            const float f = (t - stops[i - 1].at) / (stops[i].at - stops[i - 1].at);
            return stops[i - 1].c.interpolatedWith (stops[i].c, f);
        }
    }
    return stops[nSt - 1].c;
}

void strokeLightning (Graphics& g, Point<float> from, float len, float angleDeg, Colour col, float w)
{
    const float downloads = angleDeg * MathConstants<float>::pi / 180.0f;
    Point<float> p = from;
    Path path;
    path.startNewSubPath (p);
    const int segs = 5;
    for (int i = 0; i < segs; ++i)
    {
        const float stepLen = len / (float) segs;
        const float zig = (i % 2 == 0 ? 1.0f : -1.0f) * len * 0.16f;
        const float a = downloads + zig * 0.35f;
        p = p.translated (std::cos (a) * stepLen, std::sin (a) * stepLen);
        path.lineTo (p);
    }
    g.setColour (col);
    g.strokePath (path, PathStrokeType (w, PathStrokeType::curved, PathStrokeType::rounded));
}
} // namespace

void MascotComponent::paint (Graphics& g)
{
    auto area = getLocalBounds().toFloat().reduced (1.0f);
    if (area.getWidth() < 24.0f || area.getHeight() < 24.0f) return;

    const float t = intensity;                          // 0..1
    const Colour skin = skinColour (t);
    const Colour outline (0xff12060a);
    const Colour capPurple (0xff6a1bff);
    const Colour capDark (0xff3d0a9e);
    const Colour lime (0xffb6e61e);
    const float wobble = (active ? std::sin (pulse) * 0.012f : 0.0f);

    // --- fond de la carte (violet profond, comme la planche) -----
    g.setColour (Colour (0xff200b38));
    g.fillRoundedRectangle (area, 6.0f);
    g.setColour (Colour (0xff3d1470).withAlpha (0.5f));
    g.drawRoundedRectangle (area.reduced (0.5f), 6.0f, 1.0f);

    Graphics::ScopedSaveState state (g);
    const float size = jmin (area.getWidth() * 0.92f, area.getHeight() * 1.02f);
    const auto centre = area.getCentre();
    const float scale = size / 100.0f;
    g.addTransform (AffineTransform::scale (scale * (1.0f + wobble))
                        .translated (centre.x - 50.0f * scale, centre.y - 52.0f * scale));

    const float cx = 50.0f;
    const float headCY = 56.0f;
    const float headRX = 35.0f;
    const float headRY = 31.0f + t * 1.5f;

    // --- aura de pointes (FURIOUS et +) ---------------------------
    if (t > 0.55f)
    {
        const float a0 = (t - 0.55f) / 0.45f;
        Path spikes;
        const int nSpikes = 14;
        for (int i = 0; i <= nSpikes * 2; ++i)
        {
            const float ang = pulse * 0.15f + (float) i * MathConstants<float>::pi / (float) nSpikes;
            const float r = (i % 2 == 0) ? 46.0f + a0 * 4.0f : 37.0f;
            const Point<float> p (cx + std::cos (ang) * r, headCY + std::sin (ang) * r * 0.92f);
            if (i == 0) spikes.startNewSubPath (p); else spikes.lineTo (p);
        }
        spikes.closeSubPath();
        g.setColour (capDark.withAlpha (0.85f));
        g.fillPath (spikes);
        g.setColour (outline.withAlpha (0.9f));
        g.strokePath (spikes, PathStrokeType (1.6f));
    }

    // --- éclairs (OVERHEAT et +) ----------------------------------
    if (t > 0.68f)
    {
        const Colour cyan (0xff22d3ee);
        strokeLightning (g, { 13.0f, 30.0f }, 15.0f, 130.0f, cyan, 2.0f);
        strokeLightning (g, { 88.0f, 28.0f }, 15.0f, 45.0f, cyan, 2.0f);
        strokeLightning (g, { 12.0f, 70.0f }, 13.0f, 55.0f, lime, 1.8f);
        strokeLightning (g, { 89.0f, 72.0f }, 13.0f, 125.0f, lime, 1.8f);
    }

    // --- oreilles --------------------------------------------------
    for (int s = -1; s <= 1; s += 2)
    {
        g.setColour (skin);
        g.fillEllipse (cx + (float) s * headRX - 3.5f, headCY + 2.0f, 9.0f, 11.0f);
        g.setColour (outline);
        g.drawEllipse (cx + (float) s * headRX - 3.5f, headCY + 2.0f, 9.0f, 11.0f, 1.8f);
    }

    // --- tête ------------------------------------------------------
    Rectangle<float> headRect (cx - headRX, headCY - headRY, headRX * 2.0f, headRY * 2.0f);
    g.setColour (skin);
    g.fillEllipse (headRect);
    g.setColour (outline);
    g.drawEllipse (headRect, 2.6f);

    // fissures façon crâne en CRITICAL
    if (t > 0.9f)
    {
        g.setColour (outline.withAlpha (0.55f));
        Path crack;
        crack.startNewSubPath (33.0f, 34.0f);
        crack.lineTo (38.0f, 40.0f); crack.lineTo (35.0f, 45.0f);
        g.strokePath (crack, PathStrokeType (1.2f));
        Path crack2;
        crack2.startNewSubPath (68.0f, 36.0f);
        crack2.lineTo (64.0f, 42.0f); crack2.lineTo (67.0f, 48.0f);
        g.strokePath (crack2, PathStrokeType (1.2f));
    }

    // --- casquette violette à pointes, visière lime, logo J! ------
    {
        Graphics::ScopedSaveState capState (g);
        g.addTransform (AffineTransform::rotation (MathConstants<float>::pi * -0.055f, cx, 34.0f));

        // pointes arrière de la casquette
        Path capSpikes;
        capSpikes.startNewSubPath (17.0f, 30.0f);
        static const float spikePts[][2] = {
            { 24.0f, 16.0f }, { 31.0f, 24.0f }, { 40.0f, 10.0f }, { 47.0f, 18.0f },
            { 56.0f, 9.0f },  { 63.0f, 18.0f }, { 72.0f, 12.0f }, { 79.0f, 22.0f }
        };
        for (auto& sp : spikePts) capSpikes.lineTo (sp[0], sp[1]);
        capSpikes.lineTo (83.0f, 30.0f);
        capSpikes.closeSubPath();
        g.setColour (outline);
        g.fillPath (capSpikes);

        // dôme
        Path dome;
        dome.startNewSubPath (19.0f, 34.0f);
        dome.quadraticTo (22.0f, 15.0f, 50.0f, 14.0f);
        dome.quadraticTo (78.0f, 15.0f, 81.0f, 34.0f);
        dome.quadraticTo (50.0f, 28.0f, 19.0f, 34.0f);
        g.setColour (capPurple);
        g.fillPath (dome);
        g.setColour (outline);
        g.strokePath (dome, PathStrokeType (2.2f));

        // panneau de devant noir + J!
        Path front;
        front.startNewSubPath (39.0f, 31.0f);
        front.quadraticTo (41.0f, 17.0f, 50.0f, 16.0f);
        front.quadraticTo (59.0f, 17.0f, 61.0f, 31.0f);
        front.quadraticTo (50.0f, 27.0f, 39.0f, 31.0f);
        g.setColour (Colour (0xff0d0d14));
        g.fillPath (front);
        g.setFont (Font (FontOptions (11.0f).withStyle ("Bold")));
        g.setColour (lime);
        g.drawText ("J!", 41.0f, 15.0f, 18.0f, 13.0f, Justification::centred);

        // visière lime vers la droite
        Path brim;
        brim.startNewSubPath (58.0f, 30.0f);
        brim.quadraticTo (82.0f, 24.0f, 90.0f, 30.0f);
        brim.quadraticTo (76.0f, 38.0f, 58.0f, 36.0f);
        brim.closeSubPath();
        g.setColour (lime);
        g.fillPath (brim);
        g.setColour (outline);
        g.strokePath (brim, PathStrokeType (2.0f));
    }

    // --- joues roses (s'estompent quand ça chauffe) ----------------
    if (t < 0.85f)
    {
        const float blushA = 0.85f * (1.0f - t * 0.75f);
        g.setColour (Colour (0xffff7a59).withAlpha (blushA));
        g.fillEllipse (cx - 27.0f, headCY + 5.0f, 11.0f, 6.5f);
        g.fillEllipse (cx + 16.0f, headCY + 5.0f, 11.0f, 6.5f);
    }

    // --- yeux --------------------------------------------------------
    const bool critical = t >= 0.9f;
    const float eyeY = headCY - 6.0f;
    const float eyeW = 13.0f;
    const float eyeH = 12.0f + t * 3.0f;
    const float anger = jlimit (0.0f, 1.0f, (t - 0.18f) / 0.5f);   // paupières + sourcils

    for (int e = 0; e < 2; ++e)
    {
        const float ex = cx + (e == 0 ? -13.5f : 13.5f);
        const float ey = eyeY + (anger * 1.5f * (e == 0 ? 1.0f : 1.0f));
        Rectangle<float> eye (ex - eyeW * 0.5f, ey - eyeH * 0.5f, eyeW, eyeH);

        if (critical)
        {
            // yeux en X façon crâne
            g.setColour (Colour (0xff101014));
            g.fillEllipse (eye);
            g.setColour (outline);
            g.drawEllipse (eye, 1.8f);
            g.setColour (lime);
            const float r = 3.2f;
            g.drawLine (ex - r, ey - r, ex + r, ey + r, 2.4f);
            g.drawLine (ex - r, ey + r, ex + r, ey - r, 2.4f);
        }
        else
        {
            g.setColour (Colour (0xffffffff));
            g.fillEllipse (eye);
            g.setColour (outline);
            g.drawEllipse (eye, 2.0f);

            // pupille : grosse en CHILL, minuscule et tremblante en POSSESSED
            const float pupR = 3.1f + (1.2f - 3.1f) * anger;
            const float jitter = (t > 0.75f) ? std::sin (pulse * 3.1f + (float) e * 2.0f) * 0.7f : 0.0f;
            const float px = ex + jitter + (t * 0.8f);
            const float py = ey + anger * 0.8f + jitter * 0.5f;
            g.setColour (Colour (0xff0d0d14));
            g.fillEllipse (px - pupR, py - pupR, pupR * 2.0f, pupR * (2.0f + anger * 0.5f));

            // veines enragées
            if (t > 0.65f)
            {
                g.setColour (Colour (0xffe81e26).withAlpha (0.8f));
                g.drawLine (ex - 4.0f, ey - eyeH * 0.32f, ex - 1.5f, ey - eyeH * 0.18f, 0.9f);
                g.drawLine (ex + 4.0f, ey + eyeH * 0.30f, ex + 1.5f, ey + eyeH * 0.16f, 0.9f);
            }

            // paupière supérieure qui descend (colère)
            if (anger > 0.05f)
            {
                Path lid;
                lid.startNewSubPath (eye.getX() - 1.0f, eye.getY() - 1.0f);
                lid.lineTo (eye.getRight() + 1.0f, eye.getY() - 1.0f);
                lid.lineTo (eye.getRight() + 1.0f, eye.getY() + anger * 4.5f);
                lid.quadraticTo (ex, eye.getY() + anger * 6.5f, eye.getX() - 1.0f, eye.getY() + anger * 4.5f);
                lid.closeSubPath();
                g.setColour (skin);
                g.fillPath (lid);
                g.setColour (outline.withAlpha (0.9f * anger));
                g.strokePath (lid, PathStrokeType (1.4f));
            }
        }

        // sourcil épais incliné (colère croissante)
        if (! critical && anger > 0.03f)
        {
            const float dir = (e == 0 ? 1.0f : -1.0f);
            const float bx = ex;
            const float by = ey - eyeH * 0.5f - 3.5f;
            g.setColour (outline);
            g.drawLine (bx - dir * 7.0f, by - anger * 1.0f, bx + dir * 7.0f, by + anger * 5.0f, 2.6f);
        }
    }

    // --- petit nez triangulaire --------------------------------------
    {
        Path nose;
        nose.startNewSubPath (cx - 2.6f, headCY + 1.0f);
        nose.lineTo (cx + 2.6f, headCY + 1.0f);
        nose.lineTo (cx, headCY + 5.0f);
        nose.closeSubPath();
        g.setColour (Colour (0xffff8a1f));
        g.fillPath (nose);
        g.setColour (outline.withAlpha (0.8f));
        g.strokePath (nose, PathStrokeType (1.2f));
    }

    // --- bouche + dents : UNE bouche, serrage progressif -------------
    // v2.1.3 (retour utilisateur) : la mascotte serre les dents de plus
    // en plus fort a chaque stage, jusqu'a la mort (CRITICAL).
    //   CHILL      : dents qui occupent juste le haut de la bouche ouverte
    //   CLENCH->  : les dents descendent et remplissent la bouche,
    //   RAGE       la bouche s'elargit (coins qui tirent vers l'exterieur)
    //   POSSESSED/ : bouche pleine de dents d'un bloc
    //   CRITICAL
    // Les separateurs entre dents existent mais restent FIN et GRIS
    // (alpha croissant avec le serrage) : aucune barre noire, aucune
    // ligne horizontale, aucune fissure, aucune langue — ce sont ces
    // elements-la que l'utilisateur avait fait enlever (captures annotees).
    // Une seule forme de bouche arrondie (pilule), coins jamais pointus.
    {
        const float mouthW = 44.0f + t * 6.0f;
        const float mouthX = cx - mouthW * 0.5f;
        const float mouthY = headCY + 10.0f;
        const float mouthH = 9.0f + t * 10.0f;
        // Hauteur des dents dans la bouche : 35 % en CHILL -> 100 % des ~77 %
        const float teethH = mouthH * jlimit (0.35f, 1.0f, 0.35f + t * 0.85f);

        Path mouth;
        mouth.addRoundedRectangle (mouthX, mouthY, mouthW, mouthH, mouthH * 0.48f);

        // interieur sombre de la bouche (visible tant que les dents ne la remplissent pas)
        g.setColour (Colour (0xff590d16));
        g.fillPath (mouth);

        Graphics::ScopedSaveState clipState (g);
        g.reduceClipRegion (mouth);

        // dents : bloc blanc a bas courbe (sourire), qui descend avec le serrage
        Path teeth;
        teeth.startNewSubPath (mouthX - 1.0f, mouthY - 1.0f);
        teeth.lineTo (mouthX + mouthW + 1.0f, mouthY - 1.0f);
        teeth.lineTo (mouthX + mouthW + 1.0f, mouthY + teethH * 0.72f);
        teeth.quadraticTo (cx, mouthY + teethH * 1.28f, mouthX - 1.0f, mouthY + teethH * 0.72f);
        teeth.closeSubPath();
        g.setColour (t >= 0.9f ? Colour (0xffded5c2) : Colour (0xfff5f0e6));
        g.fillPath (teeth);

        // separateurs fins gris entre les dents (jamais de barres noires)
        g.setColour (Colour (0xff5a4e44).withAlpha (0.15f + t * 0.45f));
        for (int i = 1; i < 6; ++i)
        {
            const float x = mouthX + mouthW * (float) i / 6.0f;
            g.drawVerticalLine ((int) x, (int) (mouthY + 1.0f), (int) (mouthY + teethH - 1.0f));
        }

        g.setColour (outline);
        g.strokePath (mouth, PathStrokeType (2.0f));
    }

    // --- buée/vapeur (ANGRY) -----------------------------------------
    if (t > 0.3f && t < 0.55f)
    {
        const float wisp = std::sin (pulse * 0.8f) * 1.5f;
        g.setColour (Colour (0xffcfd6dd).withAlpha (0.75f));
        for (int s = -1; s <= 1; s += 2)
        {
            const float bx = cx + (float) s * 42.0f;
            g.fillEllipse (bx - 3.0f, 30.0f + wisp, 6.0f, 8.0f);
            g.fillEllipse (bx - 1.5f, 23.0f + wisp * 1.4f, 4.5f, 6.0f);
        }
    }

    // --- gouttes de sueur (RAGE+) ------------------------------------
    if (t > 0.45f && t < 0.9f)
    {
        g.setColour (Colour (0xff38bdf8));
        for (int s = -1; s <= 1; s += 2)
        {
            Path drop;
            const float dx = cx + (float) s * 40.0f;
            const float dy = headCY - 14.0f + std::fmod (pulse * 2.0f + (s > 0 ? 3.0f : 0.0f), 6.0f);
            drop.startNewSubPath (dx, dy - 4.0f);
            drop.quadraticTo (dx + 2.5f, dy + 1.0f, dx, dy + 3.0f);
            drop.quadraticTo (dx - 2.5f, dy + 1.0f, dx, dy - 4.0f);
            g.fillPath (drop);
            g.setColour (outline.withAlpha (0.7f));
            g.strokePath (drop, PathStrokeType (0.9f));
            g.setColour (Colour (0xff38bdf8));
        }
    }

    // --- nom de l'expression + pourcentage ---------------------------
    g.setFont (Font (FontOptions (8.5f).withStyle ("Bold")));
    g.setColour (Colour (0xffffffff).withAlpha (0.92f));
    g.drawText (getExpressionName(), 6, 90, 88, 9, Justification::centred);
}

} // namespace jwui
