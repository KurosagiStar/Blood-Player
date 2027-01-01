#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <mmsystem.h>
#include <mpv/client.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

// ===== Minimal GDI+ Flat C API =====
typedef int GpStatus;
typedef uint32_t ARGB;
typedef float REAL;
typedef void GpGraphics;
typedef void GpBrush;
typedef void GpSolidFill;
typedef void GpPen;
typedef void GpPath;
typedef void GpFontFamily;
typedef void GpFont;
typedef void GpStringFormat;

typedef struct { REAL X; REAL Y; } PointF;
typedef struct { REAL X; REAL Y; REAL Width; REAL Height; } RectF;
typedef struct {
    UINT32 GdiplusVersion;
    void *DebugEventCallback;
    BOOL SuppressBackgroundThread;
    BOOL SuppressExternalCodecs;
} GdiplusStartupInput;

#define ARGB_MAKE(a,r,g,b) (((ARGB)(a)<<24)|((ARGB)(r)<<16)|((ARGB)(g)<<8)|((ARGB)(b)))
#define SmoothingModeAntiAlias 4
#define PixelOffsetModeHighQuality 2
#define TextRenderingHintClearTypeGridFit 5
#define LineCapRound 2
#define LineJoinRound 2
#define FillModeAlternate 0
#define FontStyleRegular 0
#define FontStyleBold 1
#define UnitPixel 2
#define StringAlignmentNear 0
#define StringAlignmentCenter 1
#define StringAlignmentFar 2

GpStatus WINAPI GdiplusStartup(ULONG_PTR *token, const GdiplusStartupInput *input, void *output);
void     WINAPI GdiplusShutdown(ULONG_PTR token);
GpStatus WINAPI GdipCreateFromHDC(HDC hdc, GpGraphics **graphics);
GpStatus WINAPI GdipDeleteGraphics(GpGraphics *graphics);
GpStatus WINAPI GdipSetSmoothingMode(GpGraphics *graphics, int mode);
GpStatus WINAPI GdipSetPixelOffsetMode(GpGraphics *graphics, int mode);
GpStatus WINAPI GdipSetTextRenderingHint(GpGraphics *graphics, int mode);
typedef void GpLineGradient;
#define WrapModeTileFlipXY 3
GpStatus WINAPI GdipCreateLineBrush(const PointF *pt1, const PointF *pt2, ARGB color1, ARGB color2, int wrapMode, GpLineGradient **brush);

GpStatus WINAPI GdipCreateSolidFill(ARGB color, GpSolidFill **brush);
GpStatus WINAPI GdipDeleteBrush(GpBrush *brush);
GpStatus WINAPI GdipCreatePen1(ARGB color, REAL width, int unit, GpPen **pen);
GpStatus WINAPI GdipSetPenStartCap(GpPen *pen, int cap);
GpStatus WINAPI GdipSetPenEndCap(GpPen *pen, int cap);
GpStatus WINAPI GdipSetPenLineJoin(GpPen *pen, int join);
GpStatus WINAPI GdipDeletePen(GpPen *pen);
GpStatus WINAPI GdipFillEllipse(GpGraphics *g, GpBrush *b, REAL x, REAL y, REAL w, REAL h);
GpStatus WINAPI GdipDrawEllipse(GpGraphics *g, GpPen *p, REAL x, REAL y, REAL w, REAL h);
GpStatus WINAPI GdipFillRectangle(GpGraphics *g, GpBrush *b, REAL x, REAL y, REAL w, REAL h);
GpStatus WINAPI GdipDrawRectangle(GpGraphics *g, GpPen *p, REAL x, REAL y, REAL w, REAL h);
GpStatus WINAPI GdipDrawLine(GpGraphics *g, GpPen *p, REAL x1, REAL y1, REAL x2, REAL y2);
GpStatus WINAPI GdipDrawLines(GpGraphics *g, GpPen *p, const PointF *pts, INT count);
GpStatus WINAPI GdipFillPolygon(GpGraphics *g, GpBrush *b, const PointF *pts, INT count, int fillMode);
GpStatus WINAPI GdipCreatePath(int fillMode, GpPath **path);
GpStatus WINAPI GdipDeletePath(GpPath *path);
GpStatus WINAPI GdipAddPathArc(GpPath *path, REAL x, REAL y, REAL w, REAL h, REAL startAngle, REAL sweepAngle);
GpStatus WINAPI GdipAddPathBezier(GpPath *path, REAL x1, REAL y1, REAL x2, REAL y2, REAL x3, REAL y3, REAL x4, REAL y4);
GpStatus WINAPI GdipClosePathFigure(GpPath *path);
GpStatus WINAPI GdipFillPath(GpGraphics *g, GpBrush *b, GpPath *path);
GpStatus WINAPI GdipDrawPath(GpGraphics *g, GpPen *p, GpPath *path);
GpStatus WINAPI GdipDrawArc(GpGraphics *g, GpPen *p, REAL x, REAL y, REAL w, REAL h, REAL startAngle, REAL sweepAngle);
GpStatus WINAPI GdipCreateFontFamilyFromName(const WCHAR *name, void *coll, GpFontFamily **ff);
GpStatus WINAPI GdipDeleteFontFamily(GpFontFamily *ff);
GpStatus WINAPI GdipCreateFont(const GpFontFamily *ff, REAL emSize, INT style, int unit, GpFont **font);
GpStatus WINAPI GdipDeleteFont(GpFont *font);
GpStatus WINAPI GdipCreateStringFormat(INT attr, LANGID lang, GpStringFormat **fmt);
GpStatus WINAPI GdipDeleteStringFormat(GpStringFormat *fmt);
GpStatus WINAPI GdipSetStringFormatAlign(GpStringFormat *fmt, int align);
GpStatus WINAPI GdipSetStringFormatLineAlign(GpStringFormat *fmt, int align);
GpStatus WINAPI GdipDrawString(GpGraphics *g, const WCHAR *str, INT len, const GpFont *font,
                               const RectF *layoutRect, const GpStringFormat *fmt, const GpBrush *brush);

static ULONG_PTR g_gdip_token = 0;

static void enable_dark_menus(void) {
    HMODULE ux = LoadLibraryW(L"uxtheme.dll");
    if (!ux) return;
    typedef int (WINAPI *SetPreferredAppModeFn)(int);
    typedef void (WINAPI *FlushMenuThemesFn)(void);
    SetPreferredAppModeFn set_mode = (SetPreferredAppModeFn)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    FlushMenuThemesFn flush_menus = (FlushMenuThemesFn)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    if (set_mode) set_mode(2); // ForceDark
    if (flush_menus) flush_menus();
}

// Events returned to Blood
enum {
    EV_NONE = 0,
    EV_QUIT = 1,
    EV_PLAY_PAUSE = 2,
    EV_PREV = 3,
    EV_NEXT = 4,
    EV_SHUFFLE = 5,
    EV_REPEAT = 6,
    EV_RTX = 7,
    EV_MUTE = 8,
    EV_FULLSCREEN = 9,
    EV_OPEN_FILE = 10,
    EV_LOAD_AUDIO = 11,
    EV_LOAD_SUB = 12,
    EV_TOGGLE_SUB = 13,
    EV_AUDIO_DELAY_PLUS = 14,
    EV_AUDIO_DELAY_MINUS = 15,
    EV_AUDIO_DELAY_RESET = 16,
    EV_SEEK_BACK = 17,
    EV_SEEK_FWD = 18,
    EV_VOL_UP = 19,
    EV_VOL_DOWN = 20,
    EV_EOF = 21,
    EV_DROPPED_FILE = 22,
    EV_STOP = 23,
    EV_SPEED_SLOWER = 24,
    EV_SPEED_NORMAL = 25,
    EV_SPEED_FASTER = 26,
    EV_ASPECT_CYCLE = 27,
    EV_ONTOP = 28,
    EV_ABOUT = 29,
    EV_SETTINGS = 30,
};

enum {
    CMD_OPEN = 1001,
    CMD_LOAD_AUDIO = 1002,
    CMD_LOAD_SUB = 1003,
    CMD_PLAY_PAUSE = 1004,
    CMD_STOP = 1005,
    CMD_PREV = 1006,
    CMD_NEXT = 1007,
    CMD_SHUFFLE = 1008,
    CMD_REPEAT = 1009,
    CMD_SPEED_SLOWER = 1010,
    CMD_SPEED_NORMAL = 1011,
    CMD_SPEED_FASTER = 1012,
    CMD_MUTE = 1013,
    CMD_AUDIO_DELAY_PLUS = 1014,
    CMD_AUDIO_DELAY_MINUS = 1015,
    CMD_AUDIO_DELAY_RESET = 1016,
    CMD_TOGGLE_SUB = 1017,
    CMD_ASPECT = 1018,
    CMD_RTX = 1019,
    CMD_FULLSCREEN = 1020,
    CMD_ONTOP = 1021,
    CMD_ABOUT = 1022,
    CMD_EXIT = 1023,
    CMD_SETTINGS = 1024,
    CMD_SPEAKER_AUTO = 1100,
    CMD_SPEAKER_MONO = 1101,
    CMD_SPEAKER_STEREO = 1102,
    CMD_SPEAKER_21 = 1103,
    CMD_SPEAKER_51 = 1104,
    CMD_SPEAKER_71 = 1105,
    CMD_AUDIO_TRACK_BASE = 2000,
    CMD_SUB_TRACK_BASE = 3000,
};

#define TITLE_HEIGHT 38
#define BAR_HEIGHT 86
#define MAX_EVENTS 64

typedef struct { int32_t kind; int64_t arg; } EvItem;

static HWND g_hwnd = NULL;
static HWND g_video_hwnd = NULL;
static mpv_handle *g_mpv = NULL;
static int g_running = 1;
static int g_fullscreen = 0;
static int g_ontop = 0;
static WINDOWPLACEMENT g_prev_wp = { sizeof(WINDOWPLACEMENT) };
static DWORD g_prev_style = 0;

static int g_playing = 0;
static int g_has_media = 0;
static int g_audio_mode = 0;
static int g_has_cover_art = 0;
static wchar_t g_track_title[256] = L"";
static wchar_t g_track_artist[256] = L"Bloody Audio";
static int g_muted = 0;
static int g_shuffle = 0;
static int g_repeat = 0;
static int g_rtx = 0;
static int g_speaker_mode = 2;
static int g_lang_es = 1; // 1 = Spanish, 0 = English
static int g_hwdec = 1;   // 1 = auto-safe, 0 = no
static int g_sub_size = 1;  // 0=Small(0.75), 1=Normal(1.0), 2=Large(1.3), 3=XL(1.6)
static int g_seek_idx = 1;  // 0=3s, 1=5s, 2=10s, 3=30s
static int g_normalizer = 0; // 0=OFF, 1=ON
static double g_pos = 0.0;

static const wchar_t *TW(const wchar_t *es, const wchar_t *en) {
    return g_lang_es ? es : en;
}

static HWND g_settings_hwnd = NULL;
static int g_set_hover = -1;
static RECT g_set_rows[9]; // 8 rows + Close

// About & Auto-Updater window state
#define BP_VERSION "0.2.0"
static HWND g_about_hwnd = NULL;
static int g_about_hover = -1;
static RECT g_about_btns[3]; // Check, Install, Close
static int g_upd_state = 0;  // 0=idle, 1=checking, 2=uptodate, 3=available, 4=downloading, 5=err
static wchar_t g_upd_msg[160] = L"";
static char g_upd_url[512] = "";
static int64_t g_upd_total = 0;
static double g_upd_prog = 0.0;
static double g_dur = 0.0;
static double g_vol = 100.0;
static int g_bar_visible = 1;
static int g_dragging_seek = 0;
static int g_dragging_vol = 0;
static int g_hover_btn = -1;
static int g_pressed_btn = -1;
static DWORD g_last_mouse_move = 0;
static int g_cursor_hidden = 0;

// Audio Sync dialog state
static HWND g_sync_hwnd = NULL;
static int g_audio_delay_ms = 0;
static int g_sync_dragging = 0;
static int g_sync_drag_start_x = 0;
static int g_sync_drag_start_ms = 0;
static int g_sync_hover = -1;
static int g_sync_testing = 0;
static DWORD g_sync_test_start = 0;
static int g_sync_beeped_cycle = -1;
static RECT g_sync_wave_rect;
static RECT g_sync_btns[7]; // -100,-50,0,+50,+100,Test,Close
static unsigned char g_beep_wav[44 + 1764]; // 40ms 44.1kHz 16-bit mono sine click

static void init_beep_wav(void) {
    const uint32_t sr = 44100;
    const uint32_t samples = 882; // 20ms crisp click/beep
    const uint32_t data_bytes = samples * 2;
    const uint32_t riff_size = 36 + data_bytes;
    unsigned char *p = g_beep_wav;
    memcpy(p, "RIFF", 4); memcpy(p + 4, &riff_size, 4); memcpy(p + 8, "WAVEfmt ", 8);
    uint32_t fmt_sz = 16; uint16_t pcm = 1, ch = 1, ba = 2, bps = 16; uint32_t br = sr * 2;
    memcpy(p + 16, &fmt_sz, 4); memcpy(p + 20, &pcm, 2); memcpy(p + 22, &ch, 2);
    memcpy(p + 24, &sr, 4); memcpy(p + 28, &br, 4); memcpy(p + 32, &ba, 2); memcpy(p + 34, &bps, 2);
    memcpy(p + 36, "data", 4); memcpy(p + 40, &data_bytes, 4);
    int16_t *out = (int16_t *)(p + 44);
    for (uint32_t i = 0; i < samples; i++) {
        double t = (double)i / (double)sr;
        double env = 1.0 - ((double)i / (double)samples);
        out[i] = (int16_t)(sin(2.0 * 3.14159265 * 880.0 * t) * env * 14000.0);
    }
}

static void save_config(void) {
    wchar_t dir[MAX_PATH];
    if (GetEnvironmentVariableW(L"APPDATA", dir, MAX_PATH) == 0) return;
    wcscat_s(dir, MAX_PATH, L"\\BloodPlayer");
    CreateDirectoryW(dir, NULL);
    wchar_t path[MAX_PATH];
    swprintf(path, MAX_PATH, L"%s\\config.ini", dir);
    FILE *f = _wfopen(path, L"w");
    if (!f) return;
    fprintf(f, "volume=%.0f\nrtx=%d\nspeaker=%d\nlang=%d\nhwdec=%d\nsub_size=%d\nseek_idx=%d\nnormalizer=%d\n",
            g_vol, g_rtx, g_speaker_mode, g_lang_es, g_hwdec, g_sub_size, g_seek_idx, g_normalizer);
    fclose(f);
}

static void load_config(void) {
    g_lang_es = (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH) ? 1 : 0;
    wchar_t dir[MAX_PATH];
    if (GetEnvironmentVariableW(L"APPDATA", dir, MAX_PATH) == 0) return;
    wchar_t path[MAX_PATH];
    swprintf(path, MAX_PATH, L"%s\\BloodPlayer\\config.ini", dir);
    FILE *f = _wfopen(path, L"r");
    if (!f) return;
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        double v = 0; int iv = 0;
        if (sscanf(line, "volume=%lf", &v) == 1 && v >= 0 && v <= 100) g_vol = v;
        else if (sscanf(line, "rtx=%d", &iv) == 1) g_rtx = iv ? 1 : 0;
        else if (sscanf(line, "speaker=%d", &iv) == 1 && iv >= 0 && iv <= 5) g_speaker_mode = iv;
        else if (sscanf(line, "lang=%d", &iv) == 1) g_lang_es = iv ? 1 : 0;
        else if (sscanf(line, "hwdec=%d", &iv) == 1) g_hwdec = iv ? 1 : 0;
        else if (sscanf(line, "sub_size=%d", &iv) == 1 && iv >= 0 && iv <= 3) g_sub_size = iv;
        else if (sscanf(line, "seek_idx=%d", &iv) == 1 && iv >= 0 && iv <= 3) g_seek_idx = iv;
        else if (sscanf(line, "normalizer=%d", &iv) == 1) g_normalizer = iv ? 1 : 0;
    }
    fclose(f);
}

static void apply_sub_size(void) {
    if (!g_mpv) return;
    const double scales[4] = { 0.75, 1.0, 1.3, 1.6 };
    double sc = scales[g_sub_size];
    mpv_set_property(g_mpv, "sub-scale", MPV_FORMAT_DOUBLE, &sc);
}

static void apply_audio_chain(int reload_ao) {
    if (!g_mpv) return;
    const char *spk_names[6] = { "auto-safe", "mono", "stereo", "2.1", "5.1", "7.1" };
    const char *lavfi_ch[6]  = { "", "aformat=channel_layouts=mono", "aformat=channel_layouts=stereo",
                                 "aformat=channel_layouts=2.1", "aformat=channel_layouts=5.1",
                                 "aformat=channel_layouts=7.1" };
    mpv_set_property_string(g_mpv, "audio-channels", spk_names[g_speaker_mode]);

    char af[256] = {0};
    const char *ch_f = lavfi_ch[g_speaker_mode];
    if (ch_f[0] != 0 && g_normalizer) {
        snprintf(af, sizeof(af), "lavfi=[%s,dynaudnorm=f=150:g=15]", ch_f);
    } else if (ch_f[0] != 0) {
        snprintf(af, sizeof(af), "lavfi=[%s]", ch_f);
    } else if (g_normalizer) {
        snprintf(af, sizeof(af), "lavfi=[dynaudnorm=f=150:g=15]");
    }
    mpv_set_property_string(g_mpv, "af", af);
    if (reload_ao) {
        const char *args[] = { "ao-reload", NULL };
        mpv_command(g_mpv, args);
    }
}

static void apply_normalizer(void) {
    apply_audio_chain(0);
}

static void set_speaker_mode(int mode) {
    g_speaker_mode = mode;
    apply_audio_chain(1);
    save_config();
    const char *labels_es[6] = { "Modo de salida: Auto", "Modo de salida: Mono", "Modo de salida: Estereo",
                                 "Modo de salida: 2.1", "Modo de salida: 5.1 Envolvente", "Modo de salida: 7.1 Envolvente" };
    const char *labels_en[6] = { "Output Mode: Auto", "Output Mode: Mono", "Output Mode: Stereo",
                                 "Output Mode: 2.1", "Output Mode: 5.1 Surround", "Output Mode: 7.1 Surround" };
    if (g_mpv) {
        const char *msg = g_lang_es ? labels_es[mode] : labels_en[mode];
        const char *args[] = { "show-text", msg, "2000", NULL };
        mpv_command(g_mpv, args);
    }
}

void rvp_seek_step(int32_t dir) {
    if (!g_mpv) return;
    const int secs[4] = { 3, 5, 10, 30 };
    int s = secs[g_seek_idx] * (dir < 0 ? -1 : 1);
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", s);
    const char *args[] = { "seek", buf, "relative", NULL };
    mpv_command(g_mpv, args);
}

static void set_audio_delay_ms(int ms) {
    if (ms < -2000) ms = -2000;
    if (ms > 2000) ms = 2000;
    g_audio_delay_ms = ms;
    if (g_mpv) {
        double sec = (double)ms / 1000.0;
        mpv_set_property(g_mpv, "audio-delay", MPV_FORMAT_DOUBLE, &sec);
    }
    if (g_sync_hwnd) InvalidateRect(g_sync_hwnd, NULL, FALSE);
}

static EvItem g_ev_q[MAX_EVENTS];
static int g_ev_head = 0;
static int g_ev_tail = 0;
static char g_last_path[4096] = {0};

enum {
    BTN_SHUFFLE = 0,
    BTN_PREV,
    BTN_PLAY,
    BTN_NEXT,
    BTN_REPEAT,
    BTN_RTX,
    BTN_AUDIO,
    BTN_SUBS,
    BTN_MUTE,
    BTN_WIN_MIN,
    BTN_WIN_MAX,
    BTN_WIN_CLOSE,
    BTN_COUNT
};
static RECT g_btn_rects[BTN_COUNT];
static RECT g_seek_rect;
static RECT g_vol_rect;

static void push_event(int32_t kind, int64_t arg) {
    int next = (g_ev_tail + 1) % MAX_EVENTS;
    if (next == g_ev_head) return;
    g_ev_q[g_ev_tail].kind = kind;
    g_ev_q[g_ev_tail].arg = arg;
    g_ev_tail = next;
}

static int current_title_h(void) {
    return g_fullscreen ? 0 : TITLE_HEIGHT;
}

static void compute_layout(int w, int h) {
    int th = current_title_h();
    // Title bar window buttons
    if (th > 0) {
        g_btn_rects[BTN_WIN_CLOSE] = (RECT){ w - 46, 0, w, th };
        g_btn_rects[BTN_WIN_MAX]   = (RECT){ w - 92, 0, w - 46, th };
        g_btn_rects[BTN_WIN_MIN]   = (RECT){ w - 138, 0, w - 92, th };
    } else {
        g_btn_rects[BTN_WIN_CLOSE] = (RECT){ 0, 0, 0, 0 };
        g_btn_rects[BTN_WIN_MAX]   = (RECT){ 0, 0, 0, 0 };
        g_btn_rects[BTN_WIN_MIN]   = (RECT){ 0, 0, 0, 0 };
    }

    if (g_audio_mode) {
        // Compact vertical Music Card layout
        int cx = w / 2;
        int seek_y = h - 164;
        g_seek_rect = (RECT){ 24, seek_y, w - 24, seek_y + 18 };

        int cy = h - 98;
        g_btn_rects[BTN_PLAY]    = (RECT){ cx - 26,  cy - 26, cx + 26,  cy + 26 };
        g_btn_rects[BTN_PREV]    = (RECT){ cx - 78,  cy - 17, cx - 44,  cy + 17 };
        g_btn_rects[BTN_NEXT]    = (RECT){ cx + 44,  cy - 17, cx + 78,  cy + 17 };
        g_btn_rects[BTN_SHUFFLE] = (RECT){ cx - 126, cy - 17, cx - 92,  cy + 17 };
        g_btn_rects[BTN_REPEAT]  = (RECT){ cx + 92,  cy - 17, cx + 126, cy + 17 };

        int by = h - 46;
        g_vol_rect             = (RECT){ cx - 72, by + 5, cx + 72, by + 21 };
        g_btn_rects[BTN_MUTE]  = (RECT){ cx - 102, by, cx - 76, by + 26 };
        g_btn_rects[BTN_AUDIO] = (RECT){ 0, 0, 0, 0 };
        g_btn_rects[BTN_RTX]   = (RECT){ 0, 0, 0, 0 };
        g_btn_rects[BTN_SUBS]  = (RECT){ 0, 0, 0, 0 };
        return;
    }

    int bar_y = h - BAR_HEIGHT;
    g_seek_rect = (RECT){ 20, bar_y + 8, w - 186, bar_y + 24 };
    g_btn_rects[BTN_MUTE] = (RECT){ w - 174, bar_y + 4, w - 146, bar_y + 28 };
    g_vol_rect  = (RECT){ w - 138, bar_y + 8, w - 20, bar_y + 24 };

    int cx = w / 2;
    int cy = bar_y + 54;
    g_btn_rects[BTN_PLAY]    = (RECT){ cx - 22,  cy - 22, cx + 22,  cy + 22 };
    g_btn_rects[BTN_PREV]    = (RECT){ cx - 68,  cy - 17, cx - 34,  cy + 17 };
    g_btn_rects[BTN_NEXT]    = (RECT){ cx + 34,  cy - 17, cx + 68,  cy + 17 };
    g_btn_rects[BTN_SHUFFLE] = (RECT){ cx - 110, cy - 17, cx - 76,  cy + 17 };
    g_btn_rects[BTN_REPEAT]  = (RECT){ cx + 76,  cy - 17, cx + 110, cy + 17 };

    int ry = bar_y + 40;
    g_btn_rects[BTN_SUBS]  = (RECT){ w - 98,  ry, w - 20,  ry + 28 };
    g_btn_rects[BTN_AUDIO] = (RECT){ w - 190, ry, w - 106, ry + 28 };
    g_btn_rects[BTN_RTX]   = (RECT){ w - 264, ry, w - 198, ry + 28 };
}

static void layout_children(void) {
    if (!g_hwnd || !g_video_hwnd) return;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    compute_layout(w, h);
    int th = current_title_h();
    int bh = g_bar_visible ? BAR_HEIGHT : 0;
    int vid_h = h - th - bh;
    if (vid_h < 1) vid_h = 1;
    if (g_has_media && !g_audio_mode) {
        SetWindowRgn(g_video_hwnd, NULL, FALSE);
        SetWindowPos(g_video_hwnd, NULL, 0, th, w, vid_h, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else if (g_has_media && g_audio_mode && g_has_cover_art) {
        int art_sz = w - 84;
        if (art_sz > h - th - 260) art_sz = h - th - 260;
        if (art_sz < 140) art_sz = 140;
        int ax = (w - art_sz) / 2;
        int ay = th + 20;
        int inner = art_sz - 2;
        HRGN rgn = CreateRoundRectRgn(0, 0, inner + 1, inner + 1, 22, 22);
        SetWindowRgn(g_video_hwnd, rgn, TRUE);
        SetWindowPos(g_video_hwnd, NULL, ax + 1, ay + 1, inner, inner, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else {
        SetWindowRgn(g_video_hwnd, NULL, FALSE);
        SetWindowPos(g_video_hwnd, NULL, 0, th, 1, 1, SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void set_fullscreen(int enable) {
    if (!g_hwnd || g_fullscreen == enable) return;
    g_fullscreen = enable;
    if (enable) {
        g_prev_style = (DWORD)GetWindowLongPtrW(g_hwnd, GWL_STYLE);
        GetWindowPlacement(g_hwnd, &g_prev_wp);
        HMONITOR mon = MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = { sizeof(MONITORINFO) };
        GetMonitorInfoW(mon, &mi);
        int x = mi.rcMonitor.left;
        int y = mi.rcMonitor.top;
        int w = mi.rcMonitor.right - mi.rcMonitor.left;
        int h = mi.rcMonitor.bottom - mi.rcMonitor.top;
        SetWindowLongPtrW(g_hwnd, GWL_STYLE, (g_prev_style & ~WS_OVERLAPPEDWINDOW) | WS_POPUP | WS_BORDER | WS_VISIBLE);
        SetWindowPos(g_hwnd, HWND_TOP, x, y, w, h + 1, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_bar_visible = 0;
    } else {
        SetWindowLongPtrW(g_hwnd, GWL_STYLE, g_prev_style);
        SetWindowPlacement(g_hwnd, &g_prev_wp);
        SetWindowPos(g_hwnd, g_ontop ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_bar_visible = 1;
    }
    layout_children();
}

static void format_time(double secs, wchar_t *buf, size_t n) {
    if (secs < 0 || !isfinite(secs)) secs = 0;
    int s = (int)secs;
    int h = s / 3600;
    int m = (s % 3600) / 60;
    int sec = s % 60;
    swprintf(buf, n, L"%02d:%02d:%02d", h, m, sec);
}

static void format_time_short(double secs, wchar_t *buf, size_t n) {
    if (secs < 0 || !isfinite(secs)) secs = 0;
    int s = (int)secs;
    int h = s / 3600;
    int m = (s % 3600) / 60;
    int sec = s % 60;
    if (h > 0) swprintf(buf, n, L"%d:%02d:%02d", h, m, sec);
    else swprintf(buf, n, L"%02d:%02d", m, sec);
}

static GpPen *make_pen(ARGB color, REAL width);
static void gp_round_rect(GpGraphics *g, REAL x, REAL y, REAL w, REAL h, REAL r, ARGB fill, ARGB border, REAL bw);
static void gp_circle(GpGraphics *g, REAL cx, REAL cy, REAL rad, ARGB fill, ARGB border, REAL bw);

static void draw_audio_diamond_art(GpGraphics *g, REAL ax, REAL ay, REAL aw, REAL ah) {
    gp_round_rect(g, ax, ay, aw, ah, 12.0f, ARGB_MAKE(255, 13, 11, 15), ARGB_MAKE(255, 52, 42, 50), 1.2f);

    REAL cx = ax + aw * 0.5f;
    REAL cy = ay + ah * 0.5f;
    DWORD now = GetTickCount();
    double tsec = (double)now / 1000.0;

    // Symmetric crimson spectrum bars radiating to left & right of diamond
    int side_bars = 11;
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 0; i < side_bars; i++) {
            REAL bx = cx + (REAL)side * (48.0f + i * 5.8f);
            if (bx < ax + 12.0f || bx > ax + aw - 12.0f) continue;
            double falloff = 1.0 - ((double)i / (double)side_bars) * 0.78;
            double wave = g_playing
                ? (0.35 + 0.65 * fabs(sin(tsec * (4.5 + (i % 4) * 1.1) + i * 0.7 * side)))
                : (0.28 + 0.45 * fabs(sin(i * 0.85 + 0.6)));
            REAL hh = (REAL)(falloff * wave * 34.0);
            if (hh < 2.5f) hh = 2.5f;
            int alpha = (int)(110 + falloff * 135);
            gp_round_rect(g, bx - 1.3f, cy - hh, 2.6f, hh * 2.0f, 1.3f,
                          ARGB_MAKE(alpha, 224, 24, 56), 0, 0);
        }
    }

    // Faceted Ruby Diamond (center)
    REAL s = 46.0f;
    PointF pTopL = { cx - s * 0.55f, cy - s * 0.58f };
    PointF pTopR = { cx + s * 0.55f, cy - s * 0.58f };
    PointF pMidL = { cx - s * 0.96f, cy - s * 0.12f };
    PointF pMidR = { cx + s * 0.96f, cy - s * 0.12f };
    PointF pMidC = { cx, cy - s * 0.12f };
    PointF pBot  = { cx, cy + s * 0.94f };

    PointF crown[4] = { pTopL, pTopR, pMidR, pMidL };
    PointF leftF[3] = { pMidL, pMidC, pBot };
    PointF rightF[3] = { pMidC, pMidR, pBot };
    PointF topMid[3] = { pTopL, pTopR, pMidC };

    GpSolidFill *b1 = NULL, *b2 = NULL, *b3 = NULL, *b4 = NULL;
    GdipCreateSolidFill(ARGB_MAKE(255, 220, 22, 54), &b1);
    GdipCreateSolidFill(ARGB_MAKE(255, 178, 14, 42), &b2);
    GdipCreateSolidFill(ARGB_MAKE(255, 128, 8, 28), &b3);
    GdipCreateSolidFill(ARGB_MAKE(255, 246, 56, 86), &b4);

    GdipFillPolygon(g, b1, crown, 4, FillModeAlternate);
    GdipFillPolygon(g, b2, leftF, 3, FillModeAlternate);
    GdipFillPolygon(g, b3, rightF, 3, FillModeAlternate);
    GdipFillPolygon(g, b4, topMid, 3, FillModeAlternate);
    GdipDeleteBrush(b1); GdipDeleteBrush(b2); GdipDeleteBrush(b3); GdipDeleteBrush(b4);

    GpPen *hi = make_pen(ARGB_MAKE(165, 255, 154, 172), 1.2f);
    GdipDrawLine(g, hi, pTopL.X, pTopL.Y, pTopR.X, pTopR.Y);
    GdipDrawLine(g, hi, pMidL.X, pMidL.Y, pMidR.X, pMidR.Y);
    GdipDrawLine(g, hi, pTopL.X, pTopL.Y, pMidC.X, pMidC.Y);
    GdipDrawLine(g, hi, pTopR.X, pTopR.Y, pMidC.X, pMidC.Y);
    GdipDrawLine(g, hi, pMidC.X, pMidC.Y, pBot.X, pBot.Y);
    GdipDeletePen(hi);

    // Sleek musical note overlaid on right-center of diamond
    GpPen *np = make_pen(ARGB_MAKE(245, 255, 225, 230), 3.4f);
    GdipDrawLine(g, np, cx + 16.0f, cy - 34.0f, cx + 16.0f, cy + 6.0f);
    PointF flag[3] = { { cx + 16.0f, cy - 34.0f }, { cx + 30.0f, cy - 22.0f }, { cx + 26.0f, cy - 8.0f } };
    GdipDrawLines(g, np, flag, 3);
    GdipDeletePen(np);
    gp_circle(g, cx + 8.0f, cy + 8.0f, 8.5f, ARGB_MAKE(245, 255, 225, 230), ARGB_MAKE(255, 214, 16, 48), 1.5f);
}

// ===== GDI+ Drawing Primitives =====

static GpPen *make_pen(ARGB color, REAL width) {
    GpPen *p = NULL;
    GdipCreatePen1(color, width, UnitPixel, &p);
    if (p) {
        GdipSetPenStartCap(p, LineCapRound);
        GdipSetPenEndCap(p, LineCapRound);
        GdipSetPenLineJoin(p, LineJoinRound);
    }
    return p;
}

static void gp_round_rect(GpGraphics *g, REAL x, REAL y, REAL w, REAL h, REAL r, ARGB fill, ARGB border, REAL bw) {
    if (r * 2 > w) r = w * 0.5f;
    if (r * 2 > h) r = h * 0.5f;
    GpPath *path = NULL;
    GdipCreatePath(FillModeAlternate, &path);
    REAL d = r * 2.0f;
    GdipAddPathArc(path, x, y, d, d, 180.0f, 90.0f);
    GdipAddPathArc(path, x + w - d, y, d, d, 270.0f, 90.0f);
    GdipAddPathArc(path, x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    GdipAddPathArc(path, x, y + h - d, d, d, 90.0f, 90.0f);
    GdipClosePathFigure(path);
    if ((fill >> 24) > 0) {
        GpSolidFill *br = NULL;
        GdipCreateSolidFill(fill, &br);
        GdipFillPath(g, br, path);
        GdipDeleteBrush(br);
    }
    if ((border >> 24) > 0 && bw > 0.0f) {
        GpPen *pen = make_pen(border, bw);
        GdipDrawPath(g, pen, path);
        GdipDeletePen(pen);
    }
    GdipDeletePath(path);
}

static void gp_circle(GpGraphics *g, REAL cx, REAL cy, REAL rad, ARGB fill, ARGB border, REAL bw) {
    if ((fill >> 24) > 0) {
        GpSolidFill *br = NULL;
        GdipCreateSolidFill(fill, &br);
        GdipFillEllipse(g, br, cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
        GdipDeleteBrush(br);
    }
    if ((border >> 24) > 0 && bw > 0.0f) {
        GpPen *pen = make_pen(border, bw);
        GdipDrawEllipse(g, pen, cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
        GdipDeletePen(pen);
    }
}

static void gp_glow_circle(GpGraphics *g, REAL cx, REAL cy, REAL base_r, int rings, uint8_t r, uint8_t gr, uint8_t b, int max_a) {
    for (int i = rings; i >= 1; i--) {
        REAL rad = base_r + i * 2.6f;
        int a = (max_a * (rings + 1 - i)) / (rings * 2);
        gp_circle(g, cx, cy, rad, ARGB_MAKE(a, r, gr, b), 0, 0);
    }
}

static void gp_text(GpGraphics *g, const wchar_t *txt, GpFont *font, RectF r, int align, ARGB col) {
    GpStringFormat *fmt = NULL;
    GpSolidFill *br = NULL;
    GdipCreateStringFormat(0x1000, 0, &fmt); // StringFormatFlagsNoWrap
    GdipSetStringFormatAlign(fmt, align);
    GdipSetStringFormatLineAlign(fmt, StringAlignmentCenter);
    GdipCreateSolidFill(col, &br);
    GdipDrawString(g, txt, -1, font, &r, fmt, br);
    GdipDeleteBrush(br);
    GdipDeleteStringFormat(fmt);
}

#define IX(v) (ox + ((v) / 24.0f) * sz)
#define IY(v) (oy + ((v) / 24.0f) * sz)

static void draw_ruby_crystal_mark(GpGraphics *g, REAL cx, REAL cy, REAL s) {
    PointF pTop = { cx - s * 0.58f, cy - s * 0.86f };
    PointF pBot = { cx - s * 0.58f, cy + s * 0.86f };
    PointF pTip = { cx + s * 0.92f, cy };
    PointF pMid = { cx - s * 0.08f, cy };
    PointF pInT = { cx - s * 0.34f, cy - s * 0.36f };
    PointF pInB = { cx - s * 0.34f, cy + s * 0.36f };

    PointF f1[3] = { pTop, pTip, pMid };
    PointF f2[3] = { pBot, pTip, pMid };
    PointF f3[3] = { pTop, pMid, pBot };
    PointF f4[3] = { pTop, pInT, pMid };
    PointF f5[3] = { pBot, pInB, pMid };

    GpSolidFill *b1 = NULL, *b2 = NULL, *b3 = NULL, *b4 = NULL, *b5 = NULL;
    GdipCreateSolidFill(ARGB_MAKE(255, 205, 16, 46), &b1);
    GdipCreateSolidFill(ARGB_MAKE(255, 132, 6, 28), &b2);
    GdipCreateSolidFill(ARGB_MAKE(255, 168, 12, 38), &b3);
    GdipCreateSolidFill(ARGB_MAKE(255, 248, 62, 92), &b4);
    GdipCreateSolidFill(ARGB_MAKE(255, 228, 28, 62), &b5);

    GdipFillPolygon(g, b1, f1, 3, FillModeAlternate);
    GdipFillPolygon(g, b2, f2, 3, FillModeAlternate);
    GdipFillPolygon(g, b3, f3, 3, FillModeAlternate);
    GdipFillPolygon(g, b4, f4, 3, FillModeAlternate);
    GdipFillPolygon(g, b5, f5, 3, FillModeAlternate);

    GdipDeleteBrush(b1); GdipDeleteBrush(b2); GdipDeleteBrush(b3);
    GdipDeleteBrush(b4); GdipDeleteBrush(b5);

    REAL sw = s > 20.0f ? 1.3f : 0.8f;
    GpPen *hi = make_pen(ARGB_MAKE(165, 255, 150, 168), sw);
    GpPen *ed = make_pen(ARGB_MAKE(90, 255, 90, 118), sw * 0.8f);
    GdipDrawLine(g, hi, pTop.X, pTop.Y, pMid.X, pMid.Y);
    GdipDrawLine(g, hi, pMid.X, pMid.Y, pTip.X, pTip.Y);
    GdipDrawLine(g, ed, pTop.X, pTop.Y, pTip.X, pTip.Y);
    GdipDrawLine(g, ed, pTop.X, pTop.Y, pBot.X, pBot.Y);
    GdipDrawLine(g, ed, pBot.X, pBot.Y, pMid.X, pMid.Y);
    GdipDeletePen(hi);
    GdipDeletePen(ed);
}

static void draw_icon_play(GpGraphics *g, REAL cx, REAL cy, REAL sz, ARGB col) {
    // Optically centered play triangle around (cx, cy)
    REAL r = sz * 0.38f;
    PointF pts[3] = {
        { cx - r * 0.68f, cy - r * 0.92f },
        { cx + r * 0.98f, cy },
        { cx - r * 0.68f, cy + r * 0.92f }
    };
    GpSolidFill *br = NULL;
    GdipCreateSolidFill(col, &br);
    GdipFillPolygon(g, br, pts, 3, FillModeAlternate);
    GdipDeleteBrush(br);
}

static void draw_icon_pause(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    gp_round_rect(g, IX(7.0f), IY(5.2f), (3.6f / 24.0f) * sz, (13.6f / 24.0f) * sz, 1.4f, col, 0, 0);
    gp_round_rect(g, IX(13.4f), IY(5.2f), (3.6f / 24.0f) * sz, (13.6f / 24.0f) * sz, 1.4f, col, 0, 0);
}

static void draw_icon_prev(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    PointF pts[3] = { { IX(17.8f), IY(6.5f) }, { IX(10.2f), IY(12.0f) }, { IX(17.8f), IY(17.5f) } };
    GpSolidFill *br = NULL;
    GdipCreateSolidFill(col, &br);
    GdipFillPolygon(g, br, pts, 3, FillModeAlternate);
    GdipDeleteBrush(br);
    GpPen *p = make_pen(col, 2.0f);
    GdipDrawLine(g, p, IX(6.8f), IY(6.5f), IX(6.8f), IY(17.5f));
    GdipDeletePen(p);
}

static void draw_icon_next(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    PointF pts[3] = { { IX(6.2f), IY(6.5f) }, { IX(13.8f), IY(12.0f) }, { IX(6.2f), IY(17.5f) } };
    GpSolidFill *br = NULL;
    GdipCreateSolidFill(col, &br);
    GdipFillPolygon(g, br, pts, 3, FillModeAlternate);
    GdipDeleteBrush(br);
    GpPen *p = make_pen(col, 2.0f);
    GdipDrawLine(g, p, IX(17.2f), IY(6.5f), IX(17.2f), IY(17.5f));
    GdipDeletePen(p);
}

static void draw_icon_shuffle(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    GpPen *p = make_pen(col, 1.6f);
    PointF p1[4] = { { IX(4.5f), IY(7.5f) }, { IX(8.2f), IY(7.5f) }, { IX(15.2f), IY(16.5f) }, { IX(19.5f), IY(16.5f) } };
    GdipDrawLines(g, p, p1, 4);
    PointF p2[3] = { { IX(4.5f), IY(16.5f) }, { IX(8.2f), IY(16.5f) }, { IX(10.5f), IY(13.6f) } };
    GdipDrawLines(g, p, p2, 3);
    PointF p3[3] = { { IX(13.5f), IY(10.4f) }, { IX(15.2f), IY(7.5f) }, { IX(19.5f), IY(7.5f) } };
    GdipDrawLines(g, p, p3, 3);
    PointF a1[3] = { { IX(16.8f), IY(5.0f) }, { IX(19.8f), IY(7.5f) }, { IX(16.8f), IY(10.0f) } };
    GdipDrawLines(g, p, a1, 3);
    PointF a2[3] = { { IX(16.8f), IY(14.0f) }, { IX(19.8f), IY(16.5f) }, { IX(16.8f), IY(19.0f) } };
    GdipDrawLines(g, p, a2, 3);
    GdipDeletePen(p);
}

static void draw_icon_repeat(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    GpPen *p = make_pen(col, 1.6f);
    PointF top[3] = { { IX(4.5f), IY(11.0f) }, { IX(4.5f), IY(7.8f) }, { IX(19.0f), IY(7.8f) } };
    GdipDrawLines(g, p, top, 3);
    PointF a1[3] = { { IX(16.5f), IY(5.2f) }, { IX(19.5f), IY(7.8f) }, { IX(16.5f), IY(10.4f) } };
    GdipDrawLines(g, p, a1, 3);
    PointF bot[3] = { { IX(19.5f), IY(13.0f) }, { IX(19.5f), IY(16.2f) }, { IX(5.0f), IY(16.2f) } };
    GdipDrawLines(g, p, bot, 3);
    PointF a2[3] = { { IX(7.5f), IY(13.6f) }, { IX(4.5f), IY(16.2f) }, { IX(7.5f), IY(18.8f) } };
    GdipDrawLines(g, p, a2, 3);
    GdipDeletePen(p);
}

static void draw_icon_volume(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col, int muted) {
    PointF spk[6] = {
        { IX(4.0f), IY(9.5f) }, { IX(7.8f), IY(9.5f) }, { IX(12.2f), IY(5.5f) },
        { IX(12.2f), IY(18.5f) }, { IX(7.8f), IY(14.5f) }, { IX(4.0f), IY(14.5f) }
    };
    GpSolidFill *br = NULL;
    GdipCreateSolidFill(col, &br);
    GdipFillPolygon(g, br, spk, 6, FillModeAlternate);
    GdipDeleteBrush(br);
    GpPen *p = make_pen(col, 1.6f);
    if (muted) {
        GdipDrawLine(g, p, IX(15.5f), IY(9.2f), IX(20.2f), IY(14.8f));
        GdipDrawLine(g, p, IX(20.2f), IY(9.2f), IX(15.5f), IY(14.8f));
    } else {
        GdipDrawArc(g, p, IX(12.0f), IY(8.0f), (6.0f / 24.0f) * sz, (8.0f / 24.0f) * sz, -55.0f, 110.0f);
        GdipDrawArc(g, p, IX(13.0f), IY(5.2f), (8.5f / 24.0f) * sz, (13.6f / 24.0f) * sz, -55.0f, 110.0f);
    }
    GdipDeletePen(p);
}

static void draw_icon_audio_bars(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    GpPen *p = make_pen(col, 1.5f);
    GdipDrawLine(g, p, IX(4.5f),  IY(10.5f), IX(4.5f),  IY(13.5f));
    GdipDrawLine(g, p, IX(8.2f),  IY(8.0f),  IX(8.2f),  IY(16.0f));
    GdipDrawLine(g, p, IX(12.0f), IY(5.2f),  IX(12.0f), IY(18.8f));
    GdipDrawLine(g, p, IX(15.8f), IY(8.5f),  IX(15.8f), IY(15.5f));
    GdipDrawLine(g, p, IX(19.5f), IY(10.5f), IX(19.5f), IY(13.5f));
    GdipDeletePen(p);
}

static void draw_icon_subs(GpGraphics *g, REAL ox, REAL oy, REAL sz, ARGB col) {
    gp_round_rect(g, IX(3.5f), IY(5.5f), (17.0f / 24.0f) * sz, (13.0f / 24.0f) * sz, 2.2f, 0, col, 1.3f);
    GpPen *p = make_pen(col, 1.3f);
    GdipDrawLine(g, p, IX(7.0f),  IY(11.0f), IX(12.0f), IY(11.0f));
    GdipDrawLine(g, p, IX(14.5f), IY(11.0f), IX(17.0f), IY(11.0f));
    GdipDrawLine(g, p, IX(7.0f),  IY(14.5f), IX(9.5f),  IY(14.5f));
    GdipDrawLine(g, p, IX(12.0f), IY(14.5f), IX(17.0f), IY(14.5f));
    GdipDeletePen(p);
}

static void draw_ruby_crystal_logo(GpGraphics *g, int w, int top_y, int vid_h) {
    draw_ruby_crystal_mark(g, w * 0.5f, top_y + vid_h * 0.5f, 62.0f);
}

static GpFontFamily *create_font_family_fallback(const WCHAR *primary, const WCHAR *fallback) {
    GpFontFamily *ff = NULL;
    if (GdipCreateFontFamilyFromName(primary, NULL, &ff) == 0 && ff != NULL)
        return ff;
    GdipCreateFontFamilyFromName(fallback, NULL, &ff);
    return ff;
}

static void paint_window(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) { EndPaint(hwnd, &ps); return; }

    compute_layout(w, h);

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old_bmp = SelectObject(mem, bmp);

    GpGraphics *g = NULL;
    GdipCreateFromHDC(mem, &g);
    GdipSetSmoothingMode(g, SmoothingModeAntiAlias);
    GdipSetPixelOffsetMode(g, PixelOffsetModeHighQuality);
    GdipSetTextRenderingHint(g, TextRenderingHintClearTypeGridFit);

    // Deep obsidian background
    GpSolidFill *blk = NULL;
    GdipCreateSolidFill(ARGB_MAKE(255, 6, 5, 7), &blk);
    GdipFillRectangle(g, blk, 0, 0, (REAL)w, (REAL)h);
    GdipDeleteBrush(blk);

    GpFontFamily *ff_ui = create_font_family_fallback(L"Bahnschrift", L"Segoe UI");
    GpFontFamily *ff_mono = create_font_family_fallback(L"Cascadia Mono", L"Consolas");
    GpFont *f_title = NULL, *f_time = NULL, *f_dur = NULL, *f_pill = NULL;
    GdipCreateFont(ff_ui, 14.0f, FontStyleBold, UnitPixel, &f_title);
    GdipCreateFont(ff_mono, 17.0f, FontStyleRegular, UnitPixel, &f_time);
    GdipCreateFont(ff_mono, 12.5f, FontStyleRegular, UnitPixel, &f_dur);
    GdipCreateFont(ff_ui, 11.5f, FontStyleBold, UnitPixel, &f_pill);

    int th = current_title_h();
    // Custom dark crimson-obsidian title bar
    if (th > 0) {
        GpSolidFill *tbr = NULL;
        GdipCreateSolidFill(ARGB_MAKE(255, 19, 16, 19), &tbr);
        GdipFillRectangle(g, tbr, 0, 0, (REAL)w, (REAL)th);
        GdipDeleteBrush(tbr);

        GpPen *tsep = make_pen(ARGB_MAKE(255, 36, 28, 34), 1.0f);
        GdipDrawLine(g, tsep, 0, (REAL)th - 0.5f, (REAL)w, (REAL)th - 0.5f);
        GdipDeletePen(tsep);

        draw_ruby_crystal_mark(g, 21.0f, (REAL)th * 0.5f, 10.5f);
        gp_text(g, g_audio_mode ? L"Bloody Player Music" : L"Bloody Player", f_title, (RectF){ 38.0f, 0.0f, 220.0f, (REAL)th },
                StringAlignmentNear, ARGB_MAKE(255, 228, 224, 228));

        // Window control buttons: -, [], X
        const int wbtns[3] = { BTN_WIN_MIN, BTN_WIN_MAX, BTN_WIN_CLOSE };
        for (int i = 0; i < 3; i++) {
            int b = wbtns[i];
            RECT r = g_btn_rects[b];
            int hov = (g_hover_btn == b);
            if (hov) {
                GpSolidFill *hb = NULL;
                GdipCreateSolidFill(b == BTN_WIN_CLOSE ? ARGB_MAKE(255, 196, 24, 48) : ARGB_MAKE(255, 40, 34, 40), &hb);
                GdipFillRectangle(g, hb, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top));
                GdipDeleteBrush(hb);
            }
            REAL cx = (r.left + r.right) * 0.5f;
            REAL cy = (r.top + r.bottom) * 0.5f;
            GpPen *wp = make_pen(hov ? ARGB_MAKE(255, 255, 255, 255) : ARGB_MAKE(255, 195, 190, 196), 1.2f);
            if (b == BTN_WIN_MIN) {
                GdipDrawLine(g, wp, cx - 5.0f, cy, cx + 5.0f, cy);
            } else if (b == BTN_WIN_MAX) {
                GdipDrawRectangle(g, wp, cx - 4.5f, cy - 4.5f, 9.0f, 9.0f);
            } else {
                GdipDrawLine(g, wp, cx - 4.5f, cy - 4.5f, cx + 4.5f, cy + 4.5f);
                GdipDrawLine(g, wp, cx + 4.5f, cy - 4.5f, cx - 4.5f, cy + 4.5f);
            }
            GdipDeletePen(wp);
        }
    }

    if (g_audio_mode) {
        // ===== Compact Audio Mode Card UI (centered title, no heart button) =====
        GpSolidFill *card_bg = NULL;
        GdipCreateSolidFill(ARGB_MAKE(255, 21, 18, 22), &card_bg);
        GdipFillRectangle(g, card_bg, 0, (REAL)th, (REAL)w, (REAL)(h - th));
        GdipDeleteBrush(card_bg);

        // Centered square ruby diamond + animated waveform art card
        int art_sz = w - 84;
        if (art_sz > h - th - 260) art_sz = h - th - 260;
        if (art_sz < 140) art_sz = 140;
        REAL ax = ((REAL)w - (REAL)art_sz) * 0.5f;
        REAL ay = (REAL)th + 20.0f;
        if (g_has_cover_art) {
            gp_round_rect(g, ax, ay, (REAL)art_sz, (REAL)art_sz, 12.0f,
                          ARGB_MAKE(255, 13, 11, 15), ARGB_MAKE(255, 52, 42, 50), 1.2f);
        } else {
            draw_audio_diamond_art(g, ax, ay, (REAL)art_sz, (REAL)art_sz);
        }

        // Centered Song Title & Artist (NO like/heart button)
        GpFont *f_song = NULL, *f_art = NULL;
        GdipCreateFont(ff_ui, 19.0f, FontStyleBold, UnitPixel, &f_song);
        GdipCreateFont(ff_ui, 13.0f, FontStyleRegular, UnitPixel, &f_art);
        REAL ty = ay + (REAL)art_sz + 18.0f;
        const wchar_t *show_title = g_track_title[0] ? g_track_title : L"Bloody Audio";
        const wchar_t *show_artist = g_track_artist[0] ? g_track_artist : L"Bloody Audio";
        gp_text(g, show_title, f_song, (RectF){ 20.0f, ty, (REAL)(w - 40), 26.0f },
                StringAlignmentCenter, ARGB_MAKE(255, 244, 240, 246));
        gp_text(g, show_artist, f_art, (RectF){ 20.0f, ty + 24.0f, (REAL)(w - 40), 20.0f },
                StringAlignmentCenter, ARGB_MAKE(255, 146, 138, 152));
        GdipDeleteFont(f_song);
        GdipDeleteFont(f_art);

        // Seek bar + left/right short times
        REAL sx = (REAL)g_seek_rect.left;
        REAL sw = (REAL)(g_seek_rect.right - g_seek_rect.left);
        REAL sy = (REAL)g_seek_rect.top + 7.0f;
        gp_round_rect(g, sx, sy, sw, 3.5f, 1.75f, ARGB_MAKE(255, 58, 28, 36), 0, 0);
        double frac = (g_dur > 0.01) ? (g_pos / g_dur) : 0.0;
        if (frac < 0.0) frac = 0.0;
        if (frac > 1.0) frac = 1.0;
        REAL fill_w = (REAL)(sw * frac);
        if (fill_w > 1.0f) gp_round_rect(g, sx, sy, fill_w, 3.5f, 1.75f, ARGB_MAKE(255, 224, 24, 56), 0, 0);
        gp_circle(g, sx + fill_w, sy + 1.75f, g_dragging_seek ? 6.5f : 5.5f,
                  ARGB_MAKE(255, 224, 24, 56), ARGB_MAKE(255, 64, 54, 60), 1.6f);

        wchar_t t1[32], t2[32];
        format_time_short(g_pos, t1, 32);
        format_time_short(g_dur, t2, 32);
        gp_text(g, t1, f_dur, (RectF){ sx, sy + 10.0f, 80.0f, 18.0f },
                StringAlignmentNear, ARGB_MAKE(255, 152, 146, 158));
        gp_text(g, t2, f_dur, (RectF){ sx + sw - 80.0f, sy + 10.0f, 80.0f, 18.0f },
                StringAlignmentFar, ARGB_MAKE(255, 152, 146, 158));

        // Transport row: Shuffle, Prev, Play/Pause (crimson gradient, no glow), Next, Repeat
        const int cbtns[4] = { BTN_SHUFFLE, BTN_PREV, BTN_NEXT, BTN_REPEAT };
        for (int idx = 0; idx < 4; idx++) {
            int b = cbtns[idx];
            RECT r = g_btn_rects[b];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (r.top + r.bottom) * 0.5f;
            int active = (b == BTN_SHUFFLE && g_shuffle) || (b == BTN_REPEAT && g_repeat);
            int hov = (g_hover_btn == b), prs = (g_pressed_btn == b);
            if (prs) gp_circle(g, bx, by, 16.0f, ARGB_MAKE(255, 48, 36, 44), 0, 0);
            else if (hov) gp_circle(g, bx, by, 16.0f, ARGB_MAKE(255, 34, 28, 34), 0, 0);
            ARGB ic = active ? ARGB_MAKE(255, 236, 36, 68)
                    : (hov || prs ? ARGB_MAKE(255, 255, 255, 255) : ARGB_MAKE(255, 192, 188, 196));
            REAL isz = 19.0f;
            if (b == BTN_SHUFFLE) draw_icon_shuffle(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ic);
            else if (b == BTN_PREV) draw_icon_prev(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ic);
            else if (b == BTN_NEXT) draw_icon_next(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ic);
            else if (b == BTN_REPEAT) draw_icon_repeat(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ic);
        }
        {
            RECT r = g_btn_rects[BTN_PLAY];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (r.top + r.bottom) * 0.5f;
            int prs = (g_pressed_btn == BTN_PLAY), hov = (g_hover_btn == BTN_PLAY);
            REAL rad = (r.right - r.left) * 0.5f - (prs ? 0.8f : 0.0f);
            ARGB cTop = prs ? ARGB_MAKE(255, 196, 18, 48)
                      : (hov ? ARGB_MAKE(255, 248, 42, 76) : ARGB_MAKE(255, 236, 30, 64));
            ARGB cBot = prs ? ARGB_MAKE(255, 134, 6, 28)
                      : (hov ? ARGB_MAKE(255, 192, 14, 44) : ARGB_MAKE(255, 164, 8, 36));
            PointF gp1 = { bx, by - rad }, gp2 = { bx, by + rad };
            GpLineGradient *grad = NULL;
            GdipCreateLineBrush(&gp1, &gp2, cTop, cBot, WrapModeTileFlipXY, &grad);
            if (grad) {
                GdipFillEllipse(g, grad, bx - rad, by - rad, rad * 2.0f, rad * 2.0f);
                GdipDeleteBrush(grad);
            }
            GpPen *rim = make_pen(ARGB_MAKE(90, 255, 128, 150), 1.0f);
            GdipDrawEllipse(g, rim, bx - rad, by - rad, rad * 2.0f, rad * 2.0f);
            GdipDeletePen(rim);
            REAL isz = 22.0f;
            if (g_has_media && g_playing) draw_icon_pause(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ARGB_MAKE(255, 255, 255, 255));
            else draw_icon_play(g, bx, by, isz, ARGB_MAKE(255, 255, 255, 255));
        }

        // Bottom row: centered Mute + Volume slider
        {
            RECT r = g_btn_rects[BTN_MUTE];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (r.top + r.bottom) * 0.5f;
            ARGB vc = g_muted ? ARGB_MAKE(255, 224, 24, 56)
                    : (g_hover_btn == BTN_MUTE ? ARGB_MAKE(255, 245, 240, 244) : ARGB_MAKE(255, 165, 160, 168));
            draw_icon_volume(g, bx - 8.5f, by - 8.5f, 17.0f, vc, g_muted);
        }
        {
            REAL vx = (REAL)g_vol_rect.left;
            REAL vw = (REAL)(g_vol_rect.right - g_vol_rect.left);
            REAL vy = (REAL)g_vol_rect.top + 6.5f;
            gp_round_rect(g, vx, vy, vw, 3.0f, 1.5f, ARGB_MAKE(255, 58, 28, 36), 0, 0);
            double vfrac = g_muted ? 0.0 : (g_vol / 100.0);
            if (vfrac < 0.0) vfrac = 0.0;
            if (vfrac > 1.0) vfrac = 1.0;
            REAL vfill_w = (REAL)(vw * vfrac);
            if (vfill_w > 1.0f) gp_round_rect(g, vx, vy, vfill_w, 3.0f, 1.5f, ARGB_MAKE(255, 224, 24, 56), 0, 0);
            gp_circle(g, vx + vfill_w, vy + 1.5f, 5.2f,
                      ARGB_MAKE(255, 224, 24, 56), ARGB_MAKE(255, 64, 54, 60), 1.5f);
        }
    } else {
        int bh = g_bar_visible ? BAR_HEIGHT : 0;
        if (!g_has_media && h - th - bh > 120) {
            draw_ruby_crystal_logo(g, w, th, h - th - bh);
        }

        // Bottom control bar (Video Mode)
        if (g_bar_visible && h >= BAR_HEIGHT) {
        int bar_y = h - BAR_HEIGHT;

        GpSolidFill *bar_br = NULL;
        GdipCreateSolidFill(ARGB_MAKE(255, 20, 17, 20), &bar_br);
        GdipFillRectangle(g, bar_br, 0, (REAL)bar_y, (REAL)w, (REAL)BAR_HEIGHT);
        GdipDeleteBrush(bar_br);

        GpPen *sep = make_pen(ARGB_MAKE(255, 42, 32, 38), 1.0f);
        GdipDrawLine(g, sep, 0, (REAL)bar_y + 0.5f, (REAL)w, (REAL)bar_y + 0.5f);
        GdipDeletePen(sep);

        // Seek track (crimson accent)
        REAL sx = (REAL)g_seek_rect.left;
        REAL sw = (REAL)(g_seek_rect.right - g_seek_rect.left);
        REAL sy = (REAL)g_seek_rect.top + 6.5f;
        gp_round_rect(g, sx, sy, sw, 3.0f, 1.5f, ARGB_MAKE(255, 58, 28, 36), 0, 0);
        double frac = (g_dur > 0.01) ? (g_pos / g_dur) : 0.0;
        if (frac < 0.0) frac = 0.0;
        if (frac > 1.0) frac = 1.0;
        REAL fill_w = (REAL)(sw * frac);
        if (fill_w > 1.0f) {
            gp_round_rect(g, sx, sy, fill_w, 3.0f, 1.5f, ARGB_MAKE(255, 224, 24, 56), 0, 0);
        }
        gp_glow_circle(g, sx + fill_w, sy + 1.5f, 5.0f, 3, 224, 24, 56, 65);
        gp_circle(g, sx + fill_w, sy + 1.5f, g_dragging_seek ? 6.5f : 5.5f,
                  ARGB_MAKE(255, 224, 24, 56), ARGB_MAKE(255, 64, 54, 60), 1.6f);

        // Mute icon (centered on exact track Y)
        {
            RECT r = g_btn_rects[BTN_MUTE];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (REAL)bar_y + 16.0f;
            if (g_hover_btn == BTN_MUTE || g_pressed_btn == BTN_MUTE) {
                gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top),
                              5.0f, g_pressed_btn == BTN_MUTE ? ARGB_MAKE(255, 48, 38, 44) : ARGB_MAKE(255, 34, 28, 34), 0, 0);
            }
            ARGB vc = g_muted ? ARGB_MAKE(255, 224, 24, 56)
                    : (g_hover_btn == BTN_MUTE ? ARGB_MAKE(255, 245, 240, 244) : ARGB_MAKE(255, 165, 160, 168));
            REAL isz = 17.0f;
            draw_icon_volume(g, bx - isz * 0.5f, by - isz * 0.5f, isz, vc, g_muted);
        }

        // Volume track (crimson)
        REAL vx = (REAL)g_vol_rect.left;
        REAL vw = (REAL)(g_vol_rect.right - g_vol_rect.left);
        REAL vy = (REAL)g_vol_rect.top + 6.5f;
        gp_round_rect(g, vx, vy, vw, 3.0f, 1.5f, ARGB_MAKE(255, 58, 28, 36), 0, 0);
        double vfrac = g_muted ? 0.0 : (g_vol / 100.0);
        if (vfrac < 0.0) vfrac = 0.0;
        if (vfrac > 1.0) vfrac = 1.0;
        REAL vfill_w = (REAL)(vw * vfrac);
        if (vfill_w > 1.0f) {
            gp_round_rect(g, vx, vy, vfill_w, 3.0f, 1.5f, ARGB_MAKE(255, 224, 24, 56), 0, 0);
        }
        gp_circle(g, vx + vfill_w, vy + 1.5f, 5.2f,
                  ARGB_MAKE(255, 224, 24, 56), ARGB_MAKE(255, 64, 54, 60), 1.5f);

        // Time display
        wchar_t t1[32], t2[32], t2_fmt[40];
        format_time(g_pos, t1, 32);
        format_time(g_dur, t2, 32);
        swprintf(t2_fmt, 40, L"/  %s", t2);
        gp_text(g, t1, f_time, (RectF){ 20.0f, (REAL)bar_y + 40.0f, 118.0f, 28.0f },
                StringAlignmentNear, ARGB_MAKE(255, 242, 238, 242));
        gp_text(g, t2_fmt, f_dur, (RectF){ 120.0f, (REAL)bar_y + 42.0f, 110.0f, 24.0f },
                StringAlignmentNear, ARGB_MAKE(255, 130, 124, 132));

        // Floating center transport icons (crisp hover/press feedback, optically centered)
        const int cbtns[4] = { BTN_SHUFFLE, BTN_PREV, BTN_NEXT, BTN_REPEAT };
        for (int idx = 0; idx < 4; idx++) {
            int b = cbtns[idx];
            RECT r = g_btn_rects[b];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (r.top + r.bottom) * 0.5f;
            int active = (b == BTN_SHUFFLE && g_shuffle) || (b == BTN_REPEAT && g_repeat);
            int hov = (g_hover_btn == b);
            int prs = (g_pressed_btn == b);
            if (prs) {
                gp_circle(g, bx, by, 16.0f, ARGB_MAKE(255, 48, 36, 44), 0, 0);
            } else if (hov) {
                gp_circle(g, bx, by, 16.0f, ARGB_MAKE(255, 34, 28, 34), 0, 0);
            }
            ARGB ic = active ? ARGB_MAKE(255, 236, 36, 68)
                    : (hov || prs ? ARGB_MAKE(255, 255, 255, 255) : ARGB_MAKE(255, 192, 188, 196));
            REAL isz = 18.0f;
            REAL dy = prs ? 0.5f : 0.0f;
            if (b == BTN_SHUFFLE) draw_icon_shuffle(g, bx - isz * 0.5f, by - isz * 0.5f + dy, isz, ic);
            else if (b == BTN_PREV) draw_icon_prev(g, bx - isz * 0.5f, by - isz * 0.5f + dy, isz, ic);
            else if (b == BTN_NEXT) draw_icon_next(g, bx - isz * 0.5f, by - isz * 0.5f + dy, isz, ic);
            else if (b == BTN_REPEAT) draw_icon_repeat(g, bx - isz * 0.5f, by - isz * 0.5f + dy, isz, ic);
        }

        // Clean crimson Play / Pause button with subtle vertical gradient (no outer glow)
        {
            RECT r = g_btn_rects[BTN_PLAY];
            REAL bx = (r.left + r.right) * 0.5f;
            REAL by = (r.top + r.bottom) * 0.5f;
            int prs = (g_pressed_btn == BTN_PLAY);
            int hov = (g_hover_btn == BTN_PLAY);
            REAL rad = (r.right - r.left) * 0.5f - (prs ? 0.8f : 0.0f);
            ARGB cTop = prs ? ARGB_MAKE(255, 196, 18, 48)
                      : (hov ? ARGB_MAKE(255, 248, 42, 76) : ARGB_MAKE(255, 236, 30, 64));
            ARGB cBot = prs ? ARGB_MAKE(255, 134, 6, 28)
                      : (hov ? ARGB_MAKE(255, 192, 14, 44) : ARGB_MAKE(255, 164, 8, 36));
            PointF gp1 = { bx, by - rad };
            PointF gp2 = { bx, by + rad };
            GpLineGradient *grad = NULL;
            GdipCreateLineBrush(&gp1, &gp2, cTop, cBot, WrapModeTileFlipXY, &grad);
            if (grad) {
                GdipFillEllipse(g, grad, bx - rad, by - rad, rad * 2.0f, rad * 2.0f);
                GdipDeleteBrush(grad);
            }
            GpPen *rim = make_pen(ARGB_MAKE(90, 255, 128, 150), 1.0f);
            GdipDrawEllipse(g, rim, bx - rad, by - rad, rad * 2.0f, rad * 2.0f);
            GdipDeletePen(rim);
            REAL isz = 20.0f;
            if (g_has_media && g_playing) draw_icon_pause(g, bx - isz * 0.5f, by - isz * 0.5f, isz, ARGB_MAKE(255, 255, 255, 255));
            else draw_icon_play(g, bx, by, isz, ARGB_MAKE(255, 255, 255, 255));
        }

        // Right pills: [● RTX], [icon AUDIO], [icon SUBS]
        {
            RECT r = g_btn_rects[BTN_RTX];
            int prs = (g_pressed_btn == BTN_RTX);
            ARGB bg = prs ? ARGB_MAKE(255, 48, 36, 44)
                    : ((g_hover_btn == BTN_RTX) ? ARGB_MAKE(255, 38, 30, 36) : ARGB_MAKE(255, 26, 22, 26));
            ARGB bd = g_rtx ? ARGB_MAKE(255, 206, 28, 56) : ARGB_MAKE(255, 52, 44, 52);
            ARGB tc = g_rtx ? ARGB_MAKE(255, 248, 242, 246) : ARGB_MAKE(255, 195, 190, 198);
            gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top), 6.0f, bg, bd, 1.0f);
            REAL dx = (REAL)r.left + 15.0f;
            REAL dy = (r.top + r.bottom) * 0.5f;
            gp_circle(g, dx, dy, 3.5f, g_rtx ? ARGB_MAKE(255, 245, 34, 68) : ARGB_MAKE(255, 120, 42, 56), 0, 0);
            gp_text(g, L"RTX", f_pill, (RectF){ (REAL)r.left + 21.0f, (REAL)r.top + 0.5f, (REAL)(r.right - r.left - 25.0f), (REAL)(r.bottom - r.top) },
                    StringAlignmentCenter, tc);
        }
        {
            RECT r = g_btn_rects[BTN_AUDIO];
            int prs = (g_pressed_btn == BTN_AUDIO);
            ARGB bg = prs ? ARGB_MAKE(255, 48, 36, 44)
                    : ((g_hover_btn == BTN_AUDIO) ? ARGB_MAKE(255, 38, 30, 36) : ARGB_MAKE(255, 26, 22, 26));
            ARGB bd = ARGB_MAKE(255, 52, 44, 52);
            ARGB tc = ARGB_MAKE(255, 205, 200, 208);
            gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top), 6.0f, bg, bd, 1.0f);
            REAL isz = 15.0f;
            REAL cy = (r.top + r.bottom) * 0.5f;
            draw_icon_audio_bars(g, (REAL)r.left + 10.0f, cy - isz * 0.5f, isz, tc);
            gp_text(g, L"AUDIO", f_pill, (RectF){ (REAL)r.left + 26.0f, (REAL)r.top + 0.5f, (REAL)(r.right - r.left - 30.0f), (REAL)(r.bottom - r.top) },
                    StringAlignmentCenter, tc);
        }
        {
            RECT r = g_btn_rects[BTN_SUBS];
            int prs = (g_pressed_btn == BTN_SUBS);
            ARGB bg = prs ? ARGB_MAKE(255, 48, 36, 44)
                    : ((g_hover_btn == BTN_SUBS) ? ARGB_MAKE(255, 38, 30, 36) : ARGB_MAKE(255, 26, 22, 26));
            ARGB bd = ARGB_MAKE(255, 52, 44, 52);
            ARGB tc = ARGB_MAKE(255, 205, 200, 208);
            gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top), 6.0f, bg, bd, 1.0f);
            REAL isz = 15.0f;
            REAL cy = (r.top + r.bottom) * 0.5f;
            draw_icon_subs(g, (REAL)r.left + 10.0f, cy - isz * 0.5f, isz, tc);
            gp_text(g, L"SUBS", f_pill, (RectF){ (REAL)r.left + 26.0f, (REAL)r.top + 0.5f, (REAL)(r.right - r.left - 30.0f), (REAL)(r.bottom - r.top) },
                    StringAlignmentCenter, tc);
        }
        }
    }

    GdipDeleteFont(f_title);
    GdipDeleteFont(f_time);
    GdipDeleteFont(f_dur);
    GdipDeleteFont(f_pill);
    GdipDeleteFontFamily(ff_ui);
    GdipDeleteFontFamily(ff_mono);
    GdipDeleteGraphics(g);

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old_bmp);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

static void show_audio_menu(int x, int y) {
    HMENU menu = CreatePopupMenu();
    HMENU tracks = CreatePopupMenu();
    int track_count = 0;

    if (g_mpv) {
        mpv_node list;
        if (mpv_get_property(g_mpv, "track-list", MPV_FORMAT_NODE, &list) >= 0) {
            if (list.format == MPV_FORMAT_NODE_ARRAY) {
                for (int i = 0; i < list.u.list->num; i++) {
                    mpv_node *item = &list.u.list->values[i];
                    if (item->format != MPV_FORMAT_NODE_MAP) continue;
                    const char *type = NULL, *title = NULL, *lang = NULL;
                    int64_t id = 0;
                    int selected = 0;
                    for (int j = 0; j < item->u.list->num; j++) {
                        const char *k = item->u.list->keys[j];
                        mpv_node *v = &item->u.list->values[j];
                        if (strcmp(k, "type") == 0 && v->format == MPV_FORMAT_STRING) type = v->u.string;
                        else if (strcmp(k, "id") == 0 && v->format == MPV_FORMAT_INT64) id = v->u.int64;
                        else if (strcmp(k, "title") == 0 && v->format == MPV_FORMAT_STRING) title = v->u.string;
                        else if (strcmp(k, "lang") == 0 && v->format == MPV_FORMAT_STRING) lang = v->u.string;
                        else if (strcmp(k, "selected") == 0 && v->format == MPV_FORMAT_FLAG) selected = v->u.flag;
                    }
                    if (type && strcmp(type, "audio") == 0 && id > 0 && id < 900) {
                        char label[256];
                        if (title && lang) snprintf(label, sizeof(label), "#%lld - %s (%s)", (long long)id, title, lang);
                        else if (title) snprintf(label, sizeof(label), "#%lld - %s", (long long)id, title);
                        else if (lang) snprintf(label, sizeof(label), "#%lld - %s", (long long)id, lang);
                        else snprintf(label, sizeof(label), "Track #%lld", (long long)id);
                        wchar_t wlabel[256];
                        MultiByteToWideChar(CP_UTF8, 0, label, -1, wlabel, 256);
                        AppendMenuW(tracks, MF_STRING | (selected ? MF_CHECKED : 0), CMD_AUDIO_TRACK_BASE + (UINT)id, wlabel);
                        track_count++;
                    }
                }
            }
            mpv_free_node_contents(&list);
        }
    }
    if (track_count == 0) AppendMenuW(tracks, MF_STRING | MF_GRAYED, 0, TW(L"Ninguno", L"None"));
    AppendMenuW(tracks, MF_SEPARATOR, 0, NULL);
    AppendMenuW(tracks, MF_STRING, CMD_LOAD_AUDIO, TW(L"Cargar audio externo...", L"Load External Audio..."));

    AppendMenuW(menu, MF_POPUP, (UINT_PTR)tracks, TW(L"Pistas de audio", L"Audio Tracks"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_AUDIO_DELAY_PLUS, TW(L"Sincronización de audio...", L"Audio Sync..."));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);

    HMENU spk = CreatePopupMenu();
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 0 ? MF_CHECKED : 0), CMD_SPEAKER_AUTO, L"Auto");
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 1 ? MF_CHECKED : 0), CMD_SPEAKER_MONO, L"Mono");
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 2 ? MF_CHECKED : 0), CMD_SPEAKER_STEREO, TW(L"Estéreo", L"Stereo"));
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 3 ? MF_CHECKED : 0), CMD_SPEAKER_21, L"2.1");
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 4 ? MF_CHECKED : 0), CMD_SPEAKER_51, TW(L"5.1 Envolvente", L"5.1 Surround"));
    AppendMenuW(spk, MF_STRING | (g_speaker_mode == 5 ? MF_CHECKED : 0), CMD_SPEAKER_71, TW(L"7.1 Envolvente", L"7.1 Surround"));
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)spk, TW(L"Modo de salida", L"Output Mode"));

    TrackPopupMenu(menu, TPM_RIGHTBUTTON, x, y, 0, g_hwnd, NULL);
    DestroyMenu(menu);
}

static void show_subs_menu(int x, int y) {
    HMENU menu = CreatePopupMenu();
    int track_count = 0;

    if (g_mpv) {
        mpv_node list;
        if (mpv_get_property(g_mpv, "track-list", MPV_FORMAT_NODE, &list) >= 0) {
            if (list.format == MPV_FORMAT_NODE_ARRAY) {
                for (int i = 0; i < list.u.list->num; i++) {
                    mpv_node *item = &list.u.list->values[i];
                    if (item->format != MPV_FORMAT_NODE_MAP) continue;
                    const char *type = NULL, *title = NULL, *lang = NULL;
                    int64_t id = 0;
                    int selected = 0;
                    for (int j = 0; j < item->u.list->num; j++) {
                        const char *k = item->u.list->keys[j];
                        mpv_node *v = &item->u.list->values[j];
                        if (strcmp(k, "type") == 0 && v->format == MPV_FORMAT_STRING) type = v->u.string;
                        else if (strcmp(k, "id") == 0 && v->format == MPV_FORMAT_INT64) id = v->u.int64;
                        else if (strcmp(k, "title") == 0 && v->format == MPV_FORMAT_STRING) title = v->u.string;
                        else if (strcmp(k, "lang") == 0 && v->format == MPV_FORMAT_STRING) lang = v->u.string;
                        else if (strcmp(k, "selected") == 0 && v->format == MPV_FORMAT_FLAG) selected = v->u.flag;
                    }
                    if (type && strcmp(type, "sub") == 0 && id > 0 && id < 900) {
                        char label[256];
                        if (title && lang) snprintf(label, sizeof(label), "#%lld - %s (%s)", (long long)id, title, lang);
                        else if (title) snprintf(label, sizeof(label), "#%lld - %s", (long long)id, title);
                        else if (lang) snprintf(label, sizeof(label), "#%lld - %s", (long long)id, lang);
                        else snprintf(label, sizeof(label), "Subtitle #%lld", (long long)id);
                        wchar_t wlabel[256];
                        MultiByteToWideChar(CP_UTF8, 0, label, -1, wlabel, 256);
                        AppendMenuW(menu, MF_STRING | (selected ? MF_CHECKED : 0), CMD_SUB_TRACK_BASE + (UINT)id, wlabel);
                        track_count++;
                    }
                }
            }
            mpv_free_node_contents(&list);
        }
    }
    if (track_count == 0) AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, TW(L"Sin subtítulos", L"No subtitles"));
    else AppendMenuW(menu, MF_STRING, CMD_SUB_TRACK_BASE, TW(L"Desactivar subtítulos", L"Disable subtitles"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_LOAD_SUB, TW(L"Cargar subtítulo...", L"Load Subtitle..."));
    AppendMenuW(menu, MF_STRING, CMD_TOGGLE_SUB, TW(L"Mostrar / Ocultar subtítulos", L"Show / Hide Subtitles"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_SETTINGS, TW(L"Ajustes...", L"Settings..."));

    TrackPopupMenu(menu, TPM_RIGHTBUTTON, x, y, 0, g_hwnd, NULL);
    DestroyMenu(menu);
}

static void show_context_menu(int x, int y) {
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, CMD_OPEN, TW(L"Abrir archivo...\tO", L"Open File...\tO"));
    AppendMenuW(menu, MF_STRING, CMD_LOAD_AUDIO, TW(L"Cargar audio externo...", L"Load External Audio..."));
    AppendMenuW(menu, MF_STRING, CMD_LOAD_SUB, TW(L"Cargar subtítulo...", L"Load Subtitle..."));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_PLAY_PAUSE,
                g_playing ? TW(L"Pausar\tSpace", L"Pause\tSpace") : TW(L"Reproducir\tSpace", L"Play\tSpace"));
    AppendMenuW(menu, MF_STRING, CMD_STOP, TW(L"Detener", L"Stop"));
    AppendMenuW(menu, MF_STRING | (g_repeat ? MF_CHECKED : 0), CMD_REPEAT, TW(L"Repetir\tR", L"Repeat\tR"));
    AppendMenuW(menu, MF_STRING | (g_shuffle ? MF_CHECKED : 0), CMD_SHUFFLE, TW(L"Aleatorio\tS", L"Shuffle\tS"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_SPEED_SLOWER, TW(L"Velocidad -0.1x", L"Speed -0.1x"));
    AppendMenuW(menu, MF_STRING, CMD_SPEED_NORMAL, TW(L"Velocidad 1.0x", L"Speed 1.0x"));
    AppendMenuW(menu, MF_STRING, CMD_SPEED_FASTER, TW(L"Velocidad +0.1x", L"Speed +0.1x"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING | (g_rtx ? MF_CHECKED : 0), CMD_RTX, L"RTX Video Super Resolution");
    AppendMenuW(menu, MF_STRING, CMD_ASPECT, TW(L"Cambiar relación de aspecto", L"Cycle Aspect Ratio"));
    AppendMenuW(menu, MF_STRING | (g_fullscreen ? MF_CHECKED : 0), CMD_FULLSCREEN, TW(L"Pantalla completa\tF", L"Fullscreen\tF"));
    AppendMenuW(menu, MF_STRING | (g_ontop ? MF_CHECKED : 0), CMD_ONTOP, TW(L"Siempre visible", L"Always on Top"));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, CMD_SETTINGS, TW(L"Ajustes...\tF5", L"Settings...\tF5"));
    AppendMenuW(menu, MF_STRING, CMD_ABOUT, TW(L"Acerca de Bloody Player", L"About Bloody Player"));
    AppendMenuW(menu, MF_STRING, CMD_EXIT, TW(L"Salir", L"Exit"));
    TrackPopupMenu(menu, TPM_RIGHTBUTTON, x, y, 0, g_hwnd, NULL);
    DestroyMenu(menu);
}

static void apply_seek_at_x(int mx) {
    if (!g_mpv || g_dur <= 0.01) return;
    int span = g_seek_rect.right - g_seek_rect.left;
    if (span <= 0) return;
    double frac = (double)(mx - g_seek_rect.left) / (double)span;
    if (frac < 0.0) frac = 0.0;
    if (frac > 1.0) frac = 1.0;
    double target = frac * g_dur;
    g_pos = target;
    mpv_set_property(g_mpv, "time-pos", MPV_FORMAT_DOUBLE, &target);
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void apply_vol_at_x(int mx) {
    if (!g_mpv) return;
    int span = g_vol_rect.right - g_vol_rect.left;
    if (span <= 0) return;
    double frac = (double)(mx - g_vol_rect.left) / (double)span;
    if (frac < 0.0) frac = 0.0;
    if (frac > 1.0) frac = 1.0;
    double v = round(frac * 100.0);
    g_vol = v;
    g_muted = 0;
    int flag = 0;
    mpv_set_property(g_mpv, "mute", MPV_FORMAT_FLAG, &flag);
    mpv_set_property(g_mpv, "volume", MPV_FORMAT_DOUBLE, &v);
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_NCCALCSIZE:
        if (wp) return 0;
        return DefWindowProcW(hwnd, msg, wp, lp);
    case WM_NCHITTEST: {
        if (g_fullscreen) return HTCLIENT;
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        ScreenToClient(hwnd, &pt);
        RECT rc;
        GetClientRect(hwnd, &rc);
        int b = 6;
        int left = pt.x < b, right = pt.x >= rc.right - b;
        int top = pt.y < b, bottom = pt.y >= rc.bottom - b;
        if (!IsZoomed(hwnd)) {
            if (top && left) return HTTOPLEFT;
            if (top && right) return HTTOPRIGHT;
            if (bottom && left) return HTBOTTOMLEFT;
            if (bottom && right) return HTBOTTOMRIGHT;
            if (left) return HTLEFT;
            if (right) return HTRIGHT;
            if (top) return HTTOP;
            if (bottom) return HTBOTTOM;
        }
        if (pt.y < TITLE_HEIGHT && pt.x < rc.right - 138) {
            return HTCAPTION;
        }
        return HTCLIENT;
    }
    case WM_TIMER:
        if (wp == 2 && g_audio_mode && g_playing) {
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    case WM_SIZE:
        layout_children();
        return 0;
    case WM_PAINT:
        paint_window(hwnd);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_DROPFILES: {
        HDROP drop = (HDROP)wp;
        wchar_t wpath[4096];
        if (DragQueryFileW(drop, 0, wpath, 4096) > 0) {
            WideCharToMultiByte(CP_UTF8, 0, wpath, -1, g_last_path, sizeof(g_last_path), NULL, NULL);
            push_event(EV_DROPPED_FILE, 0);
        }
        DragFinish(drop);
        return 0;
    }
    case WM_MOUSEMOVE: {
        int mx = GET_X_LPARAM(lp);
        int my = GET_Y_LPARAM(lp);
        g_last_mouse_move = GetTickCount();
        if (g_cursor_hidden) {
            ShowCursor(TRUE);
            g_cursor_hidden = 0;
        }
        RECT rc;
        GetClientRect(hwnd, &rc);
        if (g_fullscreen) {
            int want = (my >= rc.bottom - BAR_HEIGHT - 20) ? 1 : 0;
            if (want != g_bar_visible) {
                g_bar_visible = want;
                layout_children();
            }
        }
        if (g_dragging_seek) { apply_seek_at_x(mx); return 0; }
        if (g_dragging_vol)  { apply_vol_at_x(mx); return 0; }
        POINT pt = { mx, my };
        int nh = -1;
        for (int i = 0; i < BTN_COUNT; i++) {
            if (PtInRect(&g_btn_rects[i], pt)) { nh = i; break; }
        }
        if (nh != g_hover_btn) {
            g_hover_btn = nh;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int mx = GET_X_LPARAM(lp);
        int my = GET_Y_LPARAM(lp);
        POINT pt = { mx, my };
        if (PtInRect(&g_btn_rects[BTN_WIN_MIN], pt)) { ShowWindow(hwnd, SW_MINIMIZE); return 0; }
        if (PtInRect(&g_btn_rects[BTN_WIN_MAX], pt)) {
            ShowWindow(hwnd, IsZoomed(hwnd) ? SW_RESTORE : SW_MAXIMIZE);
            return 0;
        }
        if (PtInRect(&g_btn_rects[BTN_WIN_CLOSE], pt)) { PostMessageW(hwnd, WM_CLOSE, 0, 0); return 0; }

        if (g_bar_visible) {
            if (PtInRect(&g_seek_rect, pt)) {
                g_dragging_seek = 1;
                SetCapture(hwnd);
                apply_seek_at_x(mx);
                return 0;
            }
            if (PtInRect(&g_vol_rect, pt)) {
                g_dragging_vol = 1;
                SetCapture(hwnd);
                apply_vol_at_x(mx);
                return 0;
            }
            for (int i = 0; i < BTN_WIN_MIN; i++) {
                if (PtInRect(&g_btn_rects[i], pt)) {
                    g_pressed_btn = i;
                    InvalidateRect(hwnd, NULL, FALSE);
                    POINT scr = { g_btn_rects[i].left, g_btn_rects[i].top };
                    ClientToScreen(hwnd, &scr);
                    switch (i) {
                    case BTN_PLAY: push_event(g_has_media ? EV_PLAY_PAUSE : EV_OPEN_FILE, 0); break;
                    case BTN_PREV: push_event(EV_PREV, 0); break;
                    case BTN_NEXT: push_event(EV_NEXT, 0); break;
                    case BTN_SHUFFLE: push_event(EV_SHUFFLE, 0); break;
                    case BTN_REPEAT: push_event(EV_REPEAT, 0); break;
                    case BTN_RTX: push_event(EV_RTX, 0); break;
                    case BTN_MUTE: push_event(EV_MUTE, 0); break;
                    case BTN_AUDIO: show_audio_menu(scr.x, scr.y); g_pressed_btn = -1; InvalidateRect(hwnd, NULL, FALSE); break;
                    case BTN_SUBS: show_subs_menu(scr.x, scr.y); g_pressed_btn = -1; InvalidateRect(hwnd, NULL, FALSE); break;
                    }
                    return 0;
                }
            }
        }
        return 0;
    }
    case WM_LBUTTONUP:
        if (g_pressed_btn != -1) {
            g_pressed_btn = -1;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        if (g_dragging_seek || g_dragging_vol) {
            g_dragging_seek = 0;
            g_dragging_vol = 0;
            ReleaseCapture();
        }
        return 0;
    case WM_LBUTTONDBLCLK: {
        int my = GET_Y_LPARAM(lp);
        RECT rc;
        GetClientRect(hwnd, &rc);
        if (my >= current_title_h() && (!g_bar_visible || my < rc.bottom - BAR_HEIGHT)) {
            push_event(EV_FULLSCREEN, 0);
        }
        return 0;
    }
    case WM_RBUTTONUP: {
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        ClientToScreen(hwnd, &pt);
        show_context_menu(pt.x, pt.y);
        return 0;
    }
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wp);
        push_event(delta > 0 ? EV_VOL_UP : EV_VOL_DOWN, 0);
        return 0;
    }
    case WM_KEYDOWN:
        switch (wp) {
        case VK_SPACE: push_event(EV_PLAY_PAUSE, 0); break;
        case VK_LEFT:  push_event(EV_SEEK_BACK, 0); break;
        case VK_RIGHT: push_event(EV_SEEK_FWD, 0); break;
        case VK_UP:    push_event(EV_VOL_UP, 0); break;
        case VK_DOWN:  push_event(EV_VOL_DOWN, 0); break;
        case VK_RETURN:
        case 'F':      push_event(EV_FULLSCREEN, 0); break;
        case VK_ESCAPE: if (g_fullscreen) push_event(EV_FULLSCREEN, 0); break;
        case 'M':      push_event(EV_MUTE, 0); break;
        case 'R':      push_event(EV_REPEAT, 0); break;
        case 'S':      push_event(EV_SHUFFLE, 0); break;
        case 'O':      push_event(EV_OPEN_FILE, 0); break;
        case VK_F5:    push_event(EV_SETTINGS, 0); break;
        }
        return 0;
    case WM_COMMAND: {
        UINT id = LOWORD(wp);
        if (id >= CMD_AUDIO_TRACK_BASE && id < CMD_AUDIO_TRACK_BASE + 900) {
            int64_t tid = (int64_t)(id - CMD_AUDIO_TRACK_BASE);
            if (g_mpv) mpv_set_property(g_mpv, "aid", MPV_FORMAT_INT64, &tid);
            return 0;
        }
        if (id >= CMD_SUB_TRACK_BASE && id < CMD_SUB_TRACK_BASE + 900) {
            int64_t tid = (int64_t)(id - CMD_SUB_TRACK_BASE);
            if (g_mpv) {
                if (tid == 0) mpv_set_property_string(g_mpv, "sid", "no");
                else mpv_set_property(g_mpv, "sid", MPV_FORMAT_INT64, &tid);
            }
            return 0;
        }
        switch (id) {
        case CMD_OPEN: push_event(EV_OPEN_FILE, 0); break;
        case CMD_LOAD_AUDIO: push_event(EV_LOAD_AUDIO, 0); break;
        case CMD_LOAD_SUB: push_event(EV_LOAD_SUB, 0); break;
        case CMD_PLAY_PAUSE: push_event(EV_PLAY_PAUSE, 0); break;
        case CMD_STOP: push_event(EV_STOP, 0); break;
        case CMD_PREV: push_event(EV_PREV, 0); break;
        case CMD_NEXT: push_event(EV_NEXT, 0); break;
        case CMD_SHUFFLE: push_event(EV_SHUFFLE, 0); break;
        case CMD_REPEAT: push_event(EV_REPEAT, 0); break;
        case CMD_SPEED_SLOWER: push_event(EV_SPEED_SLOWER, 0); break;
        case CMD_SPEED_NORMAL: push_event(EV_SPEED_NORMAL, 0); break;
        case CMD_SPEED_FASTER: push_event(EV_SPEED_FASTER, 0); break;
        case CMD_MUTE: push_event(EV_MUTE, 0); break;
        case CMD_AUDIO_DELAY_PLUS: push_event(EV_AUDIO_DELAY_PLUS, 0); break;
        case CMD_AUDIO_DELAY_MINUS: push_event(EV_AUDIO_DELAY_MINUS, 0); break;
        case CMD_AUDIO_DELAY_RESET: push_event(EV_AUDIO_DELAY_RESET, 0); break;
        case CMD_TOGGLE_SUB: push_event(EV_TOGGLE_SUB, 0); break;
        case CMD_ASPECT: push_event(EV_ASPECT_CYCLE, 0); break;
        case CMD_RTX: push_event(EV_RTX, 0); break;
        case CMD_FULLSCREEN: push_event(EV_FULLSCREEN, 0); break;
        case CMD_ONTOP: push_event(EV_ONTOP, 0); break;
        case CMD_ABOUT: push_event(EV_ABOUT, 0); break;
        case CMD_SETTINGS: push_event(EV_SETTINGS, 0); break;
        case CMD_EXIT: push_event(EV_QUIT, 0); break;
        case CMD_SPEAKER_AUTO:   set_speaker_mode(0); break;
        case CMD_SPEAKER_MONO:   set_speaker_mode(1); break;
        case CMD_SPEAKER_STEREO: set_speaker_mode(2); break;
        case CMD_SPEAKER_21:     set_speaker_mode(3); break;
        case CMD_SPEAKER_51:     set_speaker_mode(4); break;
        case CMD_SPEAKER_71:     set_speaker_mode(5); break;
        }
        return 0;
    }
    case WM_DESTROY:
        g_running = 0;
        push_event(EV_QUIT, 0);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK video_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_ERASEBKGND) {
        RECT r;
        GetClientRect(hwnd, &r);
        HBRUSH b = CreateSolidBrush(RGB(6, 5, 7));
        FillRect((HDC)wp, &r, b);
        DeleteObject(b);
        return 1;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ===== Audio Sync Floating Bar (above bottom controls, draggable horizontal spectrum) =====

static void paint_sync_window(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) { EndPaint(hwnd, &ps); return; }

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old_bmp = SelectObject(mem, bmp);

    GpGraphics *g = NULL;
    GdipCreateFromHDC(mem, &g);
    GdipSetSmoothingMode(g, SmoothingModeAntiAlias);
    GdipSetTextRenderingHint(g, TextRenderingHintClearTypeGridFit);

    // Compact obsidian panel with crimson border
    gp_round_rect(g, 0.5f, 0.5f, (REAL)w - 1.0f, (REAL)h - 1.0f, 8.0f,
                  ARGB_MAKE(255, 20, 17, 21), ARGB_MAKE(255, 76, 30, 42), 1.2f);

    GpFontFamily *ff = create_font_family_fallback(L"Bahnschrift", L"Segoe UI");
    GpFontFamily *ff_m = create_font_family_fallback(L"Cascadia Mono", L"Consolas");
    GpFont *f_hdr = NULL, *f_ms = NULL, *f_btn = NULL, *f_tiny = NULL;
    GdipCreateFont(ff, 11.5f, FontStyleBold, UnitPixel, &f_hdr);
    GdipCreateFont(ff_m, 15.0f, FontStyleBold, UnitPixel, &f_ms);
    GdipCreateFont(ff, 11.0f, FontStyleBold, UnitPixel, &f_btn);
    GdipCreateFont(ff_m, 9.5f, FontStyleRegular, UnitPixel, &f_tiny);

    // Top bar: title + live ms readout + quick buttons + Test + Close
    gp_text(g, L"AUDIO SYNC", f_hdr, (RectF){ 14.0f, 8.0f, 82.0f, 24.0f },
            StringAlignmentNear, ARGB_MAKE(255, 170, 162, 174));

    wchar_t ms_buf[48];
    swprintf(ms_buf, 48, L"%+d ms", g_audio_delay_ms);
    ARGB val_col = (g_audio_delay_ms == 0) ? ARGB_MAKE(255, 240, 236, 242) : ARGB_MAKE(255, 245, 42, 76);
    gp_text(g, ms_buf, f_ms, (RectF){ 96.0f, 8.0f, 92.0f, 24.0f }, StringAlignmentNear, val_col);

    const wchar_t *blabels[6] = { L"-100", L"-50", L"0", L"+50", L"+100", L"TEST" };
    int bx0 = w - 278;
    for (int i = 0; i < 6; i++) {
        int bw = (i == 5) ? 48 : 36;
        g_sync_btns[i] = (RECT){ bx0, 9, bx0 + bw, 31 };
        int is_test = (i == 5);
        ARGB fill = (is_test && g_sync_testing) ? ARGB_MAKE(255, 214, 16, 48)
                  : ((g_sync_hover == i) ? ARGB_MAKE(255, 52, 38, 46) : ARGB_MAKE(255, 30, 25, 31));
        ARGB bd = (is_test && g_sync_testing) ? ARGB_MAKE(255, 255, 92, 120)
                : ((i == 2) ? ARGB_MAKE(255, 164, 34, 56) : ARGB_MAKE(255, 56, 46, 54));
        gp_round_rect(g, (REAL)bx0, 9.0f, (REAL)bw, 22.0f, 4.0f, fill, bd, 1.0f);
        gp_text(g, blabels[i], f_btn, (RectF){ (REAL)bx0, 9.5f, (REAL)bw, 22.0f },
                StringAlignmentCenter, ARGB_MAKE(255, 232, 228, 236));
        bx0 += bw + 4;
    }

    // Close button (X)
    g_sync_btns[6] = (RECT){ w - 32, 8, w - 8, 32 };
    if (g_sync_hover == 6) {
        gp_round_rect(g, (REAL)(w - 32), 8.0f, 24.0f, 24.0f, 4.0f, ARGB_MAKE(255, 196, 24, 48), 0, 0);
    }
    {
        REAL cx = (REAL)(w - 20), cy = 20.0f;
        GpPen *xp = make_pen(ARGB_MAKE(255, 215, 210, 218), 1.4f);
        GdipDrawLine(g, xp, cx - 4.0f, cy - 4.0f, cx + 4.0f, cy + 4.0f);
        GdipDrawLine(g, xp, cx + 4.0f, cy - 4.0f, cx - 4.0f, cy + 4.0f);
        GdipDeletePen(xp);
    }

    // Draggable Horizontal Audio Spectrum Track
    g_sync_wave_rect = (RECT){ 14, 38, w - 14, h - 14 };
    REAL wx = (REAL)g_sync_wave_rect.left;
    REAL wy = (REAL)g_sync_wave_rect.top;
    REAL ww = (REAL)(g_sync_wave_rect.right - g_sync_wave_rect.left);
    REAL wh = (REAL)(g_sync_wave_rect.bottom - g_sync_wave_rect.top);
    REAL mid_x = wx + ww * 0.5f;
    REAL mid_y = wy + wh * 0.5f;

    gp_round_rect(g, wx, wy, ww, wh, 6.0f, ARGB_MAKE(255, 11, 9, 13),
                  (g_has_media && g_sync_dragging) ? ARGB_MAKE(255, 224, 24, 56) : ARGB_MAKE(255, 48, 36, 44), 1.0f);

    if (!g_has_media) {
        gp_text(g, TW(L"Ningún video cargado", L"No video loaded"), f_hdr,
                (RectF){ wx, wy, ww, wh }, StringAlignmentCenter, ARGB_MAKE(255, 132, 124, 138));
    } else {
        // Subtle horizontal center baseline
        GpPen *basep = make_pen(ARGB_MAKE(255, 36, 28, 34), 1.0f);
        GdipDrawLine(g, basep, wx + 6.0f, mid_y, wx + ww - 6.0f, mid_y);
        GdipDeletePen(basep);

        // Scale: 4 ms per pixel (drag right = +ms, drag left = -ms)
        const double px_per_ms = 0.25;
        REAL offset_px = (REAL)(g_audio_delay_ms * px_per_ms);
        DWORD now = GetTickCount();
        double tsec = (double)now / 1000.0;

        int bar_step = 6;
        for (REAL sx = wx + 8.0f; sx < wx + ww - 8.0f; sx += (REAL)bar_step) {
            REAL world_x = sx - mid_x - offset_px;
            int idx = (int)floor(world_x / (double)bar_step);
            double h1 = fabs(sin(idx * 0.37) * cos(idx * 0.13));
            double h2 = fabs(sin(idx * 0.83 + 1.2));
            double motion = g_playing ? (0.75 + 0.25 * sin(tsec * 6.0 + idx * 0.4)) : 1.0;
            double amp = (0.12 + (h1 * 0.55 + h2 * 0.33) * 0.82) * motion;
            int ms_pos = (int)round(world_x / px_per_ms);
            int near_beat = (abs(ms_pos % 500) < 25);
            if (near_beat) amp = 0.92;

            REAL half_h = (REAL)(amp * (wh * 0.42f));
            if (half_h < 2.0f) half_h = 2.0f;
            ARGB bcol = near_beat ? ARGB_MAKE(255, 245, 56, 88) : ARGB_MAKE(255, 178, 20, 48);
            gp_round_rect(g, sx - 1.5f, mid_y - half_h, 3.0f, half_h * 2.0f, 1.5f, bcol, 0, 0);
        }

        GpPen *tickp = make_pen(ARGB_MAKE(120, 180, 170, 180), 1.0f);
        for (int ms = -2000; ms <= 2000; ms += 250) {
            REAL tx = mid_x + offset_px + (REAL)(ms * px_per_ms);
            if (tx > wx + 10.0f && tx < wx + ww - 10.0f) {
                GdipDrawLine(g, tickp, tx, wy + 2.0f, tx, wy + ((ms % 500 == 0) ? 9.0f : 5.0f));
            }
        }
        GdipDeletePen(tickp);

        int pulse_flash = 0;
        if (g_sync_testing) {
            int phase = (int)((now - g_sync_test_start) % 1000);
            if (phase < 140) pulse_flash = 1;
        }
        GpPen *center_pen = make_pen(pulse_flash ? ARGB_MAKE(255, 255, 70, 96) : ARGB_MAKE(240, 255, 255, 255),
                                     pulse_flash ? 3.0f : 2.0f);
        GdipDrawLine(g, center_pen, mid_x, wy + 2.0f, mid_x, wy + wh - 2.0f);
        GdipDeletePen(center_pen);

        gp_text(g, TW(L"Arrastrar espectro o rueda (±10ms)", L"Drag spectrum or scroll (±10ms)"), f_tiny,
                (RectF){ wx + 6.0f, wy + wh - 15.0f, ww - 12.0f, 14.0f },
                StringAlignmentFar, ARGB_MAKE(165, 190, 184, 196));
    }

    GdipDeleteFont(f_hdr); GdipDeleteFont(f_ms); GdipDeleteFont(f_btn); GdipDeleteFont(f_tiny);
    GdipDeleteFontFamily(ff); GdipDeleteFontFamily(ff_m);
    GdipDeleteGraphics(g);

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old_bmp);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

static LRESULT CALLBACK sync_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT:
        paint_sync_window(hwnd);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_TIMER:
        if (g_sync_testing) {
            DWORD now = GetTickCount();
            int delay_mod = g_audio_delay_ms % 1000;
            if (delay_mod < 0) delay_mod += 1000;
            int elapsed = (int)(now - g_sync_test_start);
            int shifted = elapsed - delay_mod;
            if (shifted >= 0) {
                int cycle = shifted / 1000;
                if (cycle != g_sync_beeped_cycle) {
                    g_sync_beeped_cycle = cycle;
                    PlaySoundW((LPCWSTR)g_beep_wav, NULL, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
                }
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wp);
        set_audio_delay_ms(g_audio_delay_ms + (delta > 0 ? 10 : -10));
        return 0;
    }
    case WM_MOUSEMOVE: {
        int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
        if (g_sync_dragging) {
            int dx = mx - g_sync_drag_start_x;
            int ms = g_sync_drag_start_ms + (dx * 4); // 4ms per pixel
            ms = (int)round((double)ms / 10.0) * 10;
            set_audio_delay_ms(ms);
            return 0;
        }
        POINT pt = { mx, my };
        int nh = -1;
        for (int i = 0; i < 7; i++) if (PtInRect(&g_sync_btns[i], pt)) { nh = i; break; }
        if (nh != g_sync_hover) { g_sync_hover = nh; InvalidateRect(hwnd, NULL, FALSE); }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
        POINT pt = { mx, my };
        if (g_has_media && PtInRect(&g_sync_wave_rect, pt)) {
            g_sync_dragging = 1;
            g_sync_drag_start_x = mx;
            g_sync_drag_start_ms = g_audio_delay_ms;
            SetCapture(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        const int deltas[5] = { -100, -50, 0, 50, 100 };
        for (int i = 0; i < 5; i++) {
            if (PtInRect(&g_sync_btns[i], pt)) {
                set_audio_delay_ms(i == 2 ? 0 : g_audio_delay_ms + deltas[i]);
                return 0;
            }
        }
        if (PtInRect(&g_sync_btns[5], pt)) {
            g_sync_testing = !g_sync_testing;
            g_sync_test_start = GetTickCount();
            g_sync_beeped_cycle = -1;
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_sync_btns[6], pt)) {
            DestroyWindow(hwnd);
            return 0;
        }
        return 0;
    }
    case WM_LBUTTONUP:
        if (g_sync_dragging) {
            g_sync_dragging = 0;
            ReleaseCapture();
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) DestroyWindow(hwnd);
        else if (wp == VK_LEFT) set_audio_delay_ms(g_audio_delay_ms - 10);
        else if (wp == VK_RIGHT) set_audio_delay_ms(g_audio_delay_ms + 10);
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        g_sync_testing = 0;
        g_sync_hwnd = NULL;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void rvp_open_audio_sync(void) {
    if (g_sync_hwnd && IsWindow(g_sync_hwnd)) {
        DestroyWindow(g_sync_hwnd);
        return;
    }
    if (g_mpv) {
        double cur = 0.0;
        if (mpv_get_property(g_mpv, "audio-delay", MPV_FORMAT_DOUBLE, &cur) >= 0) {
            g_audio_delay_ms = (int)round(cur * 1000.0);
        }
    }
    HINSTANCE hinst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.lpfnWndProc = sync_wnd_proc;
    wc.hInstance = hinst;
    wc.hCursor = LoadCursorW(NULL, IDC_SIZEWE);
    wc.lpszClassName = L"BloodPlayerAudioSync";
    RegisterClassExW(&wc);

    RECT pr;
    GetWindowRect(g_hwnd, &pr);
    int pw = pr.right - pr.left;
    int sw = pw - 40;
    if (sw > 580) sw = 580;
    if (sw < 420) sw = 420;
    int sh = 128;
    int px = pr.left + (pw - sw) / 2;
    int py = pr.bottom - BAR_HEIGHT - sh - 10;

    g_sync_hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW, L"BloodPlayerAudioSync", L"Audio Sync",
        WS_POPUP | WS_VISIBLE,
        px, py, sw, sh, g_hwnd, NULL, hinst, NULL);
    if (g_sync_hwnd) {
        int corner = 2; // DWMWCP_ROUND
        DwmSetWindowAttribute(g_sync_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        SetTimer(g_sync_hwnd, 1, 33, NULL);
        ShowWindow(g_sync_hwnd, SW_SHOW);
        UpdateWindow(g_sync_hwnd);
    }
}

// ===== Settings Window (Flow Dark Theme, Bilingual ES/EN) =====

static void paint_settings_window(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) { EndPaint(hwnd, &ps); return; }

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old_bmp = SelectObject(mem, bmp);

    GpGraphics *g = NULL;
    GdipCreateFromHDC(mem, &g);
    GdipSetSmoothingMode(g, SmoothingModeAntiAlias);
    GdipSetTextRenderingHint(g, TextRenderingHintClearTypeGridFit);

    gp_round_rect(g, 0.5f, 0.5f, (REAL)w - 1.0f, (REAL)h - 1.0f, 8.0f,
                  ARGB_MAKE(255, 20, 17, 21), ARGB_MAKE(255, 76, 30, 42), 1.2f);

    GpFontFamily *ff = create_font_family_fallback(L"Bahnschrift", L"Segoe UI");
    GpFont *f_hdr = NULL, *f_row = NULL, *f_val = NULL;
    GdipCreateFont(ff, 15.0f, FontStyleBold, UnitPixel, &f_hdr);
    GdipCreateFont(ff, 13.0f, FontStyleRegular, UnitPixel, &f_row);
    GdipCreateFont(ff, 12.0f, FontStyleBold, UnitPixel, &f_val);

    draw_ruby_crystal_mark(g, 24.0f, 24.0f, 9.0f);
    gp_text(g, TW(L"Ajustes — Bloody Player", L"Settings — Bloody Player"), f_hdr,
            (RectF){ 42.0f, 10.0f, (REAL)(w - 86), 28.0f }, StringAlignmentNear, ARGB_MAKE(255, 242, 238, 244));

    // Close button
    g_set_rows[8] = (RECT){ w - 36, 10, w - 10, 36 };
    if (g_set_hover == 8) {
        gp_round_rect(g, (REAL)(w - 36), 10.0f, 26.0f, 26.0f, 4.0f, ARGB_MAKE(255, 196, 24, 48), 0, 0);
    }
    {
        REAL cx = (REAL)(w - 23), cy = 23.0f;
        GpPen *xp = make_pen(ARGB_MAKE(255, 220, 216, 224), 1.4f);
        GdipDrawLine(g, xp, cx - 4.5f, cy - 4.5f, cx + 4.5f, cy + 4.5f);
        GdipDrawLine(g, xp, cx + 4.5f, cy - 4.5f, cx - 4.5f, cy + 4.5f);
        GdipDeletePen(xp);
    }

    GpPen *sep = make_pen(ARGB_MAKE(255, 44, 34, 40), 1.0f);
    GdipDrawLine(g, sep, 16.0f, 46.0f, (REAL)(w - 16), 46.0f);
    GdipDeletePen(sep);

    const wchar_t *spk_lbl[6] = {
        L"Auto", L"Mono", TW(L"Estéreo", L"Stereo"), L"2.1",
        TW(L"5.1 Envolvente", L"5.1 Surround"), TW(L"7.1 Envolvente", L"7.1 Surround")
    };
    const wchar_t *sub_lbl[4] = {
        TW(L"Pequeño", L"Small"), L"Normal", TW(L"Grande", L"Large"), L"XL"
    };
    const wchar_t *seek_lbl[4] = { L"3 s", L"5 s", L"10 s", L"30 s" };

    const wchar_t *names[8] = {
        TW(L"Idioma", L"Language"),
        L"RTX Video Super Resolution",
        TW(L"Modo de salida de audio", L"Audio Output Mode"),
        TW(L"Normalizador de audio", L"Audio Normalizer"),
        TW(L"Tamaño de subtítulos", L"Subtitle Size"),
        TW(L"Paso de salto (← / →)", L"Seek Step (← / →)"),
        TW(L"Decodificación por hardware", L"Hardware Decoding"),
        TW(L"Siempre visible", L"Always on Top")
    };
    const wchar_t *vals[8] = {
        g_lang_es ? L"Español" : L"English",
        g_rtx ? L"ON" : L"OFF",
        spk_lbl[g_speaker_mode],
        g_normalizer ? L"ON" : L"OFF",
        sub_lbl[g_sub_size],
        seek_lbl[g_seek_idx],
        g_hwdec ? L"Auto" : L"OFF",
        g_ontop ? L"ON" : L"OFF"
    };
    int active[8] = { 1, g_rtx, 0, g_normalizer, 0, 0, g_hwdec, g_ontop };

    for (int i = 0; i < 8; i++) {
        int ry = 56 + i * 44;
        g_set_rows[i] = (RECT){ 18, ry, w - 18, ry + 38 };
        ARGB rbg = (g_set_hover == i) ? ARGB_MAKE(255, 36, 28, 34) : ARGB_MAKE(255, 26, 22, 27);
        gp_round_rect(g, 18.0f, (REAL)ry, (REAL)(w - 36), 38.0f, 6.0f, rbg, ARGB_MAKE(255, 48, 38, 46), 1.0f);
        gp_text(g, names[i], f_row, (RectF){ 30.0f, (REAL)ry, (REAL)(w - 170), 38.0f },
                StringAlignmentNear, ARGB_MAKE(255, 228, 224, 232));

        REAL pw = 114.0f;
        REAL px = (REAL)(w - 28) - pw;
        ARGB pbg = active[i] ? ARGB_MAKE(255, 206, 20, 52) : ARGB_MAKE(255, 42, 34, 42);
        gp_round_rect(g, px, (REAL)ry + 6.0f, pw, 26.0f, 5.0f, pbg, 0, 0);
        gp_text(g, vals[i], f_val, (RectF){ px, (REAL)ry + 6.5f, pw, 26.0f },
                StringAlignmentCenter, ARGB_MAKE(255, 248, 244, 248));
    }

    GdipDeleteFont(f_hdr); GdipDeleteFont(f_row); GdipDeleteFont(f_val);
    GdipDeleteFontFamily(ff);
    GdipDeleteGraphics(g);

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old_bmp);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

void rvp_toggle_ontop(void);

static LRESULT CALLBACK settings_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT: paint_settings_window(hwnd); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_MOUSEMOVE: {
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        int nh = -1;
        for (int i = 0; i < 9; i++) if (PtInRect(&g_set_rows[i], pt)) { nh = i; break; }
        if (nh != g_set_hover) { g_set_hover = nh; InvalidateRect(hwnd, NULL, FALSE); }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        if (PtInRect(&g_set_rows[8], pt)) { DestroyWindow(hwnd); return 0; }
        if (PtInRect(&g_set_rows[0], pt)) {
            g_lang_es = !g_lang_es;
            save_config();
            InvalidateRect(hwnd, NULL, FALSE);
            if (g_sync_hwnd) InvalidateRect(g_sync_hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[1], pt)) {
            push_event(EV_RTX, 0);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[2], pt)) {
            set_speaker_mode((g_speaker_mode + 1) % 6);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[3], pt)) {
            g_normalizer = !g_normalizer;
            apply_normalizer();
            save_config();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[4], pt)) {
            g_sub_size = (g_sub_size + 1) % 4;
            apply_sub_size();
            save_config();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[5], pt)) {
            g_seek_idx = (g_seek_idx + 1) % 4;
            save_config();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[6], pt)) {
            g_hwdec = !g_hwdec;
            if (g_mpv) mpv_set_property_string(g_mpv, "hwdec", g_hwdec ? "auto-safe" : "no");
            save_config();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        if (PtInRect(&g_set_rows[7], pt)) {
            rvp_toggle_ontop();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE || wp == VK_F5) DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        g_settings_hwnd = NULL;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void rvp_open_settings(void) {
    if (g_settings_hwnd && IsWindow(g_settings_hwnd)) {
        DestroyWindow(g_settings_hwnd);
        return;
    }
    HINSTANCE hinst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.lpfnWndProc = settings_wnd_proc;
    wc.hInstance = hinst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.lpszClassName = L"BloodPlayerSettings";
    RegisterClassExW(&wc);

    int sw = 440, sh = 422;
    RECT pr;
    GetWindowRect(g_hwnd, &pr);
    int px = pr.left + ((pr.right - pr.left) - sw) / 2;
    int py = pr.top + ((pr.bottom - pr.top) - sh) / 2;
    g_settings_hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW, L"BloodPlayerSettings", L"Settings",
        WS_POPUP | WS_VISIBLE,
        px, py, sw, sh, g_hwnd, NULL, hinst, NULL);
    if (g_settings_hwnd) {
        int corner = 2; // DWMWCP_ROUND
        DwmSetWindowAttribute(g_settings_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        ShowWindow(g_settings_hwnd, SW_SHOW);
        UpdateWindow(g_settings_hwnd);
    }
}

// ===== Exported FFI functions =====

int32_t rvp_init(int32_t width, int32_t height) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    enable_dark_menus();
    init_beep_wav();
    load_config();
    g_last_mouse_move = GetTickCount();

    GdiplusStartupInput gdip_in = { 1, NULL, FALSE, FALSE };
    GdiplusStartup(&g_gdip_token, &gdip_in, NULL);

    HINSTANCE hinst = GetModuleHandleW(NULL);

    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = wnd_proc;
    wc.hInstance = hinst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.lpszClassName = L"RvpBloodMain";
    RegisterClassExW(&wc);

    WNDCLASSEXW vwc = { sizeof(WNDCLASSEXW) };
    vwc.lpfnWndProc = video_proc;
    vwc.hInstance = hinst;
    vwc.lpszClassName = L"RvpBloodVideo";
    RegisterClassExW(&vwc);

    g_hwnd = CreateWindowExW(
        WS_EX_ACCEPTFILES, L"RvpBloodMain", L"Bloody Player",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        NULL, NULL, hinst, NULL);
    if (!g_hwnd) return -1;

    HICON ico_big = (HICON)LoadImageW(hinst, MAKEINTRESOURCEW(1), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
    HICON ico_sml = (HICON)LoadImageW(hinst, MAKEINTRESOURCEW(1), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
    if (ico_big) SendMessageW(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)ico_big);
    if (ico_sml) SendMessageW(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)ico_sml);

    BOOL dark = TRUE;
    DwmSetWindowAttribute(g_hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    int corner = 2; // DWMWCP_ROUND
    DwmSetWindowAttribute(g_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
    COLORREF border_col = RGB(58, 22, 30);
    DwmSetWindowAttribute(g_hwnd, DWMWA_BORDER_COLOR, &border_col, sizeof(border_col));

    g_video_hwnd = CreateWindowExW(
        0, L"RvpBloodVideo", L"",
        WS_CHILD | WS_DISABLED,
        0, TITLE_HEIGHT, 1, 1,
        g_hwnd, NULL, hinst, NULL);
    if (!g_video_hwnd) return -2;

    g_mpv = mpv_create();
    if (!g_mpv) return -3;

    int64_t wid = (int64_t)(intptr_t)g_video_hwnd;
    mpv_set_option(g_mpv, "wid", MPV_FORMAT_INT64, &wid);
    mpv_set_option_string(g_mpv, "vo", "gpu-next");
    mpv_set_option_string(g_mpv, "gpu-context", "d3d11");
    mpv_set_option_string(g_mpv, "d3d11-flip", "no");
    mpv_set_option_string(g_mpv, "hwdec", g_hwdec ? "auto-safe" : "no");
    mpv_set_option_string(g_mpv, "keep-open", "yes");
    mpv_set_option_string(g_mpv, "osc", "no");
    mpv_set_option_string(g_mpv, "osd-bar", "no");
    mpv_set_option_string(g_mpv, "audio-display", "embedded-first");
    mpv_set_option_string(g_mpv, "image-display-duration", "inf");
    mpv_set_option_string(g_mpv, "background-color", "#0d0b0f");
    const char *spk_names[6] = { "auto-safe", "mono", "stereo", "2.1", "5.1", "7.1" };
    mpv_set_option_string(g_mpv, "audio-channels", spk_names[g_speaker_mode]);

    if (mpv_initialize(g_mpv) < 0) return -4;

    mpv_set_property(g_mpv, "volume", MPV_FORMAT_DOUBLE, &g_vol);
    if (g_rtx) mpv_set_property_string(g_mpv, "vf", "d3d11vpp=scaling-mode=nvidia:scale=2.0");
    apply_sub_size();
    apply_normalizer();

    mpv_observe_property(g_mpv, 1, "time-pos", MPV_FORMAT_DOUBLE);
    mpv_observe_property(g_mpv, 2, "duration", MPV_FORMAT_DOUBLE);
    mpv_observe_property(g_mpv, 3, "pause", MPV_FORMAT_FLAG);
    mpv_observe_property(g_mpv, 4, "volume", MPV_FORMAT_DOUBLE);
    mpv_observe_property(g_mpv, 5, "mute", MPV_FORMAT_FLAG);
    mpv_observe_property(g_mpv, 6, "media-title", MPV_FORMAT_STRING);
    mpv_observe_property(g_mpv, 7, "metadata/by-key/artist", MPV_FORMAT_STRING);
    mpv_observe_property(g_mpv, 8, "video-params/w", MPV_FORMAT_INT64);

    SetWindowPos(g_hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
    layout_children();

    // Open file passed on command line (double-click / Open With)
    int argc = 0;
    LPWSTR *argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv) {
        if (argc > 1 && argv[1][0] != L'-') {
            WideCharToMultiByte(CP_UTF8, 0, argv[1], -1, g_last_path, sizeof(g_last_path), NULL, NULL);
            push_event(EV_DROPPED_FILE, 0);
        }
        LocalFree(argv);
    }
    return 0;
}

int32_t rvp_poll_event(void) {
    MSG msg;
    while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            g_running = 0;
            return EV_QUIT;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_mpv) {
        int dirty = 0;
        for (;;) {
            mpv_event *ev = mpv_wait_event(g_mpv, 0.0);
            if (!ev || ev->event_id == MPV_EVENT_NONE) break;
            if (ev->event_id == MPV_EVENT_PROPERTY_CHANGE) {
                mpv_event_property *p = (mpv_event_property *)ev->data;
                if (strcmp(p->name, "video-params/w") == 0) {
                    int has_art = (p->format == MPV_FORMAT_INT64 && p->data && (*(int64_t *)p->data > 0)) ? 1 : 0;
                    if (has_art != g_has_cover_art) {
                        g_has_cover_art = has_art;
                        if (g_audio_mode) layout_children();
                    }
                } else if (p->format == MPV_FORMAT_DOUBLE && p->data) {
                    if (strcmp(p->name, "time-pos") == 0 && !g_dragging_seek) { g_pos = *(double *)p->data; dirty = 1; }
                    else if (strcmp(p->name, "duration") == 0) { g_dur = *(double *)p->data; dirty = 1; }
                    else if (strcmp(p->name, "volume") == 0 && !g_dragging_vol) { g_vol = *(double *)p->data; dirty = 1; }
                } else if (p->format == MPV_FORMAT_FLAG && p->data) {
                    if (strcmp(p->name, "pause") == 0) { g_playing = g_has_media && !(*(int *)p->data); dirty = 1; }
                    else if (strcmp(p->name, "mute") == 0) { g_muted = *(int *)p->data; dirty = 1; }
                } else if (p->format == MPV_FORMAT_STRING && p->data) {
                    const char *s = *(const char **)p->data;
                    if (s && s[0]) {
                        if (strcmp(p->name, "media-title") == 0) {
                            MultiByteToWideChar(CP_UTF8, 0, s, -1, g_track_title, 256);
                            dirty = 1;
                        } else if (strcmp(p->name, "metadata/by-key/artist") == 0) {
                            MultiByteToWideChar(CP_UTF8, 0, s, -1, g_track_artist, 256);
                            dirty = 1;
                        }
                    }
                }
            } else if (ev->event_id == MPV_EVENT_END_FILE) {
                mpv_event_end_file *ef = (mpv_event_end_file *)ev->data;
                if (ef && ef->reason == MPV_END_FILE_REASON_EOF) {
                    push_event(EV_EOF, 0);
                }
            }
        }
        if (dirty && g_bar_visible) {
            InvalidateRect(g_hwnd, NULL, FALSE);
        }
    }

    if (g_fullscreen && !g_bar_visible && !g_cursor_hidden && (GetTickCount() - g_last_mouse_move > 2000)) {
        ShowCursor(FALSE);
        g_cursor_hidden = 1;
    }

    if (g_ev_head != g_ev_tail) {
        int32_t k = g_ev_q[g_ev_head].kind;
        g_ev_head = (g_ev_head + 1) % MAX_EVENTS;
        return k;
    }

    Sleep(8);
    return EV_NONE;
}

void rvp_sync_ui(int32_t shuffle, int32_t repeat, int32_t rtx) {
    g_shuffle = shuffle;
    g_repeat = repeat;
    if (g_rtx != rtx) {
        g_rtx = rtx;
        save_config();
    }
    if (g_hwnd && g_bar_visible) InvalidateRect(g_hwnd, NULL, FALSE);
    if (g_settings_hwnd) InvalidateRect(g_settings_hwnd, NULL, FALSE);
}

void rvp_toggle_fullscreen(void) {
    set_fullscreen(!g_fullscreen);
}

void rvp_toggle_ontop(void) {
    g_ontop = !g_ontop;
    if (g_hwnd && !g_fullscreen) {
        SetWindowPos(g_hwnd, g_ontop ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static void switch_audio_mode(int enable) {
    if (!g_hwnd || g_audio_mode == enable) return;
    if (g_fullscreen && enable) set_fullscreen(0);
    g_audio_mode = enable;
    RECT r;
    GetWindowRect(g_hwnd, &r);
    int cx = (r.left + r.right) / 2;
    int cy = (r.top + r.bottom) / 2;
    int nw = enable ? 380 : 1100;
    int nh = enable ? 540 : 680;
    if (enable) {
        g_bar_visible = 1;
        SetTimer(g_hwnd, 2, 33, NULL);
    } else {
        KillTimer(g_hwnd, 2);
    }
    SetWindowPos(g_hwnd, NULL, cx - nw / 2, cy - nh / 2, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
    layout_children();
}

static int has_ext_ci(const char *path, const char *ext);

static int is_audio_ext(const char *path) {
    return has_ext_ci(path, ".mp3") || has_ext_ci(path, ".m4a") ||
           has_ext_ci(path, ".aac") || has_ext_ci(path, ".flac") ||
           has_ext_ci(path, ".wav") || has_ext_ci(path, ".ogg") ||
           has_ext_ci(path, ".opus") || has_ext_ci(path, ".mka") ||
           has_ext_ci(path, ".wma");
}

void rvp_mpv_cmd1(const char *a) {
    if (!g_mpv) return;
    if (strcmp(a, "stop") == 0) {
        g_has_media = 0;
        g_has_cover_art = 0;
        g_playing = 0;
        g_pos = 0;
        g_dur = 0;
        if (g_audio_mode) switch_audio_mode(0);
        layout_children();
    }
    const char *args[] = { a, NULL };
    mpv_command(g_mpv, args);
}

void rvp_mpv_cmd2(const char *a, const char *b) {
    if (!g_mpv) return;
    const char *args[] = { a, b, NULL };
    mpv_command(g_mpv, args);
}

void rvp_mpv_cmd3(const char *a, const char *b, const char *c) {
    if (!g_mpv) return;
    const char *args[] = { a, b, c, NULL };
    mpv_command(g_mpv, args);
}

void rvp_mpv_set_str(const char *prop, const char *val) {
    if (!g_mpv) return;
    mpv_set_property_string(g_mpv, prop, val);
}

void rvp_osd(const char *text) {
    if (!g_mpv) return;
    const char *args[] = { "show-text", text, "2000", NULL };
    mpv_command(g_mpv, args);
}

int32_t rvp_open_file_dialog(int32_t kind) {
    wchar_t buf[4096] = {0};
    OPENFILENAMEW ofn = { sizeof(OPENFILENAMEW) };
    ofn.hwndOwner = g_hwnd;
    ofn.lpstrFile = buf;
    ofn.nMaxFile = 4096;
    if (kind == 1) {
        ofn.lpstrFilter = L"Audio\0*.mp3;*.m4a;*.aac;*.ac3;*.dts;*.flac;*.mka;*.ogg;*.opus;*.wav\0All Files\0*.*\0";
        ofn.lpstrTitle = TW(L"Cargar audio externo", L"Load External Audio");
    } else if (kind == 2) {
        ofn.lpstrFilter = L"Subtitles\0*.srt;*.ass;*.ssa;*.vtt;*.sub\0All Files\0*.*\0";
        ofn.lpstrTitle = TW(L"Cargar subtítulo", L"Load Subtitle");
    } else {
        ofn.lpstrFilter = L"Media\0*.mp4;*.mkv;*.avi;*.webm;*.mov;*.wmv;*.flv;*.m4v;*.ts;*.mp3;*.flac;*.wav\0All Files\0*.*\0";
        ofn.lpstrTitle = TW(L"Abrir video", L"Open Video");
    }
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&ofn)) {
        WideCharToMultiByte(CP_UTF8, 0, buf, -1, g_last_path, sizeof(g_last_path), NULL, NULL);
        return 1;
    }
    return 0;
}

static int has_ext_ci(const char *path, const char *ext) {
    size_t pl = strlen(path), el = strlen(ext);
    if (pl < el) return 0;
    return _stricmp(path + pl - el, ext) == 0;
}

void rvp_load_last_path(int32_t kind) {
    if (!g_mpv || g_last_path[0] == 0) return;
    if (kind == 0 && g_has_media && !g_audio_mode) {
        if (has_ext_ci(g_last_path, ".srt") || has_ext_ci(g_last_path, ".ass") ||
            has_ext_ci(g_last_path, ".ssa") || has_ext_ci(g_last_path, ".vtt") ||
            has_ext_ci(g_last_path, ".sub")) {
            kind = 2;
        } else if (is_audio_ext(g_last_path)) {
            kind = 1;
        }
    }
    if (kind == 1) {
        const char *args[] = { "audio-add", g_last_path, "select", NULL };
        mpv_command(g_mpv, args);
        rvp_osd("External audio loaded");
    } else if (kind == 2) {
        const char *args[] = { "sub-add", g_last_path, "select", NULL };
        mpv_command(g_mpv, args);
        rvp_osd("Subtitle loaded");
    } else {
        int want_audio = is_audio_ext(g_last_path);
        // Default title from filename without extension
        const char *slash = strrchr(g_last_path, '\\');
        const char *slash2 = strrchr(g_last_path, '/');
        const char *base = g_last_path;
        if (slash && slash + 1 > base) base = slash + 1;
        if (slash2 && slash2 + 1 > base) base = slash2 + 1;
        char clean[256];
        strncpy_s(clean, sizeof(clean), base, _TRUNCATE);
        char *dot = strrchr(clean, '.');
        if (dot) *dot = '\0';
        MultiByteToWideChar(CP_UTF8, 0, clean, -1, g_track_title, 256);
        wcsncpy_s(g_track_artist, 256, L"Bloody Audio", _TRUNCATE);

        g_has_media = 1;
        g_has_cover_art = 0;
        switch_audio_mode(want_audio);
        layout_children();
        const char *args[] = { "loadfile", g_last_path, "replace", NULL };
        mpv_command(g_mpv, args);
        int flag = 0;
        mpv_set_property(g_mpv, "pause", MPV_FORMAT_FLAG, &flag);
        g_playing = 1;
    }
}

// ===== About & GitHub Auto-Updater Window (Flow Dark Theme) =====

static int run_curl_capture(const char *args_str, char *out_buf, size_t out_cap) {
    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };
    HANDLE rpipe = NULL, wpipe = NULL;
    if (!CreatePipe(&rpipe, &wpipe, &sa, 0)) return 0;
    SetHandleInformation(rpipe, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = { sizeof(STARTUPINFOA) };
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdOutput = wpipe;
    si.hStdError = wpipe;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {0};

    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "curl.exe %s", args_str);
    BOOL ok = CreateProcessA(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    CloseHandle(wpipe);
    if (!ok) {
        CloseHandle(rpipe);
        return 0;
    }
    size_t total = 0;
    DWORD rd = 0;
    while (total + 1 < out_cap && ReadFile(rpipe, out_buf + total, (DWORD)(out_cap - 1 - total), &rd, NULL) && rd > 0) {
        total += rd;
    }
    out_buf[total] = '\0';
    WaitForSingleObject(pi.hProcess, 15000);
    DWORD exit_code = 1;
    GetExitCodeProcess(pi.hProcess, &exit_code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(rpipe);
    return exit_code == 0;
}

static int json_extract_str(const char *json, const char *key, char *dst, size_t cap) {
    char pat[96];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    const char *p = strstr(json, pat);
    if (!p) return 0;
    p = strchr(p + strlen(pat), ':');
    if (!p) return 0;
    p = strchr(p, '"');
    if (!p) return 0;
    p++;
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < cap) dst[i++] = *p++;
    dst[i] = '\0';
    return i > 0;
}

static DWORD WINAPI check_update_thread(LPVOID param) {
    (void)param;
    static char buf[65536];
    if (!run_curl_capture("-sSL --max-time 10 -H \"Accept: application/vnd.github+json\" -H \"User-Agent: Blood-Player\" https://api.github.com/repos/KurosagiStar/Blood-Player/releases/latest", buf, sizeof(buf))) {
        g_upd_state = 5;
        wcsncpy_s(g_upd_msg, 160, TW(L"No se pudo buscar actualizaciones.", L"Could not check for updates."), _TRUNCATE);
        if (g_about_hwnd) InvalidateRect(g_about_hwnd, NULL, FALSE);
        return 0;
    }
    char tag[64] = {0};
    if (!json_extract_str(buf, "tag_name", tag, sizeof(tag))) {
        g_upd_state = 5;
        wcsncpy_s(g_upd_msg, 160, TW(L"No se pudo leer la versión.", L"Could not read release info."), _TRUNCATE);
        if (g_about_hwnd) InvalidateRect(g_about_hwnd, NULL, FALSE);
        return 0;
    }
    const char *ver = (tag[0] == 'v' || tag[0] == 'V') ? tag + 1 : tag;
    if (strcmp(ver, BP_VERSION) == 0) {
        g_upd_state = 2;
        wcsncpy_s(g_upd_msg, 160, TW(L"Ya estás en la última versión.", L"You are on the latest version."), _TRUNCATE);
    } else {
        g_upd_url[0] = '\0';
        g_upd_total = 0;
        // Find -setup.exe browser_download_url and its size
        const char *setup_pos = strstr(buf, "-setup.exe\"");
        if (setup_pos) {
            const char *url_k = setup_pos;
            while (url_k > buf && strncmp(url_k, "\"browser_download_url\"", 22) != 0) url_k--;
            if (strncmp(url_k, "\"browser_download_url\"", 22) == 0) {
                json_extract_str(url_k, "browser_download_url", g_upd_url, sizeof(g_upd_url));
            }
            const char *sz_k = setup_pos;
            while (sz_k > buf && strncmp(sz_k, "\"size\"", 6) != 0) sz_k--;
            if (strncmp(sz_k, "\"size\"", 6) == 0) {
                const char *col = strchr(sz_k, ':');
                if (col) g_upd_total = _atoi64(col + 1);
            }
        }
        if (g_upd_url[0] == '\0') {
            snprintf(g_upd_url, sizeof(g_upd_url), "https://github.com/KurosagiStar/Blood-Player/releases/latest");
        }
        wchar_t wver[64];
        MultiByteToWideChar(CP_UTF8, 0, ver, -1, wver, 64);
        swprintf(g_upd_msg, 160, TW(L"Actualización disponible: v%s", L"Update available: v%s"), wver);
        g_upd_state = 3;
    }
    if (g_about_hwnd) InvalidateRect(g_about_hwnd, NULL, FALSE);
    return 0;
}

static DWORD WINAPI download_update_thread(LPVOID param) {
    (void)param;
    char tmp_dir[MAX_PATH], dest[MAX_PATH];
    GetTempPathA(MAX_PATH, tmp_dir);
    snprintf(dest, sizeof(dest), "%sblood-player-update.exe", tmp_dir);
    DeleteFileA(dest);

    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "curl.exe -sSL -o \"%s\" \"%s\"", dest, g_upd_url);
    STARTUPINFOA si = { sizeof(STARTUPINFOA) };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {0};
    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        g_upd_state = 5;
        wcsncpy_s(g_upd_msg, 160, TW(L"Error al descargar.", L"Download failed."), _TRUNCATE);
        return 0;
    }
    while (WaitForSingleObject(pi.hProcess, 120) == WAIT_TIMEOUT) {
        WIN32_FILE_ATTRIBUTE_DATA fad;
        if (g_upd_total > 0 && GetFileAttributesExA(dest, GetFileExInfoStandard, &fad)) {
            int64_t cur = ((int64_t)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
            g_upd_prog = (double)cur / (double)g_upd_total;
            if (g_upd_prog > 0.99) g_upd_prog = 0.99;
        }
        if (g_about_hwnd) InvalidateRect(g_about_hwnd, NULL, FALSE);
    }
    DWORD ec = 1;
    GetExitCodeProcess(pi.hProcess, &ec);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    if (ec == 0) {
        g_upd_prog = 1.0;
        save_config();
        wchar_t exe_path[MAX_PATH] = {0};
        GetModuleFileNameW(NULL, exe_path, MAX_PATH);
        wchar_t *slash = wcsrchr(exe_path, L'\\');
        if (slash) *slash = L'\0';
        wchar_t wdest[MAX_PATH] = {0};
        MultiByteToWideChar(CP_UTF8, 0, dest, -1, wdest, MAX_PATH);
        wchar_t launch_cmd[MAX_PATH * 3];
        // NSIS requires /D= to be the last parameter and unquoted
        swprintf(launch_cmd, MAX_PATH * 3, L"\"%s\" /S /D=%s", wdest, exe_path);
        STARTUPINFOW lsi = { sizeof(STARTUPINFOW) };
        PROCESS_INFORMATION lpi = {0};
        if (CreateProcessW(NULL, launch_cmd, NULL, NULL, FALSE, 0, NULL, NULL, &lsi, &lpi)) {
            CloseHandle(lpi.hProcess);
            CloseHandle(lpi.hThread);
            ExitProcess(0);
        }
        push_event(EV_QUIT, 0);
    } else {
        g_upd_state = 5;
        wcsncpy_s(g_upd_msg, 160, TW(L"Error al descargar.", L"Download failed."), _TRUNCATE);
        if (g_about_hwnd) InvalidateRect(g_about_hwnd, NULL, FALSE);
    }
    return 0;
}

static void paint_about_window(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) { EndPaint(hwnd, &ps); return; }

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old_bmp = SelectObject(mem, bmp);

    GpGraphics *g = NULL;
    GdipCreateFromHDC(mem, &g);
    GdipSetSmoothingMode(g, SmoothingModeAntiAlias);
    GdipSetTextRenderingHint(g, TextRenderingHintClearTypeGridFit);

    gp_round_rect(g, 0.5f, 0.5f, (REAL)w - 1.0f, (REAL)h - 1.0f, 8.0f,
                  ARGB_MAKE(255, 20, 17, 21), ARGB_MAKE(255, 76, 30, 42), 1.2f);

    GpFontFamily *ff = create_font_family_fallback(L"Bahnschrift", L"Segoe UI");
    GpFontFamily *ff_m = create_font_family_fallback(L"Cascadia Mono", L"Consolas");
    GpFont *f_title = NULL, *f_ver = NULL, *f_desc = NULL, *f_btn = NULL;
    GdipCreateFont(ff, 19.0f, FontStyleBold, UnitPixel, &f_title);
    GdipCreateFont(ff_m, 12.5f, FontStyleRegular, UnitPixel, &f_ver);
    GdipCreateFont(ff, 12.0f, FontStyleRegular, UnitPixel, &f_desc);
    GdipCreateFont(ff, 11.5f, FontStyleBold, UnitPixel, &f_btn);

    // Close button
    g_about_btns[2] = (RECT){ w - 34, 10, w - 10, 34 };
    if (g_about_hover == 2) {
        gp_round_rect(g, (REAL)(w - 34), 10.0f, 24.0f, 24.0f, 4.0f, ARGB_MAKE(255, 196, 24, 48), 0, 0);
    }
    {
        REAL cx = (REAL)(w - 22), cy = 22.0f;
        GpPen *xp = make_pen(ARGB_MAKE(255, 220, 216, 224), 1.4f);
        GdipDrawLine(g, xp, cx - 4.0f, cy - 4.0f, cx + 4.0f, cy + 4.0f);
        GdipDrawLine(g, xp, cx + 4.0f, cy - 4.0f, cx - 4.0f, cy + 4.0f);
        GdipDeletePen(xp);
    }

    // Ruby crystal icon + title + version
    draw_ruby_crystal_mark(g, (REAL)w * 0.5f, 46.0f, 26.0f);
    gp_text(g, L"Bloody Player", f_title, (RectF){ 20.0f, 78.0f, (REAL)(w - 40), 26.0f },
            StringAlignmentCenter, ARGB_MAKE(255, 244, 240, 246));
    gp_text(g, L"v" BP_VERSION L"  •  Blood + Win32 + libmpv", f_ver,
            (RectF){ 20.0f, 104.0f, (REAL)(w - 40), 20.0f },
            StringAlignmentCenter, ARGB_MAKE(255, 168, 160, 174));
    gp_text(g, TW(L"Reproductor nativo ultraligero con Borderless Fullscreen y RTX VSR.",
                  L"Ultra-lightweight native player with Borderless Fullscreen & RTX VSR."),
            f_desc, (RectF){ 20.0f, 128.0f, (REAL)(w - 40), 20.0f },
            StringAlignmentCenter, ARGB_MAKE(255, 140, 134, 146));

    // Action buttons: Check for Updates + Install Update (when available)
    int show_install = (g_upd_state == 3);
    int by = 166;
    if (show_install) {
        g_about_btns[0] = (RECT){ 24, by, w / 2 - 6, by + 32 };
        g_about_btns[1] = (RECT){ w / 2 + 6, by, w - 24, by + 32 };
    } else {
        g_about_btns[0] = (RECT){ (w - 200) / 2, by, (w + 200) / 2, by + 32 };
        g_about_btns[1] = (RECT){ 0, 0, 0, 0 };
    }

    // Check button
    {
        RECT r = g_about_btns[0];
        ARGB bg = (g_about_hover == 0) ? ARGB_MAKE(255, 48, 36, 44) : ARGB_MAKE(255, 32, 26, 32);
        gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top),
                      6.0f, bg, ARGB_MAKE(255, 62, 50, 58), 1.0f);
        gp_text(g, TW(L"Buscar actualizaciones", L"Check for Updates"), f_btn,
                (RectF){ (REAL)r.left, (REAL)r.top + 0.5f, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top) },
                StringAlignmentCenter, ARGB_MAKE(255, 236, 232, 240));
    }
    if (show_install) {
        RECT r = g_about_btns[1];
        ARGB bg = (g_about_hover == 1) ? ARGB_MAKE(255, 236, 28, 60) : ARGB_MAKE(255, 206, 18, 48);
        gp_round_rect(g, (REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top),
                      6.0f, bg, ARGB_MAKE(255, 255, 96, 122), 1.0f);
        gp_text(g, TW(L"Instalar actualización", L"Install Update"), f_btn,
                (RectF){ (REAL)r.left, (REAL)r.top + 0.5f, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top) },
                StringAlignmentCenter, ARGB_MAKE(255, 255, 255, 255));
    }

    // Status text & download progress bar
    if (g_upd_state == 4) {
        wchar_t pbuf[64];
        swprintf(pbuf, 64, TW(L"Descargando actualización... %d%%", L"Downloading update... %d%%"),
                 (int)round(g_upd_prog * 100.0));
        gp_text(g, pbuf, f_desc, (RectF){ 24.0f, 208.0f, (REAL)(w - 48), 18.0f },
                StringAlignmentCenter, ARGB_MAKE(255, 232, 228, 236));
        REAL pw = (REAL)(w - 48);
        gp_round_rect(g, 24.0f, 232.0f, pw, 6.0f, 3.0f, ARGB_MAKE(255, 48, 28, 34), 0, 0);
        if (g_upd_prog > 0.01) {
            gp_round_rect(g, 24.0f, 232.0f, (REAL)(pw * g_upd_prog), 6.0f, 3.0f, ARGB_MAKE(255, 224, 24, 56), 0, 0);
        }
    } else if (g_upd_msg[0] != 0) {
        ARGB scol = (g_upd_state == 3) ? ARGB_MAKE(255, 245, 56, 88) : ARGB_MAKE(255, 178, 172, 184);
        gp_text(g, g_upd_msg, f_desc, (RectF){ 24.0f, 212.0f, (REAL)(w - 48), 22.0f },
                StringAlignmentCenter, scol);
    }

    GdipDeleteFont(f_title); GdipDeleteFont(f_ver); GdipDeleteFont(f_desc); GdipDeleteFont(f_btn);
    GdipDeleteFontFamily(ff); GdipDeleteFontFamily(ff_m);
    GdipDeleteGraphics(g);

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old_bmp);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

static LRESULT CALLBACK about_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT: paint_about_window(hwnd); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_MOUSEMOVE: {
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        int nh = -1;
        for (int i = 0; i < 3; i++) if (PtInRect(&g_about_btns[i], pt)) { nh = i; break; }
        if (nh != g_about_hover) { g_about_hover = nh; InvalidateRect(hwnd, NULL, FALSE); }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        if (PtInRect(&g_about_btns[2], pt)) { DestroyWindow(hwnd); return 0; }
        if (PtInRect(&g_about_btns[0], pt) && g_upd_state != 1 && g_upd_state != 4) {
            g_upd_state = 1;
            wcsncpy_s(g_upd_msg, 160, TW(L"Buscando actualizaciones...", L"Checking for updates..."), _TRUNCATE);
            InvalidateRect(hwnd, NULL, FALSE);
            CreateThread(NULL, 0, check_update_thread, NULL, 0, NULL);
            return 0;
        }
        if (g_upd_state == 3 && PtInRect(&g_about_btns[1], pt)) {
            if (strstr(g_upd_url, "-setup.exe") != NULL) {
                g_upd_state = 4;
                g_upd_prog = 0.0;
                InvalidateRect(hwnd, NULL, FALSE);
                CreateThread(NULL, 0, download_update_thread, NULL, 0, NULL);
            } else {
                ShellExecuteA(NULL, "open", g_upd_url, NULL, NULL, SW_SHOWNORMAL);
            }
            return 0;
        }
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        g_about_hwnd = NULL;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void rvp_show_about(void) {
    if (g_about_hwnd && IsWindow(g_about_hwnd)) {
        SetForegroundWindow(g_about_hwnd);
        return;
    }
    g_upd_state = 0;
    g_upd_msg[0] = 0;
    g_upd_prog = 0.0;

    HINSTANCE hinst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.lpfnWndProc = about_wnd_proc;
    wc.hInstance = hinst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.lpszClassName = L"BloodPlayerAbout";
    RegisterClassExW(&wc);

    int sw = 420, sh = 264;
    RECT pr;
    GetWindowRect(g_hwnd, &pr);
    int px = pr.left + ((pr.right - pr.left) - sw) / 2;
    int py = pr.top + ((pr.bottom - pr.top) - sh) / 2;
    g_about_hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW, L"BloodPlayerAbout", L"About Blood Player",
        WS_POPUP | WS_VISIBLE,
        px, py, sw, sh, g_hwnd, NULL, hinst, NULL);
    if (g_about_hwnd) {
        int corner = 2; // DWMWCP_ROUND
        DwmSetWindowAttribute(g_about_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        ShowWindow(g_about_hwnd, SW_SHOW);
        UpdateWindow(g_about_hwnd);
    }
}

void rvp_shutdown(void) {
    save_config();
    if (g_about_hwnd) {
        DestroyWindow(g_about_hwnd);
        g_about_hwnd = NULL;
    }
    if (g_settings_hwnd) {
        DestroyWindow(g_settings_hwnd);
        g_settings_hwnd = NULL;
    }
    if (g_sync_hwnd) {
        DestroyWindow(g_sync_hwnd);
        g_sync_hwnd = NULL;
    }
    if (g_mpv) {
        mpv_terminate_destroy(g_mpv);
        g_mpv = NULL;
    }
    if (g_hwnd) {
        DestroyWindow(g_hwnd);
        g_hwnd = NULL;
    }
    if (g_gdip_token) {
        GdiplusShutdown(g_gdip_token);
        g_gdip_token = 0;
    }
}
