// Respooler screen for the LTS Respooler Pro + BoxRFID workstation.
// Talks to firmware/respooler over a cable: one JSON object per line, 115200 baud.
//   out: {"CMD":"START"}, {"SET":{"SPD":85}}, {"GET":1}
//   in:  {"T":"S",...} status twice a second, {"T":"C",...} settings after a change or a GET
// Part of a BoxRFID fork, CC BY-NC-SA 4.0. Included once by touchscreen.ino.
#pragma once

static const int RSP_RX_PIN = 35;  // connector P3
static const int RSP_TX_PIN = 1;   // connector P1, shared with the USB port's output
static const uint32_t RSP_TIMEOUT_MS = 6000;  // longer than the finish sound, during which the respooler is silent
static const uint32_t RSP_GET_EVERY_MS = 3000;

enum RspCfg : uint8_t {
  RC_SPD, RC_SRC, RC_WGT, RC_POW, RC_TRQ, RC_HS, RC_DIR, RC_DUR, RC_SV_L, RC_SV_R, RC_STP, RC_USE_FIL,
  RC_FIL_INV, RC_FIL_T, RC_FAN_SPD, RC_FAN_ALW, RC_LED, RC_JIN, RC_RES, RC_BLE, RC_COUNT
};
enum RspKind : uint8_t { RK_NUM, RK_PCT, RK_DEG, RK_MMSS, RK_MM100, RK_MS, RK_ONOFF, RK_LIST };
struct RspSetting {
  const char* key;
  const char* label;  // nullptr: not on the settings pages
  int16_t lo, hi, step;
  RspKind kind;
  const char* names;  // RK_LIST: one name for each value, split by |
};
static const RspSetting RSP_SETTINGS[RC_COUNT] = {
  { "SPD", nullptr, 50, 100, 5, RK_PCT, nullptr },
  { "SRC", nullptr, 1, 3, 1, RK_LIST, "1 kg|500 g|250 g" },
  { "WGT", "Stop after", 0, 3, 1, RK_LIST, "Runs out|1 kg|500 g|250 g" },
  { "POW", "Motor strength", 80, 120, 5, RK_PCT, nullptr },
  { "TRQ", "Stop if it jams", 0, 3, 1, RK_LIST, "Off|Low|Medium|High" },
  { "HS", "High speed", 0, 1, 1, RK_ONOFF, nullptr },
  { "DIR", "Direction", 0, 1, 1, RK_LIST, "Normal|Reversed" },
  { "DUR", "Time for 1 kg", 300, 3600, 15, RK_MMSS, nullptr },
  { "SV_L", "Guide, left end", 10, 170, 1, RK_DEG, nullptr },
  { "SV_R", "Guide, right end", 10, 170, 1, RK_DEG, nullptr },
  { "STP", "Line spacing", 50, 400, 5, RK_MM100, nullptr },
  { "USE_FIL", "Runout sensor", 0, 1, 1, RK_ONOFF, nullptr },
  { "FIL_INV", "Sensor signal", 0, 1, 1, RK_LIST, "Normal|Inverted" },
  { "FIL_T", "Runout delay", 100, 400, 100, RK_MS, nullptr },
  { "FAN_SPD", "Fan speed", 0, 100, 10, RK_PCT, nullptr },
  { "FAN_ALW", "Fan always on", 0, 1, 1, RK_ONOFF, nullptr },
  { "LED", "Light bar", 0, 100, 10, RK_PCT, nullptr },
  { "JIN", "Finish sound", 0, 3, 1, RK_LIST, "Off|Simple|Glide|March" },
  { "RES", "Keep job if power fails", 0, 1, 1, RK_ONOFF, nullptr },
  { "BLE", "Phone app (restart)", 0, 1, 1, RK_ONOFF, nullptr },
};
static const uint8_t RSP_CENTER = 255;  // not a setting: a button that moves the guide to the middle
// The settings in the order of the pages, four on each
static const uint8_t RSP_PAGE_ITEMS[] = {
  RC_WGT, RC_TRQ, RC_POW, RC_HS,
  RC_SV_L, RC_SV_R, RC_STP, RC_DIR,
  RC_USE_FIL, RC_FIL_INV, RC_FIL_T, RC_DUR,
  RC_LED, RC_FAN_SPD, RC_FAN_ALW, RC_JIN,
  RSP_CENTER, RC_RES, RC_BLE
};
static const uint8_t RSP_ROWS = 4;
static const uint8_t RSP_PAGES = (sizeof(RSP_PAGE_ITEMS) + RSP_ROWS - 1) / RSP_ROWS;

static char rspState = 'I';
static int rspPct = 0, rspRem = 0, rspTemp = 0;
static bool rspFil = false;
static bool rspHaveCfg = false;
static bool rspDone = false;        // stays after the respooler goes back to idle, until it's answered
static bool rspLinked = false;
static uint32_t rspLastRx = 0;
static uint32_t rspLastGet = 0;
static uint8_t rspPauseTries = 0;
static uint32_t rspPauseAt = 0;
static uint8_t rspPage = 0;
static bool rspCentered = false;
static int rspCfg[RC_COUNT];
static char rspLine[512];
static uint16_t rspLineLen = 0;

static void rspSend(const char* json) {
  // The first line break ends whatever else came out of the shared USB port
  Serial.print('\n');
  Serial.print(json);
  Serial.print('\n');
}

static void rspSendSetting(uint8_t i) {
  char b[64];
  if (i == RC_STP) snprintf(b, sizeof(b), "{\"SET\":{\"SV_STP\":%d.%02d}}", rspCfg[i] / 100, rspCfg[i] % 100);
  else if (i == RC_SV_L) snprintf(b, sizeof(b), "{\"SET\":{\"SV_L\":%d,\"SV_GOTO\":\"L\"}}", rspCfg[i]);
  else if (i == RC_SV_R) snprintf(b, sizeof(b), "{\"SET\":{\"SV_R\":%d,\"SV_GOTO\":\"R\"}}", rspCfg[i]);
  else snprintf(b, sizeof(b), "{\"SET\":{\"%s\":%d}}", RSP_SETTINGS[i].key, rspCfg[i]);
  rspSend(b);
}

static bool rspBusy() {
  return rspState == 'R' || rspState == 'P' || rspState == 'A';
}

static void rspValueText(uint8_t i, char* out, size_t n) {
  const RspSetting& s = RSP_SETTINGS[i];
  int v = rspCfg[i];
  switch (s.kind) {
    case RK_PCT: snprintf(out, n, "%d%%", v); break;
    case RK_DEG: snprintf(out, n, "%d deg", v); break;
    case RK_MMSS: snprintf(out, n, "%d:%02d", v / 60, v % 60); break;
    case RK_MM100: snprintf(out, n, "%d.%02d mm", v / 100, v % 100); break;
    case RK_MS: snprintf(out, n, "%d ms", v); break;
    case RK_ONOFF: snprintf(out, n, "%s", v ? "On" : "Off"); break;
    case RK_LIST: {
      const char* p = s.names;
      for (int k = s.lo; k < v && p; k++) {
        p = strchr(p, '|');
        if (p) p++;
      }
      size_t len = p ? strcspn(p, "|") : 0;
      if (len >= n) len = n - 1;
      if (len) memcpy(out, p, len);
      out[len] = '\0';
      break;
    }
    default: snprintf(out, n, "%d", v);
  }
}

static const char* rspStateText() {
  if (!rspLinked) return "Not connected";
  if (rspDone) return "Done";
  switch (rspState) {
    case 'R': return "Winding";
    case 'P': return "Paused";
    case 'A': return "Stopped: jam";
    case 'D': return "Done";
    default: return (rspFil || (rspHaveCfg && !rspCfg[RC_USE_FIL])) ? "Ready" : "Load filament";
  }
}

static uint16_t rspStateColor() {
  if (!rspLinked) return TFT_DARKGREY;
  if (rspDone || rspState == 'D' || rspState == 'R') return TFT_GREEN;
  if (rspState == 'P') return TFT_YELLOW;
  if (rspState == 'A') return TFT_RED;
  return TFT_WHITE;
}

// The wide button on the main menu
static void drawRespoolerMenuButton() {
  char b[40];
  if (rspLinked && rspBusy()) snprintf(b, sizeof(b), "Respooler: %s, %d%%", rspStateText(), rspPct);
  else snprintf(b, sizeof(b), "Respooler: %s", rspStateText());
  uint16_t fill = !rspLinked ? TFT_DARKGREY : (rspState == 'A') ? TFT_MAROON : (rspState == 'R') ? TFT_DARKGREEN : TFT_NAVY;
  fillButton(20, 168, 280, 42, fill, TFT_WHITE, b, TFT_WHITE, 2);
}

static void drawRespoolerDynamic() {
  tft.fillRect(0, 70, TFT_W, TFT_H - 70, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(rspStateColor(), TFT_BLACK);
  tft.drawString(rspStateText(), TFT_W / 2, 84, 4);
  tft.setTextDatum(TL_DATUM);

  if (!rspLinked) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawCentreString("Check the power switch and", TFT_W / 2, 120, 2);
    tft.drawCentreString("the cable to the respooler.", TFT_W / 2, 140, 2);
    return;
  }

  int pct = (rspDone || rspState == 'D') ? 100 : constrain(rspPct, 0, 100);
  tft.drawRect(10, 102, 244, 20, TFT_WHITE);
  int w = 240 * pct / 100;
  if (w > 0) tft.fillRect(12, 104, w, 16, rspStateColor());
  char b[48];
  snprintf(b, sizeof(b), "%d%%", pct);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(b, 286, 112, 2);
  tft.setTextDatum(TL_DATUM);

  bool noStop = rspHaveCfg && !rspCfg[RC_USE_FIL] && rspCfg[RC_WGT] == 0;
  if (noStop) {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawCentreString("Won't stop by itself: sensor is off", TFT_W / 2, 127, 2);
  } else {
    const char* fil = rspFil ? "Filament in" : "No filament";
    if (rspBusy() && rspRem <= 0) snprintf(b, sizeof(b), "Nearly done    %s    %d C", fil, rspTemp);
    else if (rspBusy()) snprintf(b, sizeof(b), "About %d:%02d left    %s    %d C", rspRem / 60, rspRem % 60, fil, rspTemp);
    else snprintf(b, sizeof(b), "%s    %d C", fil, rspTemp);
    tft.drawCentreString(b, TFT_W / 2, 127, 2);
  }

  if (rspDone) {
    fillButton(8, 164, 198, 46, TFT_MAROON, TFT_WHITE, "Write its tag", TFT_WHITE, 2);
    fillButton(214, 164, 98, 46, TFT_DARKGREY, TFT_WHITE, "OK", TFT_WHITE, 2);
    return;
  }

  char v[16];
  if (rspHaveCfg) {
    rspValueText(RC_SRC, v, sizeof(v));
    snprintf(b, sizeof(b), "From %s", v);
    fillButton(8, 147, 136, 30, TFT_NAVY, TFT_WHITE, b, TFT_WHITE, 2);
    fillButton(152, 147, 40, 30, TFT_NAVY, TFT_WHITE, "-", TFT_WHITE, 4);
    fillButton(272, 147, 40, 30, TFT_NAVY, TFT_WHITE, "+", TFT_WHITE, 4);
    snprintf(b, sizeof(b), "Speed %d%%", rspCfg[RC_SPD]);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawCentreString(b, 232, 154, 2);
  }

  if (rspState == 'R') {
    fillButton(8, 182, 304, 34, TFT_MAROON, TFT_WHITE, rspPauseTries ? "Pausing..." : "Pause", TFT_WHITE, 2);
  } else if (rspState == 'P' || rspState == 'A') {
    fillButton(8, 182, 198, 34, TFT_DARKGREEN, TFT_WHITE, "Resume", TFT_WHITE, 2);
    fillButton(214, 182, 98, 34, TFT_DARKGREY, TFT_WHITE, "End job", TFT_WHITE, 2);
  } else {
    fillButton(8, 182, 304, 34, TFT_DARKGREEN, TFT_WHITE, "Start", TFT_WHITE, 2);
  }
}

