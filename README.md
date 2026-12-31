# Blood Player

**A fast, minimalist, native Windows video player written in [Blood](https://github.com/anomalyco/blood) + Win32 + GDI+ + libmpv.**

- **Ultra-lightweight & instant startup:** ~110 KB native executable (zero Qt/Electron overhead).
- **Flow Crimson UI:** Custom frameless dark obsidian window with Windows 11 rounded corners, faceted ruby crystal icon, `Bahnschrift` + `Cascadia Mono` typography, and dark native popup menus.
- **Instant Borderless Fullscreen (0 ms):** True borderless fullscreen with `d3d11-flip=no` — smooth, zero-freeze screen sharing in Discord.
- **RTX Video Super Resolution:** One-click `RTX` toggle pill (`d3d11vpp=scaling-mode=nvidia`).
- **Audio & Subtitles:** Grouped Audio Tracks menu with Load External Audio, Output Mode (`Auto`, `Mono`, `Stereo`, `2.1`, `5.1`, `7.1`), floating **Audio Sync** bar with draggable horizontal spectrum + audiovisual test pulse, and smart drag-and-drop for videos, external audio, and subtitles.
- **Settings (`F5`) & Bilingual (EN/ES):** Language toggle (`English` / `Español`), RTX VSR, Output Mode, Audio Normalizer, Subtitle Size, Seek Step (`3s / 5s / 10s / 30s`), Hardware Decoding, and Always on Top — auto-saved to `%APPDATA%\BloodPlayer\config.ini`.

Download the latest Windows installer or portable ZIP from [Releases](https://github.com/KurosagiStar/Blood-Player/releases/latest).

---

## Español

**Reproductor de video nativo, rápido y minimalista para Windows escrito en [Blood](https://github.com/anomalyco/blood) + Win32 + GDI+ + libmpv.**

- **Ultraligero e inicio instantáneo:** ejecutable nativo de ~110 KB (sin Qt ni Electron).
- **Interfaz Flow Carmesí:** ventana oscura sin bordes nativos con esquinas redondeadas de Windows 11, ícono cristal rubí, tipografía `Bahnschrift` + `Cascadia Mono` y menús nativos oscuros.
- **Pantalla completa Borderless instantánea (0 ms):** sin cambio de modo exclusivo y con `d3d11-flip=no`, fluido al transmitir en Discord.
- **RTX Video Super Resolution:** botón `RTX` directo en la barra inferior.
- **Audio y Subtítulos:** menú de pistas con carga de audio externo, **Modo de salida** (`Auto`, `Mono`, `Estéreo`, `2.1`, `5.1`, `7.1`), barra flotante de **Sincronización de audio** con espectro horizontal arrastrable + test audiovisual, y arrastrar/soltar inteligente.
- **Ajustes (`F5`) y Bilingüe (ES/EN):** selector de idioma, RTX VSR, Modo de salida, Normalizador de audio, Tamaño de subtítulos, Paso de salto (`3s / 5s / 10s / 30s`), Decodificación por hardware y Siempre visible.

Descargá el instalador o ZIP portable en [Releases](https://github.com/KurosagiStar/Blood-Player/releases/latest).

---

## Build from source

Requires [Blood](https://github.com/anomalyco/blood) (`v0.0.28+`), Clang/LLD, Windows SDK, and `libmpv` (`include/`, `mpv.lib`, `libmpv-2.dll`) in `vendor/libmpv/`.

```powershell
blood build --release -o target\BloodPlayer.exe
Copy-Item vendor\libmpv\libmpv-2.dll target\
```
