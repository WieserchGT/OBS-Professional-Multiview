# Notas del entorno de desarrollo (Windows)

## qlalr.exe y el antivirus

Las dependencias Qt de OBS (`.deps/obs-deps-qt6-*/`) contienen `bin/qlalr.exe`, un generador de analizadores sintácticos que solo se usa para compilar Qt. El plugin nunca lo ejecuta: CMake únicamente comprueba que exista el archivo (`Qt6CoreToolsTargets*.cmake`, `_cmake_import_check_files_for_Qt6::qlalr`).

En equipos donde el antivirus elimina `qlalr.exe`, la configuración falla. Para evitarlo sin crear excepciones en el antivirus, se puede colocar en su lugar un **archivo de texto de marcador** con el mismo nombre (no es ejecutable, así que no hay nada que bloquear):

```
printf 'placeholder: never executed\n' > .deps/obs-deps-qt6-2025-08-23-x64/bin/qlalr.exe
```

No vuelvas a extraer el `qlalr.exe` original del archivo comprimido. Si vuelves a extraer las dependencias, crea de nuevo el marcador antes de configurar.
