# Bloody Player

**A fast, minimalist, native Windows video & audio player written in [Blood](https://github.com/anomalyco/blood) + Win32 + GDI+ + libmpv.**

- **Ultra-lightweight & instant startup:** ~110 KB native executable (zero Qt/Electron overhead).
- **Flow Crimson UI:** Custom frameless dark obsidian window with Windows 11 rounded corners, faceted ruby crystal icon, `Bahnschrift` + `Cascadia Mono` typography, and dark native popup menus.
- **Dedicated Audio Mode:** Opening audio files (`.mp3`, `.flac`, `.wav`, `.m4a`, `.aac`, `.ogg`, `.opus`, `.mka`, `.wma`) automatically switches to a compact vertical music card with embedded cover art (or an animated crimson ruby diamond + waveform fallback), centered title/artist, and centered volume controls.
- **Instant Borderless Fullscreen (0 ms):** True borderless fullscreen with `d3d11-flip=no` — smooth, zero-freeze screen sharing in Discord.
- **RTX Video Super Resolution:** One-click `RTX` toggle pill (`d3d11vpp=scaling-mode=nvidia`).
- **Audio & Subtitles:** Grouped Audio Tracks menu with Load External Audio, live Output Mode (`Auto`, `Mono`, `Stereo`, `2.1`, `5.1`, `7.1`), floating **Audio Sync** bar with draggable horizontal spectrum + audiovisual test pulse, and smart drag-and-drop.
- **Settings (`F5`), Bilingual (EN/ES) & Auto-Updater:** Language toggle, RTX VSR, Output Mode, Audio Normalizer, Subtitle Size, Seek Step (`3s / 5s / 10s / 30s`), Hardware Decoding, Always on Top, and unattended silent updates from GitHub Releases.

Download the latest Windows installer from [Releases](https://github.com/KurosagiStar/Blood-Player/releases/latest).

---

## Español

**Reproductor de video y audio nativo, rápido y minimalista para Windows escrito en [Blood](https://github.com/anomalyco/blood) + Win32 + GDI+ + libmpv.**

- **Ultraligero e inicio instantáneo:** ejecutable nativo de ~110 KB (sin Qt ni Electron).
- **Interfaz Flow Carmesí:** ventana oscura sin bordes nativos con esquinas redondeadas de Windows 11, ícono cristal rubí, tipografía `Bahnschrift` + `Cascadia Mono` y menús nativos oscuros.
- **Modo Audio dedicado:** al abrir archivos de audio (`.mp3`, `.flac`, `.wav`, `.m4a`, `.aac`, `.ogg`, `.opus`, `.mka`, `.wma`) cambia automáticamente a una tarjeta vertical compacta con carátula embebida (o diamante rubí animado con espectro si no trae imagen), título/artista centrados y control de volumen centrado.
- **Pantalla completa Borderless instantánea (0 ms):** sin cambio de modo exclusivo y con `d3d11-flip=no`, fluido al transmitir en Discord.
- **RTX Video Super Resolution:** botón `RTX` directo en la barra inferior.
- **Audio y Subtítulos:** menú de pistas con carga de audio externo, **Modo de salida** en tiempo real (`Auto`, `Mono`, `Estéreo`, `2.1`, `5.1`, `7.1`), barra flotante de **Sincronización de audio** con espectro horizontal arrastrable + test audiovisual, y arrastrar/soltar inteligente.
- **Ajustes (`F5`), Bilingüe (ES/EN) y Auto-actualización:** selector de idioma, RTX VSR, Modo de salida, Normalizador de audio, Tamaño de subtítulos, Paso de salto (`3s / 5s / 10s / 30s`), Decodificación por hardware, Siempre visible y actualizaciones desatendidas desde GitHub Releases.

Descargá el instalador en [Releases](https://github.com/KurosagiStar/Blood-Player/releases/latest).

---

## Build from source

Requires [Blood](https://github.com/anomalyco/blood) (`v0.0.28+`), Clang/LLD, Windows SDK, and `libmpv` (`include/`, `mpv.lib`, `libmpv-2.dll`) in `vendor/libmpv/`.

```powershell
blood build --release -o target\BloodyPlayer.exe
Copy-Item vendor\libmpv\libmpv-2.dll target\
```