static void drawRespoolerScreen() {
  tft.fillScreen(TFT_BLACK);
  drawHeader("Respooler");
  fillButton(8, 38, 72, 28, TFT_DARKGREY, TFT_WHITE, TR(STR_BACK), TFT_WHITE, 2);
  fillButton(232, 38, 80, 28, TFT_DARKCYAN, TFT_WHITE, "Settings", TFT_WHITE, 2);
  drawRespoolerDynamic();
}

static void drawRespoolerSettingValue(uint8_t row) {
  uint8_t k = rspPage * RSP_ROWS + row;
  if (k >= sizeof(RSP_PAGE_ITEMS) || RSP_PAGE_ITEMS[k] == RSP_CENTER) return;
  int y = 74 + row * 36;
  char v[16];
  rspValueText(RSP_PAGE_ITEMS[k], v, sizeof(v));
  tft.fillRect(202, y, 70, 32, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawString(v, 237, y + 16, 2);
  tft.setTextDatum(TL_DATUM);
}

static void drawRespoolerSettingsScreen() {
  tft.fillScreen(TFT_BLACK);
  drawHeader("Respooler settings");
  fillButton(8, 38, 72, 28, TFT_DARKGREY, TFT_WHITE, TR(STR_BACK), TFT_WHITE, 2);
  char b[24];
  snprintf(b, sizeof(b), "Next page (%d/%d)", rspPage + 1, RSP_PAGES);
  fillButton(182, 38, 130, 28, TFT_DARKCYAN, TFT_WHITE, b, TFT_WHITE, 2);
  if (!rspLinked || !rspHaveCfg) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawCentreString("Not connected", TFT_W / 2, 120, 4);
    return;
  }
  for (uint8_t row = 0; row < RSP_ROWS; row++) {
    uint8_t k = rspPage * RSP_ROWS + row;
    if (k >= sizeof(RSP_PAGE_ITEMS)) break;
    int y = 74 + row * 36;
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    if (RSP_PAGE_ITEMS[k] == RSP_CENTER) {
      tft.drawString("Center the guide", 8, y + 8, 2);
      fillButton(162, y, 150, 32, TFT_NAVY, TFT_WHITE, "Move it now", TFT_WHITE, 2);
      continue;
    }
    tft.drawString(RSP_SETTINGS[RSP_PAGE_ITEMS[k]].label, 8, y + 8, 2);
    fillButton(162, y, 40, 32, TFT_NAVY, TFT_WHITE, "-", TFT_WHITE, 4);
    fillButton(272, y, 40, 32, TFT_NAVY, TFT_WHITE, "+", TFT_WHITE, 4);
    drawRespoolerSettingValue(row);
  }
  drawStatus(rspBusy() ? "Direction, guide and sensor: only when idle" : "Saved on the respooler", TFT_LIGHTGREY);
}

// Changing these during a job would jerk the spool or stop the filament from being seen
static bool rspIdleOnly(uint8_t i) {
  return i == RC_DIR || i == RC_SV_L || i == RC_SV_R || i == RC_FIL_INV || i == RC_USE_FIL || i == RC_HS;
}

static bool rspStep(uint8_t i, int dir) {
  const RspSetting& s = RSP_SETTINGS[i];
  if (!rspLinked || !rspHaveCfg || (rspBusy() && rspIdleOnly(i))) return false;
  int v = constrain(rspCfg[i] + dir * s.step, (int)s.lo, (int)s.hi);
  if (v == rspCfg[i]) return false;
  rspCfg[i] = v;
  if (i == RC_SV_L || i == RC_SV_R) rspCentered = false;
  rspSendSetting(i);
  return true;
}

static void rspLeaveSettings() {
  // Stays in the middle after centering, so that the guide can be fitted
  if (rspLinked && !rspBusy() && !rspCentered) rspSend("{\"SET\":{\"SV_GOTO\":\"H\"}}");
}

// Returns true if the touch belonged to one of the respooler's screens
static bool rspHandleTouch(int x, int y) {
  if (ui == UI_RESPOOLER_SETTINGS) {
    if (hit(8, 38, 72, 28, x, y)) { rspLeaveSettings(); ui = UI_RESPOOLER; needRedraw = true; return true; }
    if (hit(182, 38, 130, 28, x, y)) { rspPage = (rspPage + 1) % RSP_PAGES; needRedraw = true; return true; }
    for (uint8_t row = 0; row < RSP_ROWS; row++) {
      uint8_t k = rspPage * RSP_ROWS + row;
      if (k >= sizeof(RSP_PAGE_ITEMS)) break;
      int by = 74 + row * 36;
      if (RSP_PAGE_ITEMS[k] == RSP_CENTER) {
        if (rspLinked && !rspBusy() && hit(156, by, 164, 34, x, y)) {
          rspSend("{\"SET\":{\"SV_GOTO\":\"C\"}}");
          rspCentered = true;
        }
        continue;
      }
      int dir = hit(156, by, 50, 34, x, y) ? -1 : hit(266, by, 54, 34, x, y) ? 1 : 0;
      if (dir && rspStep(RSP_PAGE_ITEMS[k], dir)) drawRespoolerSettingValue(row);
    }
    return true;
  }
  if (ui != UI_RESPOOLER) return false;

  if (hit(8, 38, 72, 28, x, y)) { ui = UI_MAIN; needRedraw = true; return true; }
  if (hit(232, 38, 80, 28, x, y)) { rspPage = 0; ui = UI_RESPOOLER_SETTINGS; rspSend("{\"GET\":1}"); needRedraw = true; return true; }
  if (!rspLinked) return true;

  if (rspDone) {
    if (hit(8, 164, 198, 46, x, y)) {
      rspDone = false;
      syncOpenSpoolColorFromSelection();
      if (currentTagMode == TAGMODE_OPENSPOOL) openSpoolWritePage = 0;
      ui = UI_WRITE;
      needRedraw = true;
    } else if (hit(214, 164, 98, 46, x, y)) {
      rspDone = false;
      drawRespoolerDynamic();
    }
    return true;
  }

  if (y >= 144 && y < 180) {
    bool changed = false;
    if (hit(8, 144, 136, 36, x, y) && rspHaveCfg) {
      // 250 g, 500 g, 1 kg and round again
      rspCfg[RC_SRC] = (rspCfg[RC_SRC] <= 1) ? 3 : rspCfg[RC_SRC] - 1;
      rspSendSetting(RC_SRC);
      changed = true;
    } else if (hit(148, 144, 50, 36, x, y)) changed = rspStep(RC_SPD, -1);
    else if (hit(266, 144, 54, 36, x, y)) changed = rspStep(RC_SPD, 1);
    if (changed) drawRespoolerDynamic();
    return true;
  }

  if (y >= 180) {
    if (rspState == 'R') {
      rspSend("{\"CMD\":\"PAUSE\"}");
      rspPauseTries = 10;
      rspPauseAt = millis();
      drawRespoolerDynamic();
    } else if (rspState == 'P' || rspState == 'A') {
      if (hit(8, 180, 198, 40, x, y)) rspSend("{\"CMD\":\"START\"}");
      else if (hit(214, 180, 98, 40, x, y)) rspSend("{\"CMD\":\"STOP\"}");
    } else if (!rspFil && (!rspHaveCfg || rspCfg[RC_USE_FIL])) {
      drawStatus("Load filament up to the sensor first", TFT_YELLOW);
    } else {
      rspSend("{\"CMD\":\"START\"}");
    }
  }
  return true;
}

static void rspRefresh() {
  if (screensaverActive || needRedraw) return;
  if (ui == UI_RESPOOLER) drawRespoolerDynamic();
  else if (ui == UI_MAIN && !autoPanelVisible) drawRespoolerMenuButton();
}

// Brings the respooler's screen up, unless something else is being done
static void rspWake() {
  if (ui != UI_MAIN && ui != UI_RESPOOLER) return;
  noteUserActivity();
  autoPanelVisible = false;
  ui = UI_RESPOOLER;
  needRedraw = true;
}

static void rspHandleLine(const char* line) {
  JsonDocument doc;
  if (deserializeJson(doc, line)) return;
  const char* t = doc["T"] | "";
  if (t[0] == 'S') {
    const char* st = doc["ST"] | "I";
    int pct = doc["P"] | 0, rem = doc["R"] | 0, temp = doc["C"] | 0;
    bool fil = (doc["F"] | 0) != 0;
    char was = rspState;
    bool changed = !rspLinked || st[0] != rspState || pct != rspPct || rem != rspRem || fil != rspFil || temp != rspTemp;
    rspState = st[0];
    rspPct = pct;
    rspRem = rem;
    rspTemp = temp;
    rspFil = fil;
    rspLinked = true;
    rspLastRx = millis();
    if (rspState != 'R') rspPauseTries = 0;
    if (rspState == 'R' || rspState == 'P') rspDone = false;
    if (rspState == 'D' && was != 'D') { rspDone = true; rspWake(); }
    if (rspState == 'A' && was != 'A') rspWake();
    if (changed) rspRefresh();
  } else if (t[0] == 'C') {
    bool changed = !rspHaveCfg;
    for (uint8_t i = 0; i < RC_COUNT; i++) {
      int v = doc[RSP_SETTINGS[i].key] | rspCfg[i];
      if (v != rspCfg[i]) { rspCfg[i] = v; changed = true; }
    }
    rspHaveCfg = true;
    rspLinked = true;
    rspLastRx = millis();
    if (changed && !screensaverActive) {
      if (ui == UI_RESPOOLER_SETTINGS) needRedraw = true;
      else rspRefresh();
    }
  }
}

static void rspBegin() {
  for (uint8_t i = 0; i < RC_COUNT; i++) rspCfg[i] = RSP_SETTINGS[i].lo;
  // GPIO 1 stays the USB port's output. Input moves from USB to the respooler, and flashing over USB still works
  Serial.setRxBufferSize(1024);
  Serial.begin(115200, SERIAL_8N1, RSP_RX_PIN, RSP_TX_PIN);
}

static void rspTick() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n') {
      rspLine[rspLineLen] = '\0';
      if (rspLineLen > 0 && rspLine[0] == '{') rspHandleLine(rspLine);
      rspLineLen = 0;
    } else if (c != '\r') {
      if (rspLineLen < sizeof(rspLine) - 1) rspLine[rspLineLen++] = c;
      else rspLine[0] = 'x';  // too long: drop it
    }
  }
  uint32_t now = millis();
  if (rspLinked && now - rspLastRx > RSP_TIMEOUT_MS) {
    rspLinked = false;
    rspHaveCfg = false;
    rspPauseTries = 0;
    if (ui == UI_RESPOOLER_SETTINGS && !screensaverActive) needRedraw = true;
    else rspRefresh();
  }
  if (now - rspLastGet >= RSP_GET_EVERY_MS) {
    rspLastGet = now;
    rspSend("{\"GET\":1}");
  }
  // A lost pause is worth repeating. A lost start isn't
  if (rspPauseTries && rspState == 'R' && now - rspPauseAt >= 200) {
    rspPauseAt = now;
    rspPauseTries--;
    rspSend("{\"CMD\":\"PAUSE\"}");
  }
}
