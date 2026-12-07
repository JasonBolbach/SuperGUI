#pragma once
// SuperGraph - scrolling line graph built on SuperControl (display only).
//  * AddSample(v) appends a value; the oldest scroll off the left. By default one sample per pixel of
//    inner width (SetCapacity(n) changes that; the line is scaled to fit).
//  * Vertical range is automatic (min..max of what is shown, plus a margin) unless SetRange(lo, hi) is used.
//  * ShowRange prints the top / bottom values; ShowGrid draws three faint horizontal lines.
//  * Up to MAX_SERIES (4) lines: SetSeries(n), colours ColLine (series 1), ColLine2..ColLine4. All series share one time axis, so add
//    their samples together with AddSamples(a, b, c, d). AddSample(v) sets series 1 only (the others repeat their last value).
//    The vertical range (auto or fixed) covers all series.
//  * Memory: capacity * 4 bytes per series for the samples, plus the sprite.
//  * Not editable (StartEdit() returns false).
//  * BeforeDraw (optional, pull model): SetOnBeforeDraw(fn, user) + SetPollMs(ms): your function is called from Tick() / Update() every ms milliseconds
//    (0 = every service pass, first call at once) and calls AddSample(); nothing is drawn while it runs and the graph redraws once if it added any.
#include "SuperControl.h"

class SuperGraph : public SuperControl {
public:
    ControlType GetControlType() const override { return ControlType::Graph; }
    static constexpr int MAX_SERIES = 4;
    uint16_t ColLine  = 0x07FF;     // series 1
    uint16_t ColLine2 = 0xFFE0;     // series 2 (yellow)
    uint16_t ColLine3 = 0xF81F;     // series 3 (magenta)
    uint16_t ColLine4 = 0x07E0;     // series 4 (green)
    uint16_t ColGrid = 0x2104;
    bool ShowGrid  = true;
    bool ShowRange = false;

    SuperGraph(lgfx::LovyanGFX* dst, int x, int y, int width, const lgfx::IFont* font, int bodyHeight)
        : SuperControl(dst, x, y, width, font), BodyH(bodyHeight < 8 ? 8 : bodyHeight) {}

    void SetBodyHeight(int h) { BodyH = h < 8 ? 8 : h; Dirty = true; }
    void SetCapacity(int n)   { Cap = n < 2 ? 2 : n; for (auto& b : Buf) b.clear(); Alloc(); Head = Count = 0; Dirty = true; }
    // Number of lines (1..MAX_SERIES). Clears the samples.
    void SetSeries(int n)     { NSer = n < 1 ? 1 : n > MAX_SERIES ? MAX_SERIES : n; if (Cap) SetCapacity(Cap); Dirty = true; }
    int  GetSeries() const    { return NSer; }
    uint16_t SeriesColor(int s) const { return s == 0 ? ColLine : s == 1 ? ColLine2 : s == 2 ? ColLine3 : ColLine4; }
    void SetSeriesColor(int s, uint16_t c) { if (s == 0) ColLine = c; else if (s == 1) ColLine2 = c; else if (s == 2) ColLine3 = c; else if (s == 3) ColLine4 = c; Dirty = true; }
    void SetRange(float lo, float hi) { Lo = lo; Hi = hi > lo ? hi : lo + 1; Auto = false; Dirty = true; }
    void SetAutoRange() { Auto = true; Dirty = true; }
    void Clear() { Head = Count = 0; Dirty = true; Refresh(); }

    int  GetCount() const { return Count; }

    // redraw=false lets you add several samples and call Refresh() once.
    // Series 1 gets v; the other series repeat their last value (use AddSamples for several lines).
    void AddSample(float v, bool redraw = true) {
        float a[MAX_SERIES];
        a[0] = v;
        for (int s = 1; s < NSer; ++s) a[s] = Count ? Buf[s][(Head + Cap - 1) % Cap] : 0.f;
        AddSamples(a, redraw);
    }
    // One value per series (the first GetSeries() entries of v are used).
    void AddSamples(const float* v, bool redraw = true) {
        if (!Cap) SetCapacity(InnerW());
        for (int s = 0; s < NSer; ++s) Buf[s][Head] = v[s];
        Head = (Head + 1) % Cap; if (Count < Cap) ++Count;
        Dirty = true;
        if (redraw) Refresh();
    }
    void AddSamples(float a, float b, float c = 0.f, float d = 0.f, bool redraw = true) { float v[MAX_SERIES] = { a, b, c, d }; AddSamples(v, redraw); }

protected:
    int BodyHeight() override { return BodyH; }

    void RenderBody(int x, int y, int w, int h) override {
        if (ShowGrid) for (int i = 1; i < 4; ++i) Spr.drawFastHLine(x, y + h * i / 4, w, ColGrid);
        if (Count < 1) return;
        float lo = Lo, hi = Hi;
        if (Auto) {
            lo = hi = At(0, 0);
            for (int s = 0; s < NSer; ++s) for (int i = 0; i < Count; ++i) { float v = At(s, i); lo = std::min(lo, v); hi = std::max(hi, v); }
            float m = (hi - lo) * 0.05f; if (m <= 0) m = 1;
            lo -= m; hi += m;
        }
        auto px = [&](int i) { return x + w - 1 - (int)((int64_t)(Count - 1 - i) * (w - 1) / std::max(1, Cap - 1)); };
        auto py = [&](float v) { float f = (v - lo) / (hi - lo); f = std::clamp(f, 0.f, 1.f); return y + h - 1 - (int)(f * (h - 1) + .5f); };
        for (int s = NSer - 1; s >= 0; --s) {                  // series 1 is drawn last (on top)
            int ox = px(0), oy = py(At(s, 0));
            for (int i = 1; i < Count; ++i) {
                int nx = px(i), ny = py(At(s, i));
                Spr.drawLine(ox, oy, nx, ny, SeriesColor(s));
                ox = nx; oy = ny;
            }
        }
        if (ShowRange) {
            char s[24];
            Spr.setFont(Font); Spr.setTextColor(ColFg);
            Spr.setTextDatum(lgfx::textdatum_t::top_left);     snprintf(s, sizeof s, "%g", (double)hi); Spr.drawString(s, x + 1, y);
            Spr.setTextDatum(lgfx::textdatum_t::bottom_left);  snprintf(s, sizeof s, "%g", (double)lo); Spr.drawString(s, x + 1, y + h);
        }
    }

private:
    int BodyH, Cap = 0, Head = 0, Count = 0, NSer = 1;
    bool Auto = true;
    float Lo = 0, Hi = 1;
    std::vector<float> Buf[MAX_SERIES];
    void Alloc() { for (int s = 0; s < NSer; ++s) Buf[s].assign(Cap, 0.f); }
    float At(int s, int i) const { return Buf[s][((Head - Count + i) % Cap + Cap) % Cap]; }   // i = 0 oldest
};
