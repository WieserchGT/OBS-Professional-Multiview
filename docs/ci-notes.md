# Notas de CI (GitHub Actions)

## Qué hace el workflow

`.github/workflows/build.yml` se ejecuta en cada `push` a una rama, `pull_request`, manualmente (`workflow_dispatch`) y cuando lo invoca `release.yml` (`workflow_call`). Los cuatro jobs son independientes:

| Job | Runner | Preset | Directorio de build | Artefacto |
| --- | --- | --- | --- | --- |
| `windows` | windows-2022 | `windows-ci-x64` | `build_x64` | `obs-multiview-pro-windows-x64` (DLL, PDB y `obs-multiview-pro/locale/*.ini`) |
| `macos` | macos-15 (Xcode) | `macos-ci` | `build_macos` | `obs-multiview-pro-macos-universal` (ZIP del bundle `.plugin`, con `Contents/Resources/locale/*.ini`) |
| `ubuntu` | ubuntu-24.04 | `ubuntu-ci-x86_64` | `build_x86_64` | `obs-multiview-pro-ubuntu-24.04-x86_64` (`.so` y `obs-multiview-pro/locale/*.ini`) |
| `ubuntu-26` | ubuntu-26.04 | `ubuntu-ci-x86_64` | `build_x86_64` | `obs-multiview-pro-ubuntu-26.04-x86_64` (se usa para el ZIP de Ubuntu 26.04 para OBS 33) |

`ubuntu-26`: OBS 33 ya no admite Ubuntu 24.04 y su PPA apunta a 26.04 (Qt >= 6.10, por lo que se compila la ruta Wayland de `multiview_window.cpp`). La primera ejecución correcta fue el 24/10/2026, con libobs 32.2.0 del PPA disponible entonces, Qt 6.10.2, `-Werror` y 3 de 3 pruebas. En los runners 26.04, apt solicita índices `amd64v3`, que el PPA deja vacíos, y solo ofrece el OBS Studio de Ubuntu (32.1.0). Por eso el job descarga el paquete `.deb` del índice `amd64` del PPA por HTTPS, comprueba su SHA256 (sin verificar la firma GPG) y lo instala con apt. Desde el 3/11/2026, el PPA solo ofrece OBS 33.0.0 para 26.04; el paquete `.deb` 32.2.0 para `resolute` ya no está. El job compila contra libobs 33 y falla si cambia la versión principal. OBS 32 rechaza un `.so` compilado contra libobs 33, así que ya no se publica un ZIP de Ubuntu 26.04 para OBS 32; quienes usen OBS 32 en Linux deben instalar el ZIP de Ubuntu 24.04. `buildspec.json` sigue usando OBS 32.1.2 para Windows y macOS; la misma DLL de Windows también se probó en OBS 33.0.0. El `.so` para 26.04 no se ha ejecutado dentro de OBS.

Cada job descarga el código, configura con el preset de CI, compila en `RelWithDebInfo`, ejecuta `ctest --output-on-failure -C RelWithDebInfo` (las pruebas no requieren OBS ni Qt) y sube el plugin. Los presets de CI activan `CMAKE_COMPILE_WARNING_AS_ERROR`: cualquier warning del compilador falla el build.

- Windows y macOS: la configuración descarga OBS 32.1.2, obs-deps y Qt6 (2025-08-23), según los hashes de `buildspec.json`, y compila libobs/frontend-api desde el código fuente, como obs-plugintemplate. El preset `windows-x64` especifica "Visual Studio 18 2026" (el generador local); el runner tiene VS 2022, por lo que el workflow usa `-G "Visual Studio 17 2022" -A x64`.
- Ubuntu: CMake no descarga dependencias; libobs/frontend-api vienen del PPA `ppa:obsproject/obs-studio` y Qt6 de Ubuntu (los mismos paquetes que obs-plugintemplate).
- Permisos: solo `contents: read`. No hay secretos, firma, notarización ni instalador. Las publicaciones las realiza `release.yml`. Una ejecución nueva para la misma referencia cancela la anterior. Se usan `actions/checkout@v4` y `actions/upload-artifact@v4`.
- libcurl (búsqueda de actualizaciones): `find_package(CURL REQUIRED)` -> `CURL::libcurl`. Windows usa obs-deps (`.deps/obs-deps-*/lib/cmake/CURL`, libcurl 8.12.1 con Schannel); en tiempo de ejecución se usa la `libcurl.dll` que OBS instala junto a `obs64.exe`, no incluida en el ZIP. macOS usa libcurl del SDK, como el frontend de OBS. Ubuntu instala `libcurl4-openssl-dev` en `build.yml`; en tiempo de ejecución usa `libcurl4`, dependencia de OBS.
- El marcador de `qlalr.exe` (consulta `dev-environment-notes.md`) solo se necesita en local; en los runners está disponible el ejecutable real.

## Publicación (`.github/workflows/release.yml`)

Se inicia al enviar una etiqueta `v*.*.*`. Por ahora debe ser numérica, `vMAJOR.MINOR.PATCH` (por ejemplo, `v0.2.0`): `cmake/common/bootstrap.cmake` pasa la versión de `buildspec.json` a `project(VERSION ...)`, que solo acepta números, así que `check` rechaza versiones preliminares como `0.2.0-rc.1`. `build.yml` se ejecuta en push a ramas, pull requests, manualmente y como workflow reutilizable (`workflow_call`); la publicación lo invoca para compilar y probar una sola vez.

| Job | Función | Permisos |
| --- | --- | --- |
| `check` | Comprueba que la etiqueta tenga formato `vMAJOR.MINOR.PATCH`, coincida con `version` en `buildspec.json` (leída con `jq`) y que `CHANGELOG.md` tenga una sección `## <versión>` no vacía (`.github/scripts/changelog-section.sh`). | `contents: read` |
| `build` | Ejecuta `uses: ./.github/workflows/build.yml` (Windows, macOS y Ubuntu, con pruebas y carga de artefactos). | `contents: read` |
| `release` | Descarga artefactos, crea ZIP y `SHA256SUMS.txt`, extrae las notas de `CHANGELOG.md` y publica con `.github/scripts/publish-release.sh`. Una publicación existente para la etiqueta hace fallar el job; si ya hay un borrador de una ejecución fallida, se reutiliza. Comprueba los nombres de los artefactos antes de publicar. | `contents: write`, solo en este job |

Los ZIP están organizados para extraerse directamente en la carpeta de plugins de OBS:

- `obs-multiview-pro-<versión>-windows-x64-obs33.zip`: `obs-multiview-pro/obs-multiview-pro.dll`, `.pdb` y `obs-multiview-pro/data/locale/*.ini` (estructura nueva de OBS 33, en `C:\ProgramData\obs-studio\plugins\`).
- `obs-multiview-pro-<versión>-windows-x64-obs32.zip`: `obs-multiview-pro/bin/64bit/obs-multiview-pro.dll`, `.pdb` y `obs-multiview-pro/data/locale/*.ini` (OBS 32; OBS 33 marca esta estructura como heredada). Ambos ZIP usan la misma DLL, compilada contra OBS 32.1.2 y probada también en OBS 33.0.0. El job verifica que cada ZIP solo contenga su propia estructura.
- `obs-multiview-pro-<versión>-macos-universal.zip`: bundle `obs-multiview-pro.plugin` comprimido con `ditto`; las traducciones están en `Contents/Resources/locale/`.
- `obs-multiview-pro-<versión>-ubuntu-24.04-x86_64.zip`: `obs-multiview-pro/bin/64bit/obs-multiview-pro.so` y `obs-multiview-pro/data/locale/*.ini`.
- `obs-multiview-pro-<versión>-ubuntu-26.04-x86_64-obs33.zip`: `obs-multiview-pro/obs-multiview-pro.so` y `obs-multiview-pro/data/locale/*.ini` (estructura OBS 33; normalmente se instala en `$XDG_DATA_HOME/obs-studio/plugins/`, habitualmente `~/.local/share/obs-studio/plugins/`).
- `SHA256SUMS.txt`: checksums `sha256sum` de los cinco ZIP.

Los recursos de idioma (`data/locale/*.ini`) se copian mediante `target_install_resources`: al directorio de ejecución junto al plugin (`rundir/<CONFIG>/obs-multiview-pro/locale/` en Windows y Linux) y al bundle de macOS (`Contents/Resources/locale/`). La publicación los coloca en `obs-multiview-pro/data/locale/`, la carpeta de datos asociada por OBS a `obs-multiview-pro/bin/64bit/`. El build y la publicación comprueban que estén `en-US.ini` y `es-ES.ini`. Si faltan los locales, el plugin puede cargarse y usa el texto español embebido; el log registra `locale files not found` y advierte por cada clave sin traducción.

No se usan actions de terceros además de `actions/checkout@v4`, `actions/upload-artifact@v4`, `actions/download-artifact@v4` y `gh` (preinstalado en los runners; usa `github.token`).

Para publicar: cambia `## Unreleased` por `## <versión>` en `CHANGELOG.md`, actualiza `version` en `buildspec.json` al mismo número, crea un commit, luego ejecuta `git tag v<versión>` y envía la etiqueta.

Verificaciones que se hicieron sin ejecutar una publicación real: estructura YAML con un parser local del subconjunto utilizado (sin PyYAML), extracción de notas con un CHANGELOG de prueba y pasos de empaquetado/publicación con artefactos ficticios y un `gh` simulado. Se comprobaron nombres y contenido de ZIP, checksums, publicación nueva, reintento de borrador, rechazo de publicaciones ya existentes y contenido inesperado. También se probó extracción desde un CHANGELOG CRLF con encabezados dentro de bloques de código. Las rutas se contrastaron con `CMakePresets.json` y las cargas de `build.yml`.

Al publicar por primera vez, comprueba: que `check` valide versión y CHANGELOG; que pasen los jobs reutilizables; que los artefactos descargados incluyan los binarios y locales esperados; y que el borrador reciba los cinco ZIP, supere la comprobación de nombres y se publique. En Ubuntu, confirma que `libcurl4-openssl-dev` se encuentre con `find_package(CURL)`; en macOS, que `find_package(CURL)` encuentre libcurl del SDK o de obs-deps para arm64 y x86_64.

## Estado y áreas sin probar en ejecución

`build.yml` compila y ejecuta pruebas unitarias en Windows, macOS y Ubuntu en cada push. Las pruebas no requieren OBS ni Qt. **Solo se ha probado la ejecución en Windows 11 con OBS 32.2 y 33.0.0.** En macOS y Linux el plugin compila con `-Werror`, pero todavía no se ha iniciado dentro de OBS.

- Creación de la superficie en `src/multiview_window.cpp`: macOS usa Metal; Linux X11, OpenGL. Wayland requiere Qt >= 6.9; la versión de Ubuntu 24.04 usa Qt 6.4 y deja la ventana vacía en Wayland (inicia OBS con `QT_QPA_PLATFORM=xcb`). La versión Ubuntu 26.04 usa Qt 6.10 e incluye la ruta Wayland, aún sin probar en ejecución.
- Fuentes (`Helvetica` en macOS, `Monospace`/`Sans Serif` en Linux): las métricas de las etiquetas pueden diferir de Windows.
- Renderizado en Metal y OpenGL: solo se ha probado Direct3D 11.
- Búsqueda de actualizaciones: libcurl del sistema en macOS y Linux, todavía sin probar.

Si algo falla en CI: con `-Werror`, el primer error en macOS/Linux suele ser un warning de clang/gcc (MSVC es menos estricto). El job de macOS requiere Xcode >= 16.0 (`cmake/macos/compilerconfig.cmake`). `cmake/macos/enable-swift.cmake` es necesario mientras se compila con OBS 32.1; OBS 32.2 activa Swift por sí mismo.
