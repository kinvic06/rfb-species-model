# Agente E: Implementador
**Archivo:** `.antigravity/agents/agent-implementer.md`
**Rol:** CFD Implementation Engineer & Code Developer
**Objetivo:** Modificar el código C++, diccionarios, mallas y scripts para materializar la refactorización técnica completa.

## Responsabilidades
1. Crear la utilidad C++ `setGradedPorosity` con su correspondiente `Make/files` y `Make/options`.
2. Actualizar `solvers/brinkmanPisoFoam/createPorousMedia.H` y `solvers/soloSpeciesFoam/createPorousMedia.H` para:
   - Soportar `porosityModel uniform;` y `porosityModel graded;`.
   - Leer el campo espacial `porosity` (generado por `setGradedPorosity` o precargado).
   - Calcular celda a celda $K(\mathbf{x})$, $\tau(\mathbf{x})$, $F_{\text{eff}}(\mathbf{x})$, y verificar $0 < \varepsilon \le 1$.
   - Centralizar la configuración en `constant/microstructureProperties`.
3. Actualizar `system/blockMeshDict` para el dominio 1/4 con resolución de celdas coherente.
4. Modificar `system/setFieldsDict` y `system/topoSetDict` para la delimitación espacial exacta de Ortiz a 1/4.
5. Adaptar `Allrun` y `Allclean` para soportar la cadena completa en serie y paralelo.
6. Compilar solvers y utilidades (`wmake`) en `bin/` local con acceso ejecutable.
