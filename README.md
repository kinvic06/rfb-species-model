# P26 - Efecto 3D de compresión no uniforme en fieltro sobre pérdida de carga
Joaquín Díaz Miranda
![alt text](image.png)
## Consideraciones iniciales
Este proyecto es una extensión de la investigación de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746), donde se modeló un electrodo poroso en 3D de una batería de flujo redox. El cambio realizado respecto al [modelo original](https://github.com/mrlucx/rfb-species-model) es la implementación de un gradiente de porosidad para simular la compresión no uniforme del electrodo.

El código final, debido a la gran carga computacional aun no ha sido ejecutado en su totalidad, solo ha sido probado en el modo `QUIK_TEST`. Sin embargo, es posible ejecutar el código en aproximadamente 4 horas en un computador de 4 núcleos si se reduce la longitud axial.

## Tecnología e impacto en la transición energética
Se sabe que el mayor problema de las energías renovables no convencionales (ERNC), como la solar o eólica, es su intermitencia durante el día. Según la Asociación Chilena de Energías Renovables y Almacenamiento (ACERA), en 2025 se vertieron 6084 GWh de ERNC teniendo una participación del 42,4% de la energía generada 
[[1]](https://www.acera.cl/acera-presenta-balance-2025-del-sistema-electrico-de-los-records-renovables-al-desafio-de-la-ejecucion/)
. Ante esta problemática y la proyección de un aumento creciente de la participación de las ERNC, el almacenamiento de energía se convierte en un pilar fundamental para el futuro 
[[1]](https://www.acera.cl/acera-presenta-balance-2025-del-sistema-electrico-de-los-records-renovables-al-desafio-de-la-ejecucion/)
[[2]](https://www.acera.cl/renovables-afianzan-su-peso-en-la-matriz-electrica-chilena-pero-los-recortes-revelan-el-desafio-de-integrar-la-nueva-capacidad/)
[[3]](https://www.iea.org/reports/renewables-2024)
. Entre las tecnologías de almacenamiento, las baterías de flujo redox desacoplan la capacidad energética (volumen del tanque y concentración del electrolito) de la potencia (área del electrodo), lo que permite una operación escalable a largo plazo
[[4]](https://doi.org/10.1149/2.F06103if)
. Las baterías de flujo redox de vanadio (BFRV) son la tecnología más madura y ha recibido una atención considerable debido a su capacidad para superar el problema de la contaminación del electrolito provocada por el cruce de iones a través de la membrana
[[5]](https://doi.org/10.1016/j.est.2023.108465).

De acuerdo con [Wang et al. (2023)](https://doi.org/10.1016/j.est.2023.108465) una BRFV almacena energía en dos soluciones de iones vanidio, alojadas en depósitos de electrolito negativo y positivo. Ambos electrolitos circulan mediante bombas a través de una celda electroquímica. Por lo general, cada celda consta de un ánodo, un cátodo y una membrana de intercambio iónico que facilita la difusión de protones a través de ella, al tiempo que impide la mezcla de las soluciones electrolíticas provenientes de los dos depósitos. Las reacciones electroquímicas tienen lugar en el electrodo, el cual, idealmente, debe permitir un transporte eficaz del electrolito, ofrecer suficientes sitios activos para la reacción y conducir electrones con baja resistencia. El fieltro de grafito es un material de electrodo utilizado habitualmente. En su estado original, este material es altamente permeable y compresible. Para reducir la resistencia de contacto entre el electrodo y la placa de grafito durante el montaje de la batería, es necesario comprimir el electrodo poroso y, como consecuencia, se modifican tanto la geometría como las propiedades electroquímicas del material poroso original.

## Brecha, modificación y resultado principal
Para calcular los efectos hidrodinámicos, como la caída de presión, producidos por la compresión del electrodo se realizan modelaciones computacionales que ofrecen resultados aceptables según los supuestos utilizados. OpenFOAM ha resultado ser una herramienta útil para simular los electrodos en 3D 
[[6]](https://doi.org/10.1016/j.ces.2026.124746)
[[7]](https://doi.org/10.1016/j.energy.2026.141524).
La brecha encontrada en estas simulaciones, es que estas modelan el electrodo a partir de porosidades constantes que varían según la zona (bajo canal, bajo costilla, intrusión).

En esta solución, se mantuvo la consigna de separar el electrodo en distintas zonas, sin embargo, siguiendo el estudio de [Wang et al. (2023)](https://doi.org/10.1016/j.est.2023.108465), la zona bajo canal, incluyendo la intrusión presenta un gradiente de porosidad considerable. De esta manera, a partir del código de [Ortiz et al. (2027)](https://github.com/mrlucx/rfb-species-model), se implementó un gradiente de porosidad lineal en esta zona, eliminando el supuesto de porosidad constante.

En la imagen adjunta se observa el gradiente aplicado tras una prueba rápida. Se pueden observar las tres zonas definidas: canal libre, bajo canal incluendo intrusión y bajo costilla.

# Declaración de uso de IA
Joaquín Díaz Miranda - P26 - 9 de diciembre de 2026

Usé IA para escribir, depurar o modificar el código. En específico, usé la herramienta Antigravity con el modelo Gemini Flash 3.8 Medium para construir el gradiente de porosidad en OpenFOAM y la modificación de `Allrun` para crear `QUICK_TEST`. Además, se utilizó para modificar las dimensiones y requerimientos del problema para ejecutar el código en mi computador. Se adjuntan los agentes utilizados en la carpeta `.antigravity/agents`. Se modificaron archivos de la carpeta `cases/BaseCase` y se creó `utilities`. Se verificaron los resultados con la renderización en `paraview`.

# Otra declaración
Asumo los descuentos por tiempo de entrega, todo lo que suba después será para que no se malinterprenten las cosas