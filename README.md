# TheWorld_GDN_Viewer

Estensione GDExtension C++20 per Godot 4. Il build multipiattaforma (Windows MSVC/Visual Studio 2026 e Linux con CLion, GCC o Clang) è gestito dal `CMakeLists.txt` principale in `..\build` e dal relativo `CMakeLists.txt` nella directory del progetto.

## Build multipiattaforma

Da `TerrainTechDemo`:

```powershell
cmake -S .\build -B .\build\out\cmake -A x64
cmake --build .\build\out\cmake --config Debug --target TerrainTechDemo --parallel
```

Su Linux:

```bash
cmake -S build -B build/out/cmake-linux -DCMAKE_BUILD_TYPE=Debug
cmake --build build/out/cmake-linux --target TerrainTechDemo --parallel
```

Le librerie native vengono copiate in `..\TheWorld_Viewer\TheWorld\addons\twviewer\native`; `twmain.gdextension` espone le voci Windows e Linux. Le dipendenze `GSL`, Eigen, `PROJ`, `TheWorld_MapManager`, `TheWorld_Utils`, i test e `jsoncpp` sono attese nelle directory sorelle. `godot-cpp` è atteso come checkout affiancato a `TerrainTechDemo` (oppure indicato con `THEWORLD_GODOT_CPP_DIR`). Vedi il README principale per i dettagli su prerequisiti e configurazione di `DataPathWin`/`DataPathLinux`.

## jsoncpp e PROJ

`..\cmake\jsoncpp` adatta il target upstream `jsoncpp_static` al nome `lib_json`. `..\cmake\proj` compila PROJ da sorgente come libreria statica con i dati incorporati, usando l'amalgama SQLite di `TheWorld_MapManager` e il comando `sqlite3` (su Windows in `DipendenzeEsterne\sqlite3.exe` o nel `PATH`). Su entrambe le piattaforme è richiesto CMake 3.22.1 o superiore.

## Note Visual Studio

La soluzione Visual Studio e i file `.vcxproj` restano disponibili per il flusso MSVC esistente. La configurazione CMake produce le stesse DLL e gli stessi nomi Debug/Release (`_d`) nella cartella `..\build\x64` e copia le librerie della configurazione corrente nella cartella `native` dell'addon.
