# Bundled Assimp

These Windows x64 headers, import library, and DLL were copied together from the course model-loading lab archive:

`GUC_312_70_70225_2026-10-14T08_16_06.zip`

Original paths inside the archive:

- `Template/External/include/assimp/`
- `Template/lib/assimp-vc143-mt.lib`
- `Template/x64/Debug/assimp-vc143-mt.dll`

The bundled revision header identifies version 6.0.5. The DLL is an x64 release-runtime build despite its original Debug folder location. It requires the Microsoft Visual C++ x64 runtime supplied by the Visual Studio C++ installation (or the corresponding redistributable on another computer).

Keep the headers, import library, and DLL together when updating Assimp. The license below was preserved from the bundled headers in `ASSIMP-LICENSE.txt`.
