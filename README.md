# PERÚ CLIENT — Native Mod Scaffold

**Estado:** base de carga/menú/CI; NO es un cliente de hacks terminado.

## Qué contiene
- C++ lifecycle basado en `PL_REGISTER_MOD` de Preloader Android.
- Módulos del menú con nombres agrupados por área y estados `NO DISPONIBLE`.
- Los módulos no funcionales se mantienen desactivados: al intentar activarlos, el callback los vuelve a apagar.
- CMake para Android `arm64-v8a`, `android-28`.
- GitHub Actions que compila, empaqueta y publica el `.levipack` como artifact.

## Qué NO contiene
No implementa hooks de combate, apuntado automático, alcance alterado, hitbox, movimiento alterado ni wallhack/ESP. No hay offsets, slots o firmas inventadas. El menú es solo un registro de módulos de diagnóstico y estado.

## SDK
FetchContent descarga `LiteLDev/preloader-android` tag `0.2.2`. La API usada aquí es:
- `pl::mod::ModContext`
- `PL_REGISTER_MOD`
- `pl::modmenu::ModuleBuilder`
- `pl::modmenu::ConfigType::Toggle`
- `pl::modmenu::unregisterModule`

Confirma el resultado de CI antes de importar. La compilación CI no equivale a prueba dentro de LeviLauncher.

## Build local
Desde una consola con Android NDK y CMake:
```bash
cmake -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-28 \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
python scripts/package.py build
```

El archivo se crea en `dist/peru-client.levipack`.

## Importar
En LeviLauncher: Mods → Añadir Mod → selecciona `peru-client.levipack`.
Después revisa el registro de carga. Si el menú no aparece, guarda el log y revisa compatibilidad del launcher/SDK.
