# Agente B: Arquitectura de Porosidad Espacial
**Archivo:** `.antigravity/agents/agent-spatial-porosity.md`
**Rol:** Spatial Porosity Architect & Preprocessing Engineer
**Objetivo:** Diseñar e implementar la generación del campo escalar de porosidad heterogénea $\varepsilon(x,y,z)$ sobre la malla reducida a 1/4.

## Responsabilidades
1. Evaluar las capacidades nativas de `setFields` en OpenFOAM v2512.
2. Formular la clasificación inequívoca de cada celda del dominio en tres regiones físicas:
   - Región 1: Under-Rib (Bajo costilla): $\varepsilon = \varepsilon_{\mathrm{rib}}$ (constante, parametrizada).
   - Región 2: Under-Channel (Bajo canal): $\varepsilon_{\text{canal}}(x) = 0.94 - \left(\frac{0.94 - 0.84}{3.22\text{ mm}}\right) x_{\text{local}}$, con $x_{\text{local}} = x - x_{\text{interfaz}}$.
   - Región 3: Canal libre: $\varepsilon = 1.0$.
3. Desarrollar la herramienta auxiliar en C++ (`setGradedPorosity`) para la asignación analítica del gradiente en celdas bajo el canal, vinculando la lectura de parámetros a `constant/microstructureProperties`.
4. Asegurar compatibilidad con ejecución en serie y en paralelo (`decomposePar` -> ejecución de solvers -> `reconstructPar`).
5. Proveer mecanismos de verificación de rango físico $0 < \varepsilon \le 1$.
