#pragma once

#include <QColor>
#include <QFont>
#include <QString>

// Colour roles sampled from the EtikaKu comp. Every screen reads these instead
// of writing hex values inline, so the palette can be tuned in one place.
namespace Tok {

inline const QColor Ink()      { return QColor(0x12, 0x2D, 0x4D); }  // navy, headings + footer
inline const QColor InkSoft()  { return QColor(0x35, 0x48, 0x5F); }  // body copy
inline const QColor InkMuted() { return QColor(0x4F, 0x60, 0x77); }  // captions, meta
inline const QColor InkFaint() { return QColor(0x68, 0x78, 0x90); }  // placeholders

inline const QColor Canvas()   { return QColor(0xF3, 0xF7, 0xFB); }  // page ground
inline const QColor Surface()  { return QColor(0xFF, 0xFF, 0xFF); }  // cards
inline const QColor SurfaceAlt(){ return QColor(0xF6, 0xF9, 0xFC); }
inline const QColor Line()     { return QColor(0xD3, 0xDE, 0xEA); }  // hairline
inline const QColor LineSoft() { return QColor(0xE4, 0xEC, 0xF4); }

inline const QColor Accent()   { return QColor(0xC2, 0x54, 0x0A); }  // primary action
inline const QColor AccentHi() { return QColor(0xA8, 0x46, 0x05); }
inline const QColor AccentSoft(){ return QColor(0xFF, 0xF1, 0xDF); }

inline const QColor Mint()     { return QColor(0x07, 0x7A, 0x5C); }  // progress, success
inline const QColor MintSoft() { return QColor(0xE7, 0xF8, 0xF1); }
inline const QColor MintLine() { return QColor(0xC7, 0xEC, 0xDC); }

inline const QColor Peach()    { return QColor(0xA4, 0x56, 0x0F); }
inline const QColor PeachSoft(){ return QColor(0xFD, 0xEE, 0xDE); }

inline const QColor Lilac()    { return QColor(0x6D, 0x4E, 0xA8); }
inline const QColor LilacSoft(){ return QColor(0xF1, 0xEC, 0xFB); }

inline const QColor Sky()      { return QColor(0x2F, 0x6F, 0xD0); }
inline const QColor SkySoft()  { return QColor(0xE8, 0xF1, 0xFE); }

inline const QColor Rose()     { return QColor(0xC4, 0x4B, 0x63); }
inline const QColor RoseSoft() { return QColor(0xFD, 0xEC, 0xEF); }

inline const QColor Warn()     { return QColor(0xB2, 0x5F, 0x11); }
inline const QColor WarnSoft() { return QColor(0xFF, 0xF4, 0xE2); }
inline const QColor WarnLine() { return QColor(0xF6, 0xDF, 0xBB); }

inline const QColor Gold()     { return QColor(0x8A, 0x61, 0x08); }
}  // namespace Tok

// Type ramp. Sizes follow the comp at a 1.0 device pixel ratio; the app scales
// them through Theme::scale() so the layout stays proportional on HiDPI and
// when the window is resized.
namespace Type {
inline constexpr int Display = 34;
inline constexpr int Title = 26;
inline constexpr int Headline = 20;
inline constexpr int Subhead = 16;
inline constexpr int Body = 15;
inline constexpr int Small = 14;
inline constexpr int Tiny = 12;
}  // namespace Type

namespace Theme {

// Loads the bundled Atkinson Hyperlegible Next faces and applies app-wide defaults.
void install();

// Global UI scale, derived from the screen DPI and the window size.
void setScale(qreal factor);
qreal scale();
int px(int value);

QFont font(int px, QFont::Weight weight = QFont::Normal, qreal letterSpacing = 0.0);

// Letter-spaced uppercase label used for section kickers on the comp.
QFont label(int px = Type::Tiny, QFont::Weight weight = QFont::Bold);

QString familyName();

}  // namespace Theme