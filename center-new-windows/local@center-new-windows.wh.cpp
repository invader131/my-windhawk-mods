// ==WindhawkMod==
// @id              center-new-windows
// @name            Center New Windows
// @name:pt-BR      Centralizar Novas Janelas Automaticamente
// @name:es         Centrar Nuevas Ventanas Automáticamente
// @description     Opens all new windows centered on the screen, including UWP and WinUI apps
// @description:pt-BR Abre todas as novas janelas centralizadas na tela, incluindo apps UWP e WinUI
// @description:es  Abre todas las ventanas nuevas centradas en la pantalla, incluyendo apps UWP y WinUI
// @version         1.0.2
// @author          crazyboyybs
// @github          https://github.com/crazyboyybs
// @include         *
// @exclude         photoshop.exe
// @exclude         shellexperiencehost.exe
// @exclude         startmenuexperiencehost.exe
// @exclude         searchhost.exe
// @exclude         lockapp.exe
// @exclude         systemsettings.exe
// @exclude         textinputhost.exe
// @exclude         widgets.exe
// @exclude         phoneexperiencehost.exe
// @exclude         gamebarpresencewriter.exe
// @exclude         runtimebroker.exe
// @exclude         dllhost.exe
// @exclude         sihost.exe
// @exclude         taskhostw.exe
// @exclude         ctfmon.exe
// @exclude         credentialuibroker.exe
// @exclude         windowsterminal.exe
// @exclude         backgroundtaskhost.exe
// @exclude         securityhealthsystray.exe
// @exclude         onedrive.exe
// @exclude         mspcmanager.exe
// @exclude         msedgewebview2.exe
// @exclude         conhost.exe
// @exclude         svchost.exe
// @compilerOptions -luser32 -ldwmapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- fadeTrickEnabled: false
  $name: Enable Fade Trick
  $name:pt-BR: Ativar Fade Trick
  $name:es: Activar Fade Trick
  $description: >
    When enabled, the window is made transparent before being shown, then
    repositioned while invisible, becoming visible only after the delay below.
    Use this if an app overrides the centered position after ShowWindow,
    causing a visible jump.
  $description:pt-BR: >
    Quando ativado, a janela é tornada transparente antes de ser exibida e
    reposicionada enquanto invisível, tornando-se visível apenas após o
    atraso abaixo. Use isso se um aplicativo sobrescreve a posição
    centralizada após o ShowWindow, causando um salto visível.
  $description:es: >
    Cuando está activado, la ventana se vuelve transparente antes de
    mostrarse y se reposiciona mientras es invisible, haciéndose visible
    solo después del retraso indicado. Úsalo si una aplicación anula la
    posición centrada después de ShowWindow, causando un salto visible.
- fadeDelayMs: 25
  $name: Fade delay (ms)
  $name:pt-BR: Atraso do fade (ms)
  $name:es: Retraso del fade (ms)
  $description: >
    Only used when Fade Trick is enabled above.
    How many milliseconds the window stays fully transparent while being
    repositioned to its centered position. One frame at 60 Hz takes ~16 ms;
    the default of 25 ms adds a small safety margin so the repositioned
    frame is fully composited before the window becomes visible again.
    Safe range: 1–500. Values below 16 may cause a brief flash on slow GPUs.
  $description:pt-BR: >
    Usado apenas quando o Fade Trick acima está ativo.
    Define por quantos milissegundos a janela permanece completamente
    transparente enquanto é reposicionada para o centro da tela. Um quadro
    a 60 Hz dura ~16 ms; o padrão de 25 ms adiciona uma margem de segurança
    para que o quadro reposicionado seja totalmente composto antes de a
    janela voltar a ficar visível. Intervalo seguro: 1–500. Valores abaixo
    de 16 podem causar um flash breve em GPUs lentas.
  $description:es: >
    Solo se usa cuando el Fade Trick de arriba está activado.
    Define cuántos milisegundos permanece la ventana completamente
    transparente mientras se reposiciona al centro de la pantalla. Un
    fotograma a 60 Hz dura ~16 ms; el valor predeterminado de 25 ms agrega
    un margen de seguridad para que el fotograma reposicionado esté
    totalmente compuesto antes de que la ventana vuelva a ser visible.
    Rango seguro: 1–500. Valores por debajo de 16 pueden causar un destello
    breve en GPUs lentas.
- resizeEnabled: false
  $name: Resize windows to default size
  $name:pt-BR: Redimensionar janelas para tamanho padrão
  $name:es: Redimensionar ventanas al tamaño predeterminado
  $description: >
    When enabled, new windows are resized to the width and height defined
    below before being centered. The app may also override this if it
    enforces its own minimum or fixed size. Dialogs (see below) are never
    resized. UWP windows are never resized.
  $description:pt-BR: >
    Quando ativado, as novas janelas são redimensionadas para a largura e
    altura definidas abaixo antes de serem centralizadas. O aplicativo também
    pode ignorar isso se impuser seu próprio tamanho mínimo ou fixo.
    Diálogos (veja abaixo) nunca são redimensionados. Janelas UWP nunca
    são redimensionadas.
  $description:es: >
    Cuando está activado, las nuevas ventanas se redimensionan al ancho y
    alto definidos a continuación antes de centrarse. La aplicación también
    puede ignorar esto si impone su propio tamaño mínimo o fijo. Los
    diálogos (ver abajo) nunca se redimensionan. Las ventanas UWP nunca
    se redimensionan.
- resizeWidth: 1024
  $name: Default width (px)
  $name:pt-BR: Largura padrão (px)
  $name:es: Ancho predeterminado (px)
  $description: Target window width in pixels when resizing is enabled.
  $description:pt-BR: Largura alvo da janela em pixels quando o redimensionamento está ativado.
  $description:es: Ancho objetivo de la ventana en píxeles cuando el redimensionamiento está activado.
- resizeHeight: 768
  $name: Default height (px)
  $name:pt-BR: Altura padrão (px)
  $name:es: Alto predeterminado (px)
  $description: Target window height in pixels when resizing is enabled.
  $description:pt-BR: Altura alvo da janela em pixels quando o redimensionamento está ativado.
  $description:es: Alto objetivo de la ventana en píxeles cuando el redimensionamiento está activado.
- centerDialogs: false
  $name: Always center dialogs (file picker, Save As, Open…)
  $name:pt-BR: Sempre centralizar diálogos (seletor de arquivo, Salvar como, Abrir…)
  $name:es: Centrar siempre los diálogos (selector de archivo, Guardar como, Abrir…)
  $description: >
    When enabled, owned Win32 dialogs (window class #32770) are always
    centered on the screen every time they appear, regardless of where the
    parent application places them. This covers the file picker (Save As,
    Open File), print dialogs, font pickers, and other standard Win32
    dialogs. Dialogs are never resized. Note: this setting affects all
    standard Win32 dialogs, not only file pickers.
  $description:pt-BR: >
    Quando ativado, diálogos Win32 owned (classe de janela #32770) são
    sempre centralizados na tela toda vez que aparecem, independentemente
    de onde o aplicativo pai os posiciona. Isso cobre o seletor de arquivo
    (Salvar como, Abrir arquivo), diálogos de impressão, seletores de
    fonte e outros diálogos Win32 padrão. Diálogos nunca são
    redimensionados. Observação: esta configuração afeta todos os diálogos
    Win32 padrão, não apenas seletores de arquivo.
  $description:es: >
    Cuando está activado, los diálogos Win32 owned (clase de ventana
    #32770) siempre se centran en la pantalla cada vez que aparecen,
    independientemente de dónde los coloque la aplicación padre. Esto
    incluye el selector de archivos (Guardar como, Abrir archivo),
    diálogos de impresión, selectores de fuente y otros diálogos Win32
    estándar. Los diálogos nunca se redimensionan. Nota: esta
    configuración afecta a todos los diálogos Win32 estándar, no solo
    a los selectores de archivo.
- centerUWP: true
  $name: Center UWP and WinUI windows
  $name:pt-BR: Centralizar janelas UWP e WinUI
  $name:es: Centrar ventanas UWP y WinUI
  $description: >
    When enabled, UWP and WinUI application windows (such as Windows
    Settings, Microsoft Store, Calculator, etc.) are centered on the screen
    when they first appear. Some apps like Microsoft Store may show a brief
    position jump because they create and reposition multiple internal
    windows during initialization.
  $description:pt-BR: >
    Quando ativado, janelas de aplicativos UWP e WinUI (como Configurações,
    Microsoft Store, Calculadora, etc.) são centralizadas na tela ao
    aparecerem pela primeira vez. Alguns apps como a Microsoft Store podem
    apresentar um breve salto de posição porque criam e reposicionam
    múltiplas janelas internas durante a inicialização.
  $description:es: >
    Cuando está activado, las ventanas de aplicaciones UWP y WinUI (como
    Configuración, Microsoft Store, Calculadora, etc.) se centran en la
    pantalla cuando aparecen por primera vez. Algunas apps como Microsoft
    Store pueden mostrar un breve salto de posición porque crean y
    reposicionan múltiples ventanas internas durante la inicialización.
- centerOffsetY: 0
  $name: Vertical offset (px)
  $name:pt-BR: Deslocamento vertical (px)
  $name:es: Desplazamiento vertical (px)
  $description: >
    Shifts the centered position up or down by this many pixels.
    Use a negative value (e.g. -30) to move windows up, or a positive
    value (e.g. 30) to move them down. Useful if you use a dock or
    status bar that is not detected by the system work area.
  $description:pt-BR: >
    Desloca a posição centralizada para cima ou para baixo por esta
    quantidade de pixels. Use um valor negativo (ex.: -30) para mover
    as janelas para cima, ou positivo (ex.: 30) para mover para baixo.
    Útil se você usa uma dock ou barra de status que não é detectada
    pela área de trabalho do sistema.
  $description:es: >
    Desplaza la posición centrada hacia arriba o abajo por esta cantidad
    de píxeles. Use un valor negativo (ej.: -30) para mover las ventanas
    hacia arriba, o positivo (ej.: 30) para mover hacia abajo. Útil si
    usa un dock o barra de estado que no es detectada por el área de
    trabajo del sistema.
- excludeClasses:
    - ""
  $name: Excluded window classes
  $name:pt-BR: Classes de janela excluídas
  $name:es: Clases de ventana excluidas
  $description: >
    Window class names that should NOT be centered or resized.
    Use Spy++ (included with Visual Studio) or the free WinSpy++ tool
    to find a window's class name.
  $description:pt-BR: >
    Nomes de classe de janela que NÃO devem ser centralizados nem
    redimensionados. Use o Spy++ (incluído no Visual Studio) ou a ferramenta
    gratuita WinSpy++ para encontrar o nome de classe de uma janela.
  $description:es: >
    Nombres de clase de ventana que NO deben centrarse ni redimensionarse.
    Use Spy++ (incluido con Visual Studio) o la herramienta gratuita WinSpy++
    para encontrar el nombre de clase de una ventana.
- excludeProcesses:
    - ""
  $name: Excluded processes
  $name:pt-BR: Processos excluídos
  $name:es: Procesos excluidos
  $description: >
    Executable names whose windows should NOT be centered or resized
    (lowercase, e.g. onedrive.exe).
  $description:pt-BR: >
    Nomes de executável cujas janelas NÃO devem ser centralizadas nem
    redimensionadas (em minúsculas, ex.: onedrive.exe).
  $description:es: >
    Nombres de ejecutable cuyas ventanas NO deben centrarse ni redimensionarse
    (en minúsculas, ej.: onedrive.exe).
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Center New Windows

Automatically centers newly created application windows on the active
monitor, similar to the default behavior in macOS. Also centers UWP and
WinUI application windows such as Windows Settings, Microsoft Store,
Calculator, and other modern apps.

## What's new in 1.0.2

- **Narrower injection** — the hard-coded process list is now expressed as
  `@exclude` metadata, so the mod is not loaded into those processes at all
  instead of being loaded and then skipping every call.
- **Cheaper hooks** — the UWP code paths run only in `explorer.exe` /
  `ApplicationFrameHost.exe`, window class is queried once per call, and
  `SetWindowPos` returns immediately in processes where no window has been
  centred yet.
- **No more `Settings` copies** — settings are published as an immutable
  `std::shared_ptr<const Settings>`; hooks copy a pointer, not two vectors
  of strings. Scalars used on hot paths are atomics.
- **UWP tracking is thread-safe** — the tracking table is guarded by a lock,
  lookups return copies instead of raw pointers, and a frame is claimed
  atomically together with its centred position.
- **Cheaper `ShowWindow`** — cheap integer/style checks (`nCmdShow`, visible,
  `WS_CHILD`, caption/owner) run before any `GetClassNameW` or settings read.
- **One UWP retry, no `SetTimer`** — UWP late-size retries (50 → 150 → 300 →
  500 ms cumulative) and Fade Trick restores share one lazily created timer
  queue. `KillTimer` cannot be called from another thread, so window timers
  could not be cancelled on unload; queue timers can. `Wh_ModUninit` blocks
  new jobs, drains the queue and immediately restores any window that was
  still faded. Disabling *Center UWP* drops pending retries, and a retry
  that already fired re-checks the setting.
- **Fade Trick keeps layered state** — colour key, alpha and flags are saved
  and restored, not only alpha.
- **Grace fast-path expires** — `SetWindowPos` skips the per-window property
  lookup once 2 s have passed since the last centring, instead of forever.
- **No-op moves skipped** — centring does not call `SetWindowPos` when the
  window is already at the target position.

## What's new in 1.0.1

- **`SetWindowPos` grace period** — after a window is first centred, a
  2-second grace period blocks any `SetWindowPos` call that tries to move
  it elsewhere. This fixes a known issue with Firefox-based browsers
  (Firefox, Floorp, Zen, LibreWolf and others) that restore their saved
  session position via `SetWindowPos` ~700 ms after `ShowWindow`,
  overriding the centred position.
- **Vertical offset setting** — shifts the centred position up or down by
  a fixed number of pixels. Useful for third-party docks or status bars
  that are not reflected in the system work area.
- **DPI-unaware app fix** — windows and dialogs that belong to processes
  using system scaling (e.g. Audacity, older Win32 apps) are now correctly
  centred at all scale levels. The previous calculation mixed physical
  monitor coordinates with virtual window coordinates, placing windows
  above and to the left of true centre.

---

### Regular windows

The mod hooks `ShowWindow()` and `SetWindowPos()` in every process that is
not in the hard-coded `@exclude` list below.

When a suitable window is shown for the first time, it is optionally
resized and then centered on the monitor before becoming visible.

A 2-second grace period prevents apps from overriding the centered
position. This is needed for apps like Firefox and Floorp that restore
their saved session position via `SetWindowPos` after `ShowWindow`.
During the grace period, any `SetWindowPos` call that tries to move
a recently centered window is silently redirected back to the centered
position. The user can still move windows manually after the grace
period expires.

Windows restored from the system tray (e.g. WhatsApp, Discord) are
**always re-centered** but the grace period is **not applied** on
restore — only on first appearance.

Owned windows — dialogs, settings panels, export windows, the Run
dialog, and similar pop-ups — are intentionally ignored by default.

The **Always center dialogs** option is an exception: when enabled,
standard Win32 dialogs (window class `#32770`) such as the file picker,
print dialogs, and font pickers are **always centered** every time they
appear. Child dialogs inside property sheets and sub-dialogs are
automatically excluded.

Some applications reposition their windows after `ShowWindow`. For those
cases, the **Fade Trick** can be enabled in settings to temporarily make
the window transparent while it is being repositioned.

### UWP and WinUI windows

UWP windows have two layers:

- **ApplicationFrameWindow** — the top-level frame (title bar, borders)
- **CoreWindow** — the app content, positioned as a child of the frame

The Windows shell (`explorer.exe`) positions the CoreWindow via
`SetWindowPos`. This mod detects that moment, finds the parent
ApplicationFrameWindow, and moves the **frame** to the center of
the screen. A grace period prevents the shell from overriding the
centered position.

As a fallback, the mod also intercepts `ShowWindow` in
`ApplicationFrameHost.exe` to catch frames at first appearance,
using short timer-based polling until the frame has its real size.

> **Note:** Some UWP apps like Microsoft Store may show a brief position
> jump when opening. This happens because these apps create and
> reposition multiple internal windows during initialization, and the
> shell may momentarily override the centered position before the grace
> period takes effect.

---

## Settings

### Fade Trick + Fade delay (ms)

When **Fade Trick** is enabled, the window is made transparent before
being shown, repositioned while invisible, and then restored after
the configured delay.

At 60 Hz one frame takes about **16 ms**; the default value of
**25 ms** adds a small safety margin.

Safe range: **1–500 ms**.

### Resize windows to default size

When enabled, new windows are resized to the configured width and
height before being centered. Dialogs and UWP windows are never resized.

### Always center dialogs

When enabled, all standard Win32 top-level dialogs (`#32770`) are
centered every time they appear. This includes file pickers (Save As,
Open File), print dialogs, font pickers, and other standard dialogs.

Child dialogs inside property sheets (such as the tab pages in
"Drive Properties") and sub-dialogs opened from another dialog are
automatically excluded — only the first-level dialog is ever centered.

### Center UWP and WinUI windows

When enabled, UWP and WinUI application windows (Settings, Store,
Calculator, etc.) are centered on the screen when they first appear.

### Vertical offset

Shifts the centered position up or down by a fixed number of pixels.
Useful if you use a third-party dock (e.g. MyDockFinder, Nexus) or a
status bar that is not reflected in the system work area.

Use a **negative** value to move windows **up**, or a **positive** value
to move them **down**. Default is **0** (no offset).

### Exclusion lists

The mod maintains an internal list of always-excluded processes and
window classes that are known to break or have no visible content.

You can add your own entries in the settings panel for any additional
apps or window classes you want to skip.

**Always excluded (hardcoded processes):**

| Entry | Reason |
|------|------|
| `photoshop.exe` | Adobe Photoshop — blank layout after splash |
| `shellexperiencehost.exe` | Start menu, Action Center |
| `startmenuexperiencehost.exe` | Start menu |
| `searchhost.exe` | Windows Search UI |
| `lockapp.exe` | Lock screen |
| `systemsettings.exe` | Windows Settings (UWP host process) |
| `textinputhost.exe` | Touch keyboard / emoji panel |
| `widgets.exe` | Windows Widgets |
| `phoneexperiencehost.exe` | Phone Link host |
| `gamebarpresencewriter.exe` | Xbox Game Bar |
| `runtimebroker.exe` | UWP permission broker |
| `dllhost.exe` | COM surrogate host |
| `sihost.exe` | Shell Infrastructure Host |
| `taskhostw.exe` | Task scheduler host |
| `ctfmon.exe` | Input method framework |
| `credentialuibroker.exe` | Credential dialog broker |
| `windowsterminal.exe` | Manages its own window |
| `backgroundtaskhost.exe` | Background task runner |
| `securityhealthsystray.exe` | Windows Security tray |
| `onedrive.exe` | OneDrive tray pop-up |
| `mspcmanager.exe` | PC Manager tray pop-up |
| `msedgewebview2.exe` | WebView2 embedded browser |
| `conhost.exe` | Console host |
| `svchost.exe` | Service host |

**Always excluded (hardcoded classes):**

| Entry | Reason |
|------|------|
| `MsoSplash` | Office splash screens |
| `Microsoft.UI.Content.PopupWindowSiteBridge` | WinUI pop-up host |
| `DropdownWindow` | Generic drop-down menus |
| `Windows.UI.Core.CoreWindow` | UWP core window |
| `Shell_TrayWnd` | Taskbar |
| `Shell_SecondaryTrayWnd` | Secondary monitor taskbar |
| `NotifyIconOverflowWindow` | Tray overflow area |
| `Progman` | Desktop program manager |
| `WorkerW` | Desktop wallpaper worker |
| `Windows.UI.Input.InputSite.WindowClass` | Input site host |
| `XamlExplorerHostIslandWindow` | XAML island host |

---

### How DPI scaling is handled

For DPI-unaware applications (older Win32 apps that rely on the OS to scale
their windows), `GetWindowRect` returns coordinates in virtual pixels while
`GetMonitorInfo` always returns physical pixels. Mixing the two without
correction places windows above and to the left of true centre.

The fix detects virtualisation by comparing `GetWindowRect` against
`DWMWA_EXTENDED_FRAME_BOUNDS` (which always returns physical pixels). When a
mismatch is found, `GetDpiForSystem()` supplies the exact system scale factor,
which is used to convert the monitor work area to virtual pixels before the
centred position is computed.

---

# Centralizar Novas Janelas Automaticamente

Centraliza automaticamente novas janelas de aplicativos no monitor
ativo, de forma semelhante ao comportamento do macOS. Também centraliza
janelas UWP e WinUI como Configurações, Microsoft Store, Calculadora
e outros apps modernos.

Um grace period de 2 segundos impede que apps como Firefox e Floorp
sobrescrevam a posição centralizada ao restaurar a posição salva da
sessão anterior.

A centralização lida corretamente com aplicativos que não suportam
nativamente alta DPI: ao detectar que o OS está virtualizando
coordenadas, o mod converte a área de trabalho do monitor para o espaço
de pixels virtual antes de calcular a posição centralizada.

**Sempre excluídos (fixos no código):**

O mod mantém uma lista interna de processos e classes de janela sempre
excluídos. Você pode adicionar exclusões adicionais nas configurações.

---

# Centrar Nuevas Ventanas Automáticamente

Centra automáticamente las nuevas ventanas de aplicaciones en el
monitor activo, similar al comportamiento de macOS. También centra
ventanas UWP y WinUI como Configuración, Microsoft Store, Calculadora
y otras apps modernas.

Un grace period de 2 segundos impide que apps como Firefox y Floorp
sobrescriban la posición centrada al restaurar la posición guardada
de la sesión anterior.

El centrado maneja correctamente las aplicaciones que no soportan
nativamente DPI alto: al detectar que el SO está virtualizando
coordenadas, el mod convierte el área de trabajo del monitor al
espacio de píxeles virtual antes de calcular la posición centrada.

**Siempre excluidos (fijos en el código):**

El mod mantiene una lista interna de procesos y clases de ventana
siempre excluidos. Puede agregar exclusiones adicionales en la
configuración.
*/
// ==/WindhawkModReadme==

/**
 * Implementation notes
 * ────────────────────
 * Three hook strategies cover all supported window types:
 *
 * 1. ShowWindow (all processes):
 *    · Centers windows on first appearance.
 *    · DWM shadow compensation via DWMWA_EXTENDED_FRAME_BOUNDS.
 *    · g_centeredAtom tracks first-time vs tray-restore.
 *    · Optional Fade Trick for apps that override position after show.
 *
 * 2. SetWindowPos (all processes) — regular window grace period:
 *    · After first-time centering, a 2-second grace period blocks any
 *      SetWindowPos calls that try to move the window elsewhere.
 *    · Catches Firefox/Floorp session-restore (~700ms after ShowWindow).
 *    · Timestamp stored via SetProp(hwnd, g_graceAtom, tick) — thread-safe,
 *      no shared array needed. Position is recomputed from current size on
 *      each blocked call so resizes during the grace period are handled.
 *
 * 3. SetWindowPos (explorer.exe + ApplicationFrameHost.exe) — UWP:
 *    · Path 1: CoreWindow positioned → center parent frame.
 *    · Path 2: Frame repositioned during 3s grace → redirect to center.
 *    · ShowWindow fallback with timer polling for late-sized frames.
 */

#include <windhawk_api.h>
#include <windows.h>
#include <dwmapi.h>
#include <algorithm>
#include <atomic>
#include <cstring>
#include <cwctype>
#include <memory>
#include <new>
#include <string>
#include <vector>

// ════════════════════════════════════════════════════════════════════════════
// UWP frame tracking
// ════════════════════════════════════════════════════════════════════════════

// All access to g_uwpTracked goes through g_uwpLock. Hooks run on arbitrary
// threads (and the timer callback on the window's thread), so callers never
// hold a pointer into the table: lookups copy the entry out, and a frame is
// claimed together with its centred position in one locked step. Handing out
// a half-initialised slot (tick == 0) used to let another thread treat it as
// expired and steal it.
struct UwpTrackedFrame {
    HWND      frameWnd;
    int       centeredX;
    int       centeredY;
    ULONGLONG tick;
};

static constexpr int       UWP_MAX_TRACKED = 16;
static constexpr ULONGLONG UWP_GRACE_MS    = 3000;

static UwpTrackedFrame g_uwpTracked[UWP_MAX_TRACKED] = {};
static SRWLOCK         g_uwpLock = SRWLOCK_INIT;

static bool UwpGetFrame(HWND frame, UwpTrackedFrame* out) {
    bool found = false;
    AcquireSRWLockShared(&g_uwpLock);
    for (int i = 0; i < UWP_MAX_TRACKED; i++) {
        if (g_uwpTracked[i].frameWnd == frame) {
            *out  = g_uwpTracked[i];
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_uwpLock);
    return found;
}

static bool UwpIsTracked(HWND frame) {
    UwpTrackedFrame tmp;
    return UwpGetFrame(frame, &tmp);
}

// Atomically starts tracking `frame` with its centred position. Returns false
// if the frame is already tracked (another thread won the race), in which
// case the caller must not move it. Reuses an empty/dead slot, otherwise
// evicts the oldest entry.
static bool UwpTrackNew(HWND frame, int x, int y) {
    bool claimed = false;
    AcquireSRWLockExclusive(&g_uwpLock);

    int  freeSlot = -1;
    int  oldest   = 0;
    bool already  = false;
    for (int i = 0; i < UWP_MAX_TRACKED; i++) {
        const UwpTrackedFrame& e = g_uwpTracked[i];
        if (e.frameWnd == frame) { already = true; break; }
        if (freeSlot < 0 && (e.frameWnd == nullptr || !IsWindow(e.frameWnd)))
            freeSlot = i;
        if (e.tick < g_uwpTracked[oldest].tick)
            oldest = i;
    }
    if (!already) {
        g_uwpTracked[freeSlot >= 0 ? freeSlot : oldest] =
            { frame, x, y, GetTickCount64() };
        claimed = true;
    }

    ReleaseSRWLockExclusive(&g_uwpLock);
    return claimed;
}

static void UwpClearAll() {
    AcquireSRWLockExclusive(&g_uwpLock);
    memset(g_uwpTracked, 0, sizeof(g_uwpTracked));
    ReleaseSRWLockExclusive(&g_uwpLock);
}

// ════════════════════════════════════════════════════════════════════════════
// Regular window grace period tracking
// ════════════════════════════════════════════════════════════════════════════
//
// After a window is first centered, a 2-second grace period blocks
// SetWindowPos calls that try to move it. This catches apps like
// Firefox and Floorp that restore saved session position ~700ms after
// ShowWindow.
//
// Thread-safety: per m417z's review, the previous fixed array was not
// thread-safe. We now store only a timestamp on the HWND via SetProp so
// that state is owned by the HWND itself — no shared array needed.
// In HookedSetWindowPos we retrieve the timestamp, check the grace period,
// and recompute the centered position from the current window size so the
// position stays correct even if the app resized the window after centering.
// SetProp/GetProp are thread-safe for the same HWND.

static ATOM g_graceAtom = 0; // stores GetTickCount64() low 32 bits on the HWND
static constexpr ULONGLONG REG_GRACE_MS = 2000;

// ════════════════════════════════════════════════════════════════════════════
// Common state
// ════════════════════════════════════════════════════════════════════════════

static ATOM g_centeredAtom = 0;
static thread_local bool g_inHook = false;
// Tick (ms) of the most recently started grace period in this process. Once
// it is older than REG_GRACE_MS no HWND can still be inside its grace period,
// so HookedSetWindowPos skips the GetProp lookup. Stale props left on windows
// are harmless: their timestamp fails the same check.
static std::atomic<ULONGLONG> g_lastGraceStartMs{0};

static std::wstring g_thisExeName;
static bool g_isExplorer     = false;
static bool g_isAppFrameHost = false;

// ════════════════════════════════════════════════════════════════════════════
// Settings
// ════════════════════════════════════════════════════════════════════════════

// Scalars read on hot paths (every SetWindowPos in explorer.exe) are atomics
// so those paths never touch a lock.
static std::atomic<int>  g_centerOffsetY{0};
static std::atomic<bool> g_centerUWP{true};

struct Settings {
    bool fadeTrickEnabled = false;
    int  fadeDelayMs      = 25;
    bool resizeEnabled    = false;
    int  resizeWidth      = 1024;
    int  resizeHeight     = 768;
    bool centerDialogs    = false;
    bool processExcluded  = false;   // this exe is in the user's exclude list
    std::vector<std::wstring> excludeClasses;
};

// Settings are immutable once published. Readers take a shared_ptr copy (one
// atomic refcount bump) instead of copying the strings; LoadSettings swaps in
// a fresh object. The lock only guards the pointer itself.
static std::shared_ptr<const Settings> g_settings =
    std::make_shared<const Settings>();
static SRWLOCK g_srw = SRWLOCK_INIT;

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return s;
}

static void LoadSettings() {
    auto fresh = std::make_shared<Settings>();
    fresh->fadeTrickEnabled = Wh_GetIntSetting(L"fadeTrickEnabled") != 0;
    int delay = Wh_GetIntSetting(L"fadeDelayMs");
    fresh->fadeDelayMs = (delay < 1) ? 1 : (delay > 500) ? 500 : delay;
    fresh->resizeEnabled = Wh_GetIntSetting(L"resizeEnabled") != 0;
    int rw = Wh_GetIntSetting(L"resizeWidth");
    int rh = Wh_GetIntSetting(L"resizeHeight");
    fresh->resizeWidth  = (rw > 0) ? rw : 1024;
    fresh->resizeHeight = (rh > 0) ? rh : 768;
    fresh->centerDialogs = Wh_GetIntSetting(L"centerDialogs") != 0;
    g_centerUWP.store(Wh_GetIntSetting(L"centerUWP") != 0,
                      std::memory_order_relaxed);
    g_centerOffsetY.store(Wh_GetIntSetting(L"centerOffsetY"),
                          std::memory_order_relaxed);

    for (int i = 0; ; ++i) {
        PCWSTR val = Wh_GetStringSetting(L"excludeClasses[%d]", i);
        if (!val || val[0] == L'\0') { Wh_FreeStringSetting(val); break; }
        fresh->excludeClasses.emplace_back(val);
        Wh_FreeStringSetting(val);
    }
    for (int i = 0; ; ++i) {
        PCWSTR val = Wh_GetStringSetting(L"excludeProcesses[%d]", i);
        if (!val || val[0] == L'\0') { Wh_FreeStringSetting(val); break; }
        if (ToLower(val) == g_thisExeName) fresh->processExcluded = true;
        Wh_FreeStringSetting(val);
    }

    std::shared_ptr<const Settings> next = std::move(fresh);
    AcquireSRWLockExclusive(&g_srw);
    g_settings.swap(next);
    ReleaseSRWLockExclusive(&g_srw);
    // `next` now holds the previous settings and is freed outside the lock.
}

static std::shared_ptr<const Settings> GetSettings() {
    AcquireSRWLockShared(&g_srw);
    std::shared_ptr<const Settings> sp = g_settings;
    ReleaseSRWLockShared(&g_srw);
    return sp;
}

// ════════════════════════════════════════════════════════════════════════════
// Internal exclusion lists
// ════════════════════════════════════════════════════════════════════════════

// Always-excluded processes are listed as @exclude lines in the mod header,
// so the mod is never injected into them.

static const wchar_t* const g_internalExcludeClasses[] = {
    L"MsoSplash",
    L"Microsoft.UI.Content.PopupWindowSiteBridge",
    L"DropdownWindow",
    L"Windows.UI.Core.CoreWindow",
    L"Shell_TrayWnd",              L"Shell_SecondaryTrayWnd",
    L"NotifyIconOverflowWindow",
    L"Progman",                    L"WorkerW",
    L"Windows.UI.Input.InputSite.WindowClass",
    L"XamlExplorerHostIslandWindow",
};

// ════════════════════════════════════════════════════════════════════════════
// Window class detection
// ════════════════════════════════════════════════════════════════════════════

static bool IsAppFrame(HWND hwnd) {
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    return wcscmp(cls, L"ApplicationFrameWindow") == 0;
}

enum class UwpKind { None, CoreWindow, Frame };

// One GetClassNameW call instead of one per IsCoreWindow/IsAppFrame check.
static UwpKind ClassifyUwpWindow(HWND hwnd) {
    wchar_t cls[64] = {};
    if (!GetClassNameW(hwnd, cls, 64)) return UwpKind::None;
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) return UwpKind::CoreWindow;
    if (wcscmp(cls, L"ApplicationFrameWindow") == 0)     return UwpKind::Frame;
    return UwpKind::None;
}

static HWND FindParentFrame(HWND coreWnd) {
    HWND root = GetAncestor(coreWnd, GA_ROOT);
    if (root && root != coreWnd && IsAppFrame(root))
        return root;
    return nullptr;
}

// ════════════════════════════════════════════════════════════════════════════
// Regular window helpers
// ════════════════════════════════════════════════════════════════════════════

static bool IsBlocklisted(HWND hwnd, const Settings& s,
                           const wchar_t* cachedClass = nullptr) {
    if (s.processExcluded) return true;

    wchar_t buf[256] = {};
    const wchar_t* cn = cachedClass;
    if (!cn) { GetClassNameW(hwnd, buf, 256); cn = buf; }

    for (const auto* cls : g_internalExcludeClasses)
        if (wcscmp(cn, cls) == 0) return true;
    for (const auto& c : s.excludeClasses)
        if (c == cn) return true;

    return false;
}

static bool IsTopLevelDialogWindow(HWND hwnd, const wchar_t* cn) {
    if (wcscmp(cn, L"#32770") != 0) return false;
    DWORD style = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    return !(style & WS_CHILD);
}

static bool ShouldHandleWindow(HWND hwnd, const Settings& s,
                                const wchar_t* dlgClass) {
    if (GetWindow(hwnd, GW_OWNER) != nullptr) return false;

    DWORD style = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    if (style & WS_CHILD)      return false;
    if (!(style & WS_CAPTION)) return false;
    if (style & WS_MAXIMIZE)   return false;
    if (wcscmp(dlgClass, L"#32770") == 0) return false;

    DWORD exStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));
    if (exStyle & WS_EX_TOOLWINDOW) return false;
    if (exStyle & WS_EX_NOACTIVATE) return false;

    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return false;
    if ((rect.right - rect.left) < 100) return false;
    if ((rect.bottom - rect.top) <  50) return false;

    if (IsBlocklisted(hwnd, s, dlgClass)) return false;
    return true;
}

static bool CanResizeWindow(HWND hwnd) {
    DWORD style   = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    DWORD exStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));

    if (!(style & WS_THICKFRAME))   return false;
    if (!(style & WS_MAXIMIZEBOX))  return false;
    if (style & WS_POPUP)           return false;
    if (exStyle & WS_EX_TOOLWINDOW) return false;

    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return false;
    if ((rect.right - rect.left) < 150) return false;
    if ((rect.bottom - rect.top) < 100) return false;
    return true;
}

// ════════════════════════════════════════════════════════════════════════════
// Centering functions
// ════════════════════════════════════════════════════════════════════════════

using SetWindowPos_t = decltype(&SetWindowPos);
static SetWindowPos_t pOrigSetWindowPos = nullptr;

static BOOL CallRealSetWindowPos(HWND hWnd, HWND hAfter,
                                  int X, int Y, int cx, int cy, UINT f) {
    if (pOrigSetWindowPos)
        return pOrigSetWindowPos(hWnd, hAfter, X, Y, cx, cy, f);
    return SetWindowPos(hWnd, hAfter, X, Y, cx, cy, f);
}

static void ResizeWindow(HWND hwnd, const Settings& s) {
    if (!s.resizeEnabled)       return;
    if (!CanResizeWindow(hwnd)) return;
    CallRealSetWindowPos(hwnd, nullptr, 0, 0, s.resizeWidth, s.resizeHeight,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void CenterWindow(HWND hwnd) {
    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return;

    const int w = rect.right - rect.left;
    const int h = rect.bottom - rect.top;
    if (w <= 0 || h <= 0) return;

    // ── DWM frame bounds ─────────────────────────────────────────────────────
    // DWMWA_EXTENDED_FRAME_BOUNDS always returns physical pixels. GetWindowRect
    // returns virtual pixels for DPI-unaware processes. Comparing the two lets
    // us detect whether the OS is virtualising coordinates for this window
    // without relying on GetDpiForWindow, which returns the DPI as seen by the
    // calling process (always 96 when injected into a DPI-unaware app).
    bool  dwmAvailable = false;
    RECT  frame        = rect;
    float dwmScaleX    = 1.0f;

    if (IsWindowVisible(hwnd) &&
        SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                         &frame, sizeof(frame))))
    {
        dwmAvailable = true;
        const int fw = frame.right  - frame.left;
        if (fw > 0 && w > 0) dwmScaleX = static_cast<float>(fw) / static_cast<float>(w);
    }

    // hasScaling: true when the OS is applying coordinate virtualisation.
    // The DWM ratio is used only as a detection signal — it is slightly
    // imprecise because the OS rounds virtual→physical per-pixel.
    //
    // For the actual conversion we use GetDpiForSystem(), which returns the
    // system-wide DPI setting (e.g. 120 for 125%, 144 for 150%) regardless
    // of the calling process's DPI awareness. This gives an exact ratio.
    const bool hasScaling = (dwmScaleX > 1.01f);

    // Exact scale: GetDpiForSystem() / 96. Only used when hasScaling is true.
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    if (hasScaling) {
        const float sysDpi = static_cast<float>(GetDpiForSystem());
        scaleX = scaleY = (sysDpi > 0.f) ? sysDpi / 96.f : dwmScaleX;
    }

    // DWM shadow offsets: only meaningful without coordinate scaling.
    // When hasScaling, frame > rect due to virtualisation — shadow cannot be
    // isolated from the scale difference, so offsets are left as zero.
    int offsetL = 0, offsetT = 0, offsetR = 0, offsetB = 0;
    if (dwmAvailable && !hasScaling) {
        offsetL = std::max(0, (int)(frame.left   - rect.left));
        offsetT = std::max(0, (int)(frame.top    - rect.top));
        offsetR = std::max(0, (int)(rect.right   - frame.right));
        offsetB = std::max(0, (int)(rect.bottom  - frame.bottom));
    }

    const int visW = w - offsetL - offsetR;
    const int visH = h - offsetT - offsetB;

    HMONITOR    hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi   = { sizeof(MONITORINFO) };
    if (!GetMonitorInfo(hMon, &mi)) return;

    // rcWork is always in physical pixels. When hasScaling, divide by the
    // exact system scale to convert to virtual pixels (same space as
    // GetWindowRect and SetWindowPos for DPI-unaware windows).
    const LONG originX = mi.rcMonitor.left;
    const LONG originY = mi.rcMonitor.top;

    const int waLeft   = static_cast<int>(originX + (mi.rcWork.left   - originX) / scaleX);
    const int waTop    = static_cast<int>(originY + (mi.rcWork.top    - originY) / scaleY);
    const int waRight  = static_cast<int>(originX + (mi.rcWork.right  - originX) / scaleX);
    const int waBottom = static_cast<int>(originY + (mi.rcWork.bottom - originY) / scaleY);

    const int userOffsetY = g_centerOffsetY.load(std::memory_order_relaxed);

    const int x = waLeft + (waRight  - waLeft - visW) / 2 - offsetL;
    const int y = waTop  + (waBottom - waTop  - visH) / 2 - offsetT;

    const int targetY = y + userOffsetY;
    if (rect.left == x && rect.top == targetY) return;   // already there

    CallRealSetWindowPos(hwnd, nullptr, x, targetY, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Center + register for grace period protection.
// Stores a timestamp on the HWND via SetProp so HookedSetWindowPos can detect
// whether the grace period is still active — thread-safe per m417z's review.
static void CenterWindowWithGrace(HWND hwnd) {
    CenterWindow(hwnd);

    if (g_graceAtom) {
        const ULONGLONG nowMs = GetTickCount64();
        g_lastGraceStartMs.store(nowMs, std::memory_order_relaxed);
        // Store the low 32 bits of the tick as the grace start time.
        // Overflow after ~49 days is benign: the grace period check uses
        // subtraction, which wraps correctly in unsigned arithmetic.
        DWORD tick = static_cast<DWORD>(nowMs);
        SetProp(hwnd, reinterpret_cast<LPCWSTR>(g_graceAtom),
                reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(tick)));
    }
}

// UWP frames are always Per-Monitor-aware, so GetWindowRect and SetWindowPos
// use physical pixels. No DPI virtualisation fix needed here.
static bool ComputeUwpCenter(HWND frame, int w, int h, int* x, int* y) {
    HMONITOR hMon = MonitorFromWindow(frame, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfo(hMon, &mi)) return false;

    const RECT& wa = mi.rcWork;
    *x = wa.left + (wa.right  - wa.left - w) / 2;
    *y = wa.top  + (wa.bottom - wa.top  - h) / 2 +
         g_centerOffsetY.load(std::memory_order_relaxed);
    return true;
}

// Centres `frame` and starts tracking it. The frame is claimed only after the
// position is known, and only if no other thread claimed it first.
static void CenterFrameUWP(HWND frame) {
    RECT rc = {};
    if (!GetWindowRect(frame, &rc)) return;

    int x, y;
    if (!ComputeUwpCenter(frame, rc.right - rc.left, rc.bottom - rc.top, &x, &y))
        return;
    if (!UwpTrackNew(frame, x, y)) return;

    CallRealSetWindowPos(frame, nullptr, x, y, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static bool IsFrameMaximized(HWND frame) {
    WINDOWPLACEMENT wp = { sizeof(wp) };
    return GetWindowPlacement(frame, &wp) && wp.showCmd == SW_SHOWMAXIMIZED;
}

// ════════════════════════════════════════════════════════════════════════════
// Timer queue — Fade Trick restore + UWP late-size retries
// ════════════════════════════════════════════════════════════════════════════

// Why a timer queue and not SetTimer / CreateThread:
//  · KillTimer only works from the window's own thread, so SetTimer timers
//    cannot be cancelled from Wh_ModUninit and could fire into unloaded code.
//  · A thread per fade is wasteful.
// Queue timers have no thread affinity, and DeleteTimerQueueEx(…, INVALID_
// HANDLE_VALUE) cancels pending timers and waits for running callbacks.
//
// Every pending job is registered in g_jobs under g_timerLock, keyed by a
// unique id (not the pointer, to avoid ABA after a delete). A callback runs
// only if it can take its job out of the registry; otherwise the job was
// dropped or drained by shutdown, which owns it.

struct LayeredState {
    bool     wasLayered = false;
    COLORREF colorKey   = 0;
    BYTE     alpha      = 255;
    DWORD    flags      = 0;
};

static void RestoreLayeredState(HWND hwnd, const LayeredState& st) {
    if (!IsWindow(hwnd)) return;
    if (st.wasLayered) {
        // Original colour key, alpha and flags — not just alpha.
        SetLayeredWindowAttributes(hwnd, st.colorKey, st.alpha, st.flags);
    } else {
        LONG cur = GetWindowLong(hwnd, GWL_EXSTYLE);
        SetWindowLong(hwnd, GWL_EXSTYLE, cur & ~WS_EX_LAYERED);
    }
}

enum class JobKind { FadeRestore, UwpRetry };

struct TimerJob {
    ULONG_PTR    id      = 0;
    JobKind      kind    = JobKind::FadeRestore;
    HWND         hwnd    = nullptr;
    LayeredState layered;            // FadeRestore
    UINT         attempt = 0;        // UwpRetry
};

static SRWLOCK                g_timerLock = SRWLOCK_INIT;
static HANDLE                 g_timerQueue = nullptr;   // guarded by g_timerLock
static bool                   g_timerShutdown = false;  // guarded by g_timerLock
static std::vector<TimerJob*> g_jobs;                   // guarded by g_timerLock
static ULONG_PTR              g_nextJobId = 0;          // guarded by g_timerLock

static void RunTimerJob(const TimerJob& job);

static bool TakeJob(ULONG_PTR id, TimerJob** out) {
    bool found = false;
    AcquireSRWLockExclusive(&g_timerLock);
    for (size_t i = 0; i < g_jobs.size(); i++) {
        if (g_jobs[i]->id == id) {
            *out = g_jobs[i];
            g_jobs.erase(g_jobs.begin() + i);
            found = true;
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_timerLock);
    return found;
}

static VOID CALLBACK TimerJobCallback(PVOID param, BOOLEAN) {
    TimerJob* job = nullptr;
    if (!TakeJob(reinterpret_cast<ULONG_PTR>(param), &job)) return;
    RunTimerJob(*job);   // no lock held: jobs may schedule follow-ups
    delete job;
}

// Takes ownership of `job` on success. On failure (shutting down, no queue)
// the caller still owns it. The lock is held across CreateTimerQueueTimer so
// shutdown cannot delete the queue between the check and the call; shutdown
// never waits on callbacks while holding it.
static bool ScheduleJob(TimerJob* job, DWORD delayMs) {
    bool ok = false;
    AcquireSRWLockExclusive(&g_timerLock);
    if (!g_timerShutdown) {
        if (!g_timerQueue) g_timerQueue = CreateTimerQueue();
        if (g_timerQueue) {
            job->id = ++g_nextJobId;
            g_jobs.push_back(job);
            HANDLE timer = nullptr;
            if (CreateTimerQueueTimer(&timer, g_timerQueue, TimerJobCallback,
                                      reinterpret_cast<PVOID>(job->id),
                                      delayMs, 0, WT_EXECUTEONLYONCE))
                ok = true;
            else
                g_jobs.pop_back();
        }
    }
    ReleaseSRWLockExclusive(&g_timerLock);
    return ok;
}

// Cancels all pending UWP retries (used when "Center UWP" is turned off).
static void DropPendingUwpRetries() {
    std::vector<TimerJob*> dropped;
    AcquireSRWLockExclusive(&g_timerLock);
    for (size_t i = 0; i < g_jobs.size();) {
        if (g_jobs[i]->kind == JobKind::UwpRetry) {
            dropped.push_back(g_jobs[i]);
            g_jobs.erase(g_jobs.begin() + i);
        } else {
            i++;
        }
    }
    ReleaseSRWLockExclusive(&g_timerLock);
    for (TimerJob* j : dropped) delete j;   // their timers now find nothing
}

static void ShutdownTimers() {
    HANDLE q;
    AcquireSRWLockExclusive(&g_timerLock);
    g_timerShutdown = true;          // no new jobs from here on
    q = g_timerQueue;
    g_timerQueue = nullptr;
    ReleaseSRWLockExclusive(&g_timerLock);

    // Cancels pending timers and waits for running callbacks (lock not held).
    if (q) DeleteTimerQueueEx(q, INVALID_HANDLE_VALUE);

    std::vector<TimerJob*> left;
    AcquireSRWLockExclusive(&g_timerLock);
    left.swap(g_jobs);
    ReleaseSRWLockExclusive(&g_timerLock);

    for (TimerJob* j : left) {
        if (j->kind == JobKind::FadeRestore)
            RestoreLayeredState(j->hwnd, j->layered);   // don't leave it invisible
        delete j;
    }
}

// ── Fade Trick ──────────────────────────────────────────────────────────────

static bool ScheduleFadeRestore(HWND hwnd, const LayeredState& st, DWORD delayMs) {
    auto* job = new (std::nothrow) TimerJob;
    if (!job) return false;
    job->kind    = JobKind::FadeRestore;
    job->hwnd    = hwnd;
    job->layered = st;
    if (!ScheduleJob(job, delayMs)) { delete job; return false; }
    return true;
}

// ── UWP late-size retries ───────────────────────────────────────────────────
// A frame that is shown before it has its real size is retried after
// 50, 150, 300 and 500 ms (cumulative). One job is pending per frame at a time.

static constexpr UINT UWP_RETRY_DELAYS_MS[] = { 50, 100, 150, 200 };
static constexpr UINT UWP_RETRY_COUNT =
    sizeof(UWP_RETRY_DELAYS_MS) / sizeof(UWP_RETRY_DELAYS_MS[0]);

static void UwpScheduleRetry(HWND hwnd, UINT attempt) {
    if (attempt >= UWP_RETRY_COUNT) return;
    if (!g_centerUWP.load(std::memory_order_relaxed)) return;

    auto* job = new (std::nothrow) TimerJob;
    if (!job) return;
    job->kind    = JobKind::UwpRetry;
    job->hwnd    = hwnd;
    job->attempt = attempt;
    if (!ScheduleJob(job, UWP_RETRY_DELAYS_MS[attempt])) delete job;
}

static void RunUwpRetry(HWND hwnd, UINT attempt) {
    // The setting may have been turned off after this retry was scheduled.
    if (!g_centerUWP.load(std::memory_order_relaxed)) return;
    if (!IsWindow(hwnd) || !IsAppFrame(hwnd)) return;
    if (UwpIsTracked(hwnd)) return;

    RECT rc = {};
    GetWindowRect(hwnd, &rc);
    const int w = rc.right - rc.left;
    const int h = rc.bottom - rc.top;

    if (w >= 200 && h >= 200) {
        if (!IsFrameMaximized(hwnd)) CenterFrameUWP(hwnd);
        return;
    }
    UwpScheduleRetry(hwnd, attempt + 1);   // not sized yet — try again
}

static void RunTimerJob(const TimerJob& job) {
    switch (job.kind) {
    case JobKind::FadeRestore: RestoreLayeredState(job.hwnd, job.layered); break;
    case JobKind::UwpRetry:    RunUwpRetry(job.hwnd, job.attempt);         break;
    }
}

// ════════════════════════════════════════════════════════════════════════════
// Hook: SetWindowPos — all processes
// ════════════════════════════════════════════════════════════════════════════

static bool GraceMayBeActive() {
    const ULONGLONG last = g_lastGraceStartMs.load(std::memory_order_relaxed);
    return last != 0 && GetTickCount64() - last < REG_GRACE_MS;
}

BOOL WINAPI HookedSetWindowPos(HWND hWnd, HWND hWndInsertAfter,
                                int X, int Y, int cx, int cy, UINT uFlags) {
    // ── UWP paths (explorer.exe + ApplicationFrameHost.exe only) ─────
    if ((g_isExplorer || g_isAppFrameHost) &&
        g_centerUWP.load(std::memory_order_relaxed))
    {
        switch (ClassifyUwpWindow(hWnd)) {
        case UwpKind::CoreWindow:
            if (!(uFlags & SWP_NOMOVE)) {
                RECT rc = {};
                GetWindowRect(hWnd, &rc);
                int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
                int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;

                if (w >= 200 && h >= 200) {
                    HWND frame = FindParentFrame(hWnd);
                    if (frame && !UwpIsTracked(frame) && !IsFrameMaximized(frame))
                        CenterFrameUWP(frame);
                }
            }
            return pOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);

        case UwpKind::Frame: {
            UwpTrackedFrame tf;
            if (UwpGetFrame(hWnd, &tf)) {
                // Path 2: redirect shell repositioning during the grace period.
                if (!(uFlags & SWP_NOMOVE) &&
                    GetTickCount64() - tf.tick < UWP_GRACE_MS)
                {
                    return pOrigSetWindowPos(hWnd, hWndInsertAfter,
                        tf.centeredX, tf.centeredY, cx, cy, uFlags);
                }
            } else {
                RECT rc = {};
                GetWindowRect(hWnd, &rc);
                int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
                int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;

                int x, y;
                if (w >= 200 && h >= 200 && !IsFrameMaximized(hWnd) &&
                    ComputeUwpCenter(hWnd, w, h, &x, &y) &&
                    UwpTrackNew(hWnd, x, y))
                {
                    return pOrigSetWindowPos(hWnd, hWndInsertAfter,
                        x, y, cx, cy, uFlags & ~SWP_NOMOVE);
                }
            }
            break;
        }

        default:
            break;
        }
    }

    // ── Regular window grace period (all processes) ──────────────────
    // The prop lives on the HWND (thread-safe) and the centred position is
    // recomputed from the current size. GraceMayBeActive() skips the lookup
    // once no grace period can still be running in this process.
    if (!(uFlags & SWP_NOMOVE) && g_graceAtom &&
        GraceMayBeActive())
    {
        HANDLE prop = GetProp(hWnd, reinterpret_cast<LPCWSTR>(g_graceAtom));
        if (prop) {
            DWORD storedTick = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(prop));
            DWORD now        = static_cast<DWORD>(GetTickCount64());
            if (now - storedTick < static_cast<DWORD>(REG_GRACE_MS)) {
                // Apply the original call first (with SWP_NOMOVE) so any
                // resize takes effect, then centre using the final size.
                pOrigSetWindowPos(hWnd, hWndInsertAfter,
                    X, Y, cx, cy, uFlags | SWP_NOMOVE);
                g_inHook = true;
                CenterWindow(hWnd);
                g_inHook = false;
                return TRUE;
            } else {
                // Grace period expired — future calls pass through.
                RemoveProp(hWnd, reinterpret_cast<LPCWSTR>(g_graceAtom));
            }
        }
    }

    return pOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// ════════════════════════════════════════════════════════════════════════════
// Hook: ShowWindow — all processes
// ════════════════════════════════════════════════════════════════════════════

using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t pOrigShowWindow = nullptr;

BOOL WINAPI HookedShowWindow(HWND hwnd, int nCmdShow) {
    if (g_inHook) return pOrigShowWindow(hwnd, nCmdShow);

    // ── Cheap filters first ──────────────────────────────────────────
    // Most ShowWindow calls (hiding, minimising, child controls, windows that
    // are already visible) are rejected here with an integer compare and one
    // style read — before any GetClassNameW, settings read or string compare.
    const bool uwpCmd = nCmdShow == SW_SHOW || nCmdShow == SW_SHOWNORMAL ||
                        nCmdShow == SW_SHOWNOACTIVATE || nCmdShow == SW_SHOWDEFAULT;
    const bool regCmd = nCmdShow == SW_SHOW || nCmdShow == SW_SHOWNORMAL ||
                        nCmdShow == SW_SHOWDEFAULT || nCmdShow == SW_SHOWNA ||
                        nCmdShow == SW_RESTORE;
    if (!uwpCmd && !regCmd) return pOrigShowWindow(hwnd, nCmdShow);

    const DWORD style = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    if (style & WS_CHILD)      return pOrigShowWindow(hwnd, nCmdShow);
    if (IsWindowVisible(hwnd)) return pOrigShowWindow(hwnd, nCmdShow);

    // ── UWP frame path (ApplicationFrameHost.exe only) ───────────────
    if (uwpCmd && g_isAppFrameHost &&
        g_centerUWP.load(std::memory_order_relaxed) &&
        IsAppFrame(hwnd) && !UwpIsTracked(hwnd))
    {
        g_inHook = true;
        BOOL ret = pOrigShowWindow(hwnd, nCmdShow);

        if (!UwpIsTracked(hwnd)) {
            RECT rc = {};
            GetWindowRect(hwnd, &rc);
            const int w = rc.right - rc.left;
            const int h = rc.bottom - rc.top;

            if (w >= 200 && h >= 200) {
                if (!IsFrameMaximized(hwnd))
                    CenterFrameUWP(hwnd);
            } else {
                UwpScheduleRetry(hwnd, 0);
            }
        }

        g_inHook = false;
        return ret;
    }

    if (!regCmd) return pOrigShowWindow(hwnd, nCmdShow);

    // ── Settings ─────────────────────────────────────────────────────
    const std::shared_ptr<const Settings> settings = GetSettings();
    const Settings& s = *settings;
    if (s.processExcluded) return pOrigShowWindow(hwnd, nCmdShow);

    // Without the dialog option only plain, unowned, captioned windows can be
    // handled (same rules as ShouldHandleWindow) — reject the rest before
    // fetching the class name.
    if (!s.centerDialogs) {
        const DWORD exStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));
        if (!(style & WS_CAPTION) || (style & WS_MAXIMIZE) ||
            (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
            GetWindow(hwnd, GW_OWNER) != nullptr)
        {
            return pOrigShowWindow(hwnd, nCmdShow);
        }
    }

    // ── Slow path ─────────────────────────────────────────────────────
    wchar_t dlgClass[256] = {};
    GetClassNameW(hwnd, dlgClass, 256);

    // ── Dialog path ───────────────────────────────────────────────────
    if (s.centerDialogs &&
        IsTopLevelDialogWindow(hwnd, dlgClass) &&
        !IsBlocklisted(hwnd, s, dlgClass))
    {
        HWND dlgOwner = GetWindow(hwnd, GW_OWNER);
        if (dlgOwner) {
            wchar_t ownerClass[16] = {};
            GetClassNameW(dlgOwner, ownerClass, 16);
            if (wcscmp(ownerClass, L"#32770") == 0)
                return pOrigShowWindow(hwnd, nCmdShow);
        }

        g_inHook = true;
        BOOL result = pOrigShowWindow(hwnd, nCmdShow);
        CenterWindowWithGrace(hwnd);
        g_inHook = false;
        return result;
    }

    // ── Regular window path ───────────────────────────────────────────
    if (ShouldHandleWindow(hwnd, s, dlgClass)) {
        const bool alreadyCentered =
            GetProp(hwnd, reinterpret_cast<LPCWSTR>(g_centeredAtom)) != nullptr;

        if (!alreadyCentered)
            SetProp(hwnd, reinterpret_cast<LPCWSTR>(g_centeredAtom),
                    reinterpret_cast<HANDLE>(1));

        g_inHook = true;

        if (s.fadeTrickEnabled) {
            LayeredState st;
            const DWORD origExStyle =
                static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));
            st.wasLayered = (origExStyle & WS_EX_LAYERED) != 0;
            bool fadeApplied = false;

            if (!st.wasLayered) {
                SetWindowLong(hwnd, GWL_EXSTYLE, origExStyle | WS_EX_LAYERED);
                SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);
                fadeApplied = true;
            } else if (GetLayeredWindowAttributes(hwnd, &st.colorKey,
                                                  &st.alpha, &st.flags)) {
                // Keep the colour key and flags; only force alpha to 0.
                SetLayeredWindowAttributes(hwnd, st.colorKey, 0,
                                           st.flags | LWA_ALPHA);
                fadeApplied = true;
            }

            BOOL result = pOrigShowWindow(hwnd, nCmdShow);
            if (!alreadyCentered) ResizeWindow(hwnd, s);

            if (!alreadyCentered)
                CenterWindowWithGrace(hwnd);
            else
                CenterWindow(hwnd);

            if (fadeApplied &&
                !ScheduleFadeRestore(hwnd, st,
                                     static_cast<DWORD>(s.fadeDelayMs)))
            {
                RestoreLayeredState(hwnd, st);
            }

            g_inHook = false;
            return result;
        }

        if (!alreadyCentered) ResizeWindow(hwnd, s);

        if (!alreadyCentered)
            CenterWindowWithGrace(hwnd);
        else
            CenterWindow(hwnd);

        g_inHook = false;
    }

    return pOrigShowWindow(hwnd, nCmdShow);
}

