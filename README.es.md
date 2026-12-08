<div align="center">

# 🖥️ OBS-Professional-Multiview

<div align="center">

[![English](https://img.shields.io/badge/English-EN-2980b9?style=for-the-badge)](README.md)
[![Español](https://img.shields.io/badge/Espa%C3%B1ol-ES-c0392b?style=for-the-badge)](README.es.md)
[![Português](https://img.shields.io/badge/Portugu%C3%AAs-PT-27ae60?style=for-the-badge)](README.pt.md)

</div>

**Un multiview de OBS Studio con estilo de realización televisiva: todas las escenas en directo, medidores de audio y paneles de EN EL AIRE / REC / reloj / mezclador en la misma cuadrícula.**
**Un multiview de OBS Studio con estilo de realización televisiva: todas las escenas en directo, medidores de audio y paneles de EN EL AIRE / REC / reloj / mezclador en la misma cuadrícula.**

[![Compilación](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml/badge.svg)](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml)
[![Última versión](https://img.shields.io/github/v/release/WieserchGT/OBS-Professional-Multiview?sort=date)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/latest)
[![Descargas](https://img.shields.io/github/downloads/WieserchGT/OBS-Professional-Multiview/total)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases)
[![Licencia: GPL v2+](https://img.shields.io/badge/license-GPL--2.0--or--later-blue.svg)](LICENSE)

![OBS Studio](https://img.shields.io/badge/OBS%20Studio-32.1%2B-302E31?logo=obsstudio&logoColor=white)
![Plataformas](https://img.shields.io/badge/platforms-Windows%20%C2%B7%20macOS%20%C2%B7%20Linux-lightgrey)
![Probado](https://img.shields.io/badge/runtime%20tested-Windows%2011-informational)

[Español](#español)

<img src="docs/images/02-status8.png" alt="Multiview Pro con paneles EN EL AIRE, REC, reloj y mezclador" width="860">

<img src="docs/images/01-scenes8.png" alt="Diseño solo de escenas, aspecto nativo" width="420">
<img src="docs/images/03-scenes24.png" alt="Diseño de 24 escenas" width="420">

<img src="docs/images/05-settings.png" alt="Configuración" width="330">
<img src="docs/images/07-updates.png" alt="Actualizaciones y registro de cambios" width="330">

<sub>Contenido y valores de estado de demostración. Arriba: 8 paneles + estado. En medio: solo escenas (aspecto nativo) y 24 escenas. Abajo: configuración y actualizaciones.</sub>

</div>

---

## Español

**Contenido:** [Funciones](#funciones) · [Preajustes](#preajustes) · [Instalación](#instalación) · [Uso](#uso) · [Configuración y actualizaciones](#configuración-y-actualizaciones) · [Limitaciones](#limitaciones) · [Compilar desde el código fuente](#compilar-desde-el-código-fuente) · [Licencia](#licencia)

### Funciones

- **Aspecto nativo**: los mismos paneles, contornos, áreas seguras y nombres de escenas que el multiview integrado; cada escena se dibuja en cada fotograma.
- **Audio**: medidores estéreo con escala en dB en el programa y la vista previa; medidores L/R delgados en cada panel de escena (la fuente de audio más alta de la escena); un panel de mezclador con las fuentes de audio de la escena del programa (y de la escena de vista previa en modo estudio) y los dispositivos de audio globales.
- **Paneles de estado**: EN EL AIRE (duración, tasa de bits, fotogramas perdidos, conexión, servicio), REC (duración, archivo, tamaño), reloj.
- **Edición en el momento**: clic, doble clic, arrastrar para intercambiar, menú con el botón derecho, clic en el nombre de un panel para elegir su escena.
- **Recuerda** el preajuste, las opciones y las asignaciones de paneles por ventana y por colección de escenas.
- **Ligero**: no se asigna memoria por fotograma en la ruta de dibujo; con los medidores desactivados no se procesa audio.
- **Idiomas**: español (el idioma predeterminado, con respaldo integrado) e inglés, según el idioma de OBS.

### Preajustes

| Familia | Escenas | Paneles |
| --- | --- | --- |
| Solo escenas | 4 · 8 · 16 · 24 · 32 | programa, vista previa, escenas (8 y 24 idénticos al multiview nativo) |
| Con estado | 4 · 12 · 20 · 28 | programa, vista previa, escenas, EN EL AIRE, REC, reloj, mezclador |

<p align="center"><img src="docs/images/04-presets.png" alt="Selector de preajustes" width="620"></p>

### Instalación

Descarga el archivo zip correspondiente a tu sistema desde [Releases](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/tag/v1.2.1) y descomprímelo en la carpeta de plugins. Cierra OBS antes. Requiere OBS Studio 32.1 o posterior (probado en 32.2 y 33.0.0).

| Sistema operativo | Zip | Descomprimir en |
| --- | --- | --- |
| Windows, OBS 33 o posterior | `obs-multiview-pro-1.2.1-windows-x64-obs33.zip` | `C:\ProgramData\obs-studio\plugins\` |
| Windows, OBS 32.1 o 32.2 | `obs-multiview-pro-1.2.1-windows-x64-obs32.zip` | `C:\ProgramData\obs-studio\plugins\` |
| macOS | `obs-multiview-pro-1.2.1-macos-universal.zip` | `~/Library/Application Support/obs-studio/plugins/` |
| Linux, Ubuntu 26.04, OBS 33 o posterior | `obs-multiview-pro-1.2.1-ubuntu-26.04-x86_64-obs33.zip` | `~/.local/share/obs-studio/plugins/` |
| Linux, Ubuntu 24.04, OBS 32.1 o 32.2 | `obs-multiview-pro-1.2.1-ubuntu-24.04-x86_64.zip` | `~/.config/obs-studio/plugins/` |

Los archivos incluyen los archivos de idioma. Consérvalos en la carpeta de datos del plugin: `obs-multiview-pro/data/locale/` en Windows y Linux, o `obs-multiview-pro.plugin/Contents/Resources/locale/` en macOS. Deben permanecer allí tanto `en-US.ini` como `es-ES.ini`.

`SHA256SUMS.txt` contiene las sumas de verificación. Los binarios no están firmados: en macOS permite el plugin en *Ajustes del Sistema → Privacidad y seguridad* o ejecuta `xattr -dr com.apple.quarantine obs-multiview-pro.plugin`. Los zips de Linux son para Ubuntu con el PPA de OBS Studio (no Flatpak ni Snap); OBS 33 solo es compatible con Ubuntu 26.04 o posterior.

Los dos zips de Windows contienen el mismo plugin y solo se diferencian en la estructura de carpetas: OBS 33 lee `obs-multiview-pro\obs-multiview-pro.dll` y marca como *Heredado* el diseño antiguo `bin\64bit`; OBS 32 solo lee `bin\64bit`. Instala uno de ellos; al pasar de OBS 32 a 33, elimina primero la carpeta antigua `obs-multiview-pro` y descomprime el zip de OBS 33. El zip de Ubuntu 26.04 está compilado para OBS 33 (el PPA solo ofrece OBS 33 allí) y OBS 32 no lo acepta: en Linux, los usuarios de OBS 32 deben usar el zip de Ubuntu 24.04. La carpeta Linux del nuevo diseño procede del código fuente de OBS 33, no de la documentación de OBS todavía.

### Uso

Abre **Herramientas → Multiview** (se permiten varias ventanas) y haz clic con el botón derecho en la ventana.

| Acción | Resultado |
| --- | --- |
| Clic en un panel de escena | Modo estudio: establece la vista previa. En caso contrario: establece el programa |
| Doble clic (modo estudio) | Vista previa y, después, transición al programa |
| Arrastrar un panel sobre otro | Intercambia las dos escenas |
| Botón derecho | Diseño, asignar/quitar escena, medidores, medidores en paneles de escena, áreas seguras, siempre en primer plano, configuración |
| Clic en el nombre de un panel | Elige la escena de ese panel |

Las escenas con *Mostrar en Multiview* desactivado se omiten, como en el multiview nativo.

### Configuración y actualizaciones

**Herramientas → Configuración de Multiview...** (o botón derecho → *Configuración...*):

- **Apariencia**: color del borde (el marco debajo de los paneles), opacidad de las etiquetas (50 % de forma predeterminada; 0 oculta las etiquetas y el menú al hacer clic en el nombre), opacidad de los medidores (100 % de forma predeterminada), medidores de audio en los paneles de escena (activados de forma predeterminada, se muestran donde estén activados los medidores de la ventana), ventanas de multiview siempre en primer plano (desactivado de forma predeterminada; el diálogo de configuración permanece por encima). Los cambios se muestran en directo en todas las ventanas.
- **Actualizaciones**: *Buscar actualizaciones* ahora o automáticamente una vez al día (activado de forma predeterminada, nunca durante la transmisión o la grabación). Una versión más reciente muestra su registro de cambios y *Abrir página de descarga*; *Omitir esta versión* detiene el recordatorio. Una comprobación automática nunca abre una ventana: añade una línea al registro y una opción *Actualización disponible* al menú.
- **Privacidad**: cada comprobación es una solicitud HTTPS a `api.github.com` que solo envía la versión del plugin en el User-Agent (GitHub ve tu IP, como en cualquier conexión). No se descarga ni instala nada. Para desactivarla, desmarca *Buscar actualizaciones automáticamente*. Más información en [SECURITY.md](SECURITY.md).

### Limitaciones

- Probado en tiempo de ejecución únicamente en **Windows 11 con OBS 32.2 y 33.0.0** (Direct3D 11). Las compilaciones para macOS y Linux se compilan y superan las pruebas unitarias en CI, pero nunca se han ejecutado: agradecemos los informes.
- Linux con Wayland: el zip de Ubuntu 24.04 deja la ventana vacía (necesita Qt 6.9, pero esa compilación usa 6.4); inicia OBS con `QT_QPA_PLATFORM=xcb`. El zip de Ubuntu 26.04 está compilado con Qt 6.10 e incluye la ruta de Wayland, que aún no se ha probado.
- Medidores: el programa sigue la mezcla del programa (pista 1); la vista previa y los paneles de escena muestran la fuente de audio más alta de su escena (posfader; las fuentes de audio que el mezclador de OBS muestra para una escena, además de las de escenas anidadas y grupos). Una escena no tiene audio propio: las fuentes que solo se reproducen en emisión (medios configurados como *Reiniciar al activarse*) permanecen en silencio fuera de emisión. Se miden como máximo 128 fuentes por ventana (mezclador, vista previa y luego paneles en orden); las demás se anotan en el registro de OBS.
- Panel de mezclador: como máximo 7 fuentes junto a PGM (primero los dispositivos globales, luego la escena del programa y después la escena de vista previa); las demás se omiten y se anotan en el registro de OBS.
- *CACHE* muestra la congestión de salida (OBS no tiene indicador de caché). No hay panel de estado de NDI.
- Cada ventana de multiview abierta mide sus propias fuentes (un medidor de volumen por fuente y ventana); una ventana oculta o minimizada no procesa audio.
- Con *siempre en primer plano*, los propios diálogos de OBS (propiedades, configuración) pueden abrirse detrás del multiview, igual que ocurre con los proyectores de OBS mantenidos en primer plano.

### Compilar desde el código fuente

```
cmake --preset windows-x64        # o macos | ubuntu-x86_64
cmake --build --preset windows-x64
ctest --test-dir build_x64 -C RelWithDebInfo
```

CMake descarga OBS, sus dependencias y Qt en Windows y macOS. En Ubuntu, instala primero `libobs-dev`, `qt6-base-dev`, `qt6-base-private-dev` y `libcurl4-openssl-dev`. Más información en [docs/ci-notes.md](docs/ci-notes.md) y [docs/dev-environment-notes.md](docs/dev-environment-notes.md). Para añadir un idioma, consulta [CONTRIBUTING.md](CONTRIBUTING.md).

### Licencia

GPL-2.0-or-later; consulta [LICENSE](LICENSE).

[Incidencias](https://github.com/WieserchGT/OBS-Professional-Multiview/issues) · [Seguridad](SECURITY.md) · [Registro de cambios](CHANGELOG.md) · [Contribuir](CONTRIBUTING.md)
