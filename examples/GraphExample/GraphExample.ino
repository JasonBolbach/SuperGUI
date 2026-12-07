// SuperGraph: scrolling line graph
// Minimal example. Edit the pins / panel in the HARDWARE block for your board.
// Wiring: encoder A/B -> pins 2/3, ButtonA -> pin 4, ButtonB -> pin 5 (buttons to GND, internal pull-ups).
//   Encoder = move / change    ButtonA short = edit / select    ButtonA long = accept
//   ButtonB short = cancel     ButtonB long = revert
#include <Arduino.h>
#include <LovyanGFX.hpp>
#include <SuperEncoder.h>
#include <SuperButton.h>
#include <SuperGraph.h>

// ---------------- HARDWARE (edit me) ----------------
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 panel;
  lgfx::Bus_SPI      bus;
public:
  LGFX() {
    auto b = bus.config();
#if defined(ARDUINO_ARCH_RP2040)
    b.spi_host = 0;                         // Pico: SPI0
#else
    b.spi_host = SPI2_HOST;                 // ESP32
#endif
    b.freq_write = 40000000;
    b.pin_sclk = 18; b.pin_mosi = 19; b.pin_miso = -1; b.pin_dc = 20;
    bus.config(b);
    panel.setBus(&bus);
    auto p = panel.config();
    p.pin_cs = 17; p.pin_rst = 21; p.pin_busy = -1;
    p.panel_width = 240; p.panel_height = 320;
    panel.config(p);
    setPanel(&panel);
  }
};
LGFX lcd;
SuperEncoder Enc(2, 3);
SuperButton  BtnA(4, true), BtnB(5, true);   // active low
// ----------------------------------------------------

SuperGraph graph(&lcd, 10, 10, 220, &lgfx::fonts::Font2, 100);

// BeforeDraw: the graph asks for its next samples every 40 ms and redraws once (nothing is drawn inside the function).
// Two series (up to 4): AddSamples(a, b, ...) adds one value to each line; AddSample(v) would set the first line only.
void nextSample(void*) { static int n = 0; graph.AddSamples(sin(n * 0.15f) * 10, cos(n * 0.15f) * 6); ++n; }   // one sample per pixel scrolls the lines

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.fillScreen(TFT_BLACK);
  Enc.Begin(); BtnA.Begin(INPUT_PULLUP); BtnB.Begin(INPUT_PULLUP);
  graph.SetLabel("Signal");
  graph.SetBorder(1, TFT_WHITE);
  graph.SetSeries(2);  graph.ColLine = TFT_CYAN;  graph.ColLine2 = TFT_YELLOW;
  graph.ShowRange = true;
  graph.SetOnBeforeDraw(nextSample);  graph.SetPollMs(40);
}

void loop() {
  graph.Update();                                                // runs the BeforeDraw function when it is due (a SuperForm does this in form.Service())
}