// ════════════════════════════════════════════════════════════════════════════
// Mod lifecycle
// ════════════════════════════════════════════════════════════════════════════

static void CacheExeName() {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring full(path);
    const auto slash = full.find_last_of(L"\\/");
    g_thisExeName = ToLower(
        slash != std::wstring::npos ? full.substr(slash + 1) : full);
}

BOOL Wh_ModInit() {
    CacheExeName();
    g_isExplorer     = (g_thisExeName == L"explorer.exe");
    g_isAppFrameHost = (g_thisExeName == L"applicationframehost.exe");

    g_centeredAtom = GlobalAddAtomW(L"Wh_CenterNewWindows_v1");
    if (!g_centeredAtom) {
        Wh_Log(L"Center New Windows: failed to register centered atom");
        return FALSE;
    }

    g_graceAtom = GlobalAddAtomW(L"Wh_CenterNewWindows_Grace_v1");
    if (!g_graceAtom) {
        Wh_Log(L"Center New Windows: failed to register grace atom");
        GlobalDeleteAtom(g_centeredAtom);
        g_centeredAtom = 0;
        return FALSE;
    }

    LoadSettings();

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(ShowWindow),
            reinterpret_cast<void*>(HookedShowWindow),
            reinterpret_cast<void**>(&pOrigShowWindow)))
    {
        Wh_Log(L"Center New Windows: failed to hook ShowWindow");
        GlobalDeleteAtom(g_graceAtom);   g_graceAtom = 0;
        GlobalDeleteAtom(g_centeredAtom); g_centeredAtom = 0;
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(::SetWindowPos),
            reinterpret_cast<void*>(HookedSetWindowPos),
            reinterpret_cast<void**>(&pOrigSetWindowPos)))
    {
        Wh_Log(L"Center New Windows: failed to hook SetWindowPos");
        GlobalDeleteAtom(g_graceAtom);   g_graceAtom = 0;
        GlobalDeleteAtom(g_centeredAtom); g_centeredAtom = 0;
        return FALSE;
    }

    Wh_Log(L"Center New Windows v1.0.2: ready (process: %s)",
           g_thisExeName.c_str());
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (!g_centerUWP.load(std::memory_order_relaxed))
        DropPendingUwpRetries();
    Wh_Log(L"Center New Windows: settings reloaded");
}

void Wh_ModUninit() {
    ShutdownTimers();
    UwpClearAll();

    if (g_graceAtom) {
        GlobalDeleteAtom(g_graceAtom);
        g_graceAtom = 0;
    }
    if (g_centeredAtom) {
        GlobalDeleteAtom(g_centeredAtom);
        g_centeredAtom = 0;
    }
    Wh_Log(L"Center New Windows: unloaded");
}