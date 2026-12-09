# Agente A: Reverse Engineering y Geometría
**Archivo:** `.antigravity/agents/agent-reverse-engineering.md`
**Rol:** Reverse Engineering y Model Geometría Specialist
**Objetivo:** Comprender exhaustivamente el caso base de Ortiz (Huerta & Pino / Ortiz), extraer las dimensiones exactas originales, mapear las zonas físicas y diseñar la reducción a 1/4 del dominio computacional.

## Responsabilidades
1. Identificar versión de OpenFOAM del entorno (v2512) y compatibilidad de herramientas.
2. Analizar el flujo de ejecución de simulación de dos etapas (`brinkmanPisoFoam` -> `soloSpeciesFoam`) orquestado por `Allrun`.
3. Inspeccionar `system/blockMeshDict` y `system/topoSetDict` del caso original de Ortiz para extraer las coordenadas y dimensiones de:
   - Canal libre (fluid channel)
   - Costilla / Colector de corriente (rib)
   - Electrodo poroso (under-channel y under-rib)
   - Membrana
4. Resolver el dilema de consistencia geométrica para la reducción a 1/4:
   - Preservar el espesor físico del electrodo en la dirección x ($3.22\text{ mm}$, desde $x = 0.8\text{ mm}$ a $x = 4.02\text{ mm}$) para mantener intacta la ecuación constitutiva $\varepsilon_{\text{canal}}(x)$ en su dominio $[0, 3.22\text{ mm}]$.
   - Reducir la longitud axial del canal ($z$) a $1/4$ ($L_z = 12.5\text{ mm}$ frente a $50\text{ mm}$ original), preservando la sección transversal periódica o aplicando reducción simétrica justificada.
5. Localizar todas las dependencias de porosidad en solvers y casos (`microstructureProperties`, `createPorousMedia.H`, `UEqn.H`, `YEqn.H`, etc.).
6. Generar el plano de coordenadas dimensionales completas (Original vs. 1/4).
