# P26 - Efecto 3D de compresión no uniforme en fieltro sobre pérdida de carga

![alt text](imagenes/image.png)
## Consideraciones iniciales
Este proyecto es una extensión de la investigación de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746), donde se modeló un electrodo poroso en 3D de una batería de flujo redox. El cambio realizado respecto al [modelo original](https://github.com/mrlucx/rfb-species-model) es la implementación de un gradiente de porosidad para simular la compresión no uniforme del electrodo.

El código final, debido a la gran carga computacional aun no ha sido ejecutado en su totalidad, solo ha sido probado en el modo `QUIK_TEST`. Sin embargo, se realizó uns simulación con dimensiones reducidas para obtener resultados parciales.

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

En este sentido, una mayor compresión del electrodo provoca un aumento de la conversión, ya que la menor porosidad permite mayor contacto del electrolito con las fibras internas. Una mayor conversión se traduce en más intercambio iónico y más energía almacenda. Sin embargo, también se produce el efecto contrario, la menor porosidad provoca que las bombas deban realizar más trabajo para que pase el electrolito debido a las pérdidas de presión. El diseño de las celdas debe estar enfocado en aumentar la energía almacenada considerando estos dos efectos.

## Brecha, modificación y resultado principal
Para calcular los efectos hidrodinámicos, como la caída de presión, producidos por la compresión del electrodo se realizan modelaciones computacionales que ofrecen resultados aceptables según los supuestos utilizados. OpenFOAM ha resultado ser una herramienta útil para simular los electrodos en 3D 
[[6]](https://doi.org/10.1016/j.ces.2026.124746)
[[7]](https://doi.org/10.1016/j.energy.2026.141524).
La brecha encontrada en estas simulaciones, es que estas modelan el electrodo a partir de porosidades constantes que varían según la zona (bajo canal, bajo costilla, intrusión en canal y canal libre). Sin embargo, la porosidad cambia suavemente en un electrodo real, por lo tanto, un gradiente resulta más preciso para modelar la compresión no uniforme.

En esta solución, se mantuvo la consigna de separar el electrodo en distintas zonas, aunque, siguiendo el estudio de [Wang et al. (2023)](https://doi.org/10.1016/j.est.2023.108465), la zona bajo canal, incluyendo la intrusión, presenta un gradiente de porosidad considerable. De esta manera, a partir del código de [Ortiz et al. (2027)](https://github.com/mrlucx/rfb-species-model), se implementó un gradiente de porosidad lineal en esta zona, eliminando el supuesto de porosidad constante.

## Modelación numérica y computacional
El archivo `modelo.md` contiene toda la información del modelo físico, matemático y computacional.

## Análisis de resultados
La simulación resulta exitosa, tal como se muestra en la imagen adjunta producto de un test rápido. Se pueden observar las tres zonas definidas: canal libre, bajo canal incluendo intrusión y bajo costilla. Sin embargo, se deben considerar ciertos aspectos.

### Modelo no comparable con el original

La zona bajo canal presenta un gradiente de la forma

$$\varepsilon(x) = \varepsilon_0-\frac{\varepsilon_0-\varepsilon_1}{h_1-h_0}(x-h_0)$$

Donde $\varepsilon_0$ es la porosidad sin comprimir en la interfaz electrodo-canal. $\varepsilon_1$ es la porosidad en la interfaz electrodo-membrana igual a la porosidad en la región bajo costilla, es un dato experimental dependiente de la razón de compresión del electrodo $CR = (h_1-h_c)/(h_1-h_0)$. Luego, $h_1$ y $h_0$ son las alturas en el eje x donde termina y empieza la zona bajo canal incluyendo la intrusión, respectivamente, mientras que $h_c$ es la altura donde empieza la zona bajo costilla.

En el proyecto se utiliza un valor de $\varepsilon_0=0.94$ tal como en el artículo original. En cambio, el valor $\varepsilon_1=0.88$ es un valor arbitrario para simular una leve compresión, estimado a partir de datos experimentales de electrodos similares
[[8]](https://doi.org/10.1016/j.jechem.2018.03.022)
[[9]](https://doi.org/10.1016/j.est.2016.10.003)
. En cuanto a las dimensiones físicas del electrodo, se consideraron los valores originales con la diferencia de que $h_0$ está 0.25 mm más abajo, para simular una intrusión del electrodo para una intrusión leve según Wang et al. (2023).

Teniendo esto en cuenta, surgen dos problemas con el modelo y su posterior comparación. Primero, los parámetros $\varepsilon_0$, $\varepsilon_1$, $h_0$, $h_1$ y $h_c$ están correlacionados y son distintos en cada electrodo. Para este proyecto, como se mencionaba, algunos se estimaron a partir de electrodos distintos, por lo tanto, no se representa fielmente el comportamiento del electrodo comercial de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746). Segundo, el artículo original simula una compresión y porosidad constante, $CR=0\%$ y $\varepsilon_{\text{original}}=0.94$ (caso base). Para que este modelo sea comparable con el original es necesario que las compresiones y las porosidades en la interfaz de la membrana sean iguales, en este caso $CR\approx7.2\%$ y $\varepsilon_1=0.88$.

### Resultados parciales no escalables

Ante la falta de resultados finales debido a los requerimientos del código, solo se tienen los resultados parciales del escalamiento hecho para poder ejecutarse en un computador promedio.

Los cambios realizados son:
- Cambio en el requerimiento de núcleos de CPU de 12 a 4.
- Reducción de la longitud axial (eje $z$) de 50 mm a 12.5 mm. Lo que redujo el total de celdas evaluadas de 700000 a 125000.

Tras esto, se hizo una ejecución completa con `Allrun` con un tiempo de cómputo de aproximadamente 4 horas. Los resultados parciales son:
- Conversión $X_A=0.335\%$
- Caída de presión $\Delta P=408.3\ Pa$

Debido a la reducción de dimensiones estos valores son menores que los del caso base de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746), con $X_A=0.55\%$ y $\Delta P = 1794\ Pa$. Para que sean comparables se deberían reducir las dimensiones del caso base original.

### Próximos resultados finales
Se espera que el código sea ejecutado en un clúster o un computador de alta gama. El número de núcleos requeridos vuelven a ser 12 y el la longitud axial vuelve a ser de 50 mm.

Sobre los resultado, si se logra una igualdad de condiciones para comparar, se espera que la caída de presión aumente ya que el supuesto de compresión uniforme la subestima respecto a datos experimentales al igual que el potencial de celda (conversión) [[5]](https://doi.org/10.1016/j.est.2023.108465).

## Conclusiones
El escalamiento industrial de las BFRV depende de la optimización de su diseño y para esto es impresindible contar con modelos computacionales que representen fielmente la realidad. De esta manera, se pueden calcular parametros clave como la caída de presión y la conversión para mejorar el rendimiento de la batería. OpenFOAM resulta en una herramienta de código abierto útil para simular la hidrodinámica transciente en tres dimensiones dentro del electrodo poroso.

En la literatura, la presición de  los resultados de las simulaciones respecto a datos experimentales depende de los supuesto utilizados en la modelación. En este caso, la compresión uniforme resulta en una simplificación considerable que subestima la caida de presión y la conversión del electrodo. Por esta razón este proyecto resulta más preciso que el de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746).

En cuanto a las limitaciones, como se mencionaba en el análisis de resultados, el gradiente de la porosidad depende de datos experimentales de la microestructura del electrodo ante el efecto de la compresión. Por esta razón cada electrodo analizado requiere valores distintos.

Por otro lado, el código es costoso computacionalmente, por esta razón este proyecto no cuenta con resultados concretos. Se ha utilizado el mismo método numérico que el artículo original. No se ha evaluado hasta que punto aumentar el paso de tiempo o reducir la malla afecta la representatividad del problema con el objetivo de reducir el tiempo de computo.

Para investigaciones futuras, se espera que se realicen optimizaciones que maximicen el rendimiento de la celda a partir de este nuevo caso base con compresión no uniforme. Se debe calcular qué diseño de celda, incluyendo la razón de compresión, geometría de canal, electrodo utilizado, entre otros, es el mejor almacenando energía. Esto implica, buscar el diseño con la mayor conversión, lo que produce más energía almacenada, y con la menor pérdida de presión, para que las bombas consuman menos energía.

# Ejecución

Luego de copiar el repositorio, se deben compilar los resolvedores.
```bash
cd utilities/setGradedPorosity && wclean && wmake
cd ../../solvers/brinkmanPisoFoam && wclean && wmake
cd ../soloSpeciesFoam && wclean && wmake
```

Luego, limpiar los datos de ejecuciones anteriores, ejecutar el código y visualizarlo en Paraview.
```bash
cd cases/BaseCase

# Limpiar
./Allclean

# Test rápido (2 pasos de tiempo)
QUICK_TEST=1 ./Allrun

# Ejecución completa
./Allrun

# Renderización
paraview foam.foam
```

# Declaración de uso de IA
Joaquín Díaz Miranda - P26 - 9 de diciembre de 2026

Usé IA para escribir, depurar o modificar el código. En específico, usé la herramienta Antigravity con el modelo Gemini Flash 3.8 Medium para construir el gradiente de porosidad en OpenFOAM y la modificación de `Allrun` para crear `QUICK_TEST`. Además, se utilizó para modificar las dimensiones y requerimientos del problema para ejecutar el código en mi computador. Se adjuntan los agentes utilizados en la carpeta `.antigravity/agents`. Se modificaron archivos de la carpeta `cases/BaseCase` y se creó `utilities`. Se verificaron los resultados con la renderización en `paraview`.

Tanto `README.md` como `modelo.md` son de elaboración propia. La renderización es de paraview y el diagrama fue hecho con draw.io. La información del modelo computacional se obtuvo del reporte de los agentes.