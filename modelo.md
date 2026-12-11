# Modelación del electrodo poroso
En resumen, se utiliza el mismo modelo y [código](https://github.com/mrlucx/rfb-species-model) de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746). Las modificaciones realizadas son:
- Porosidad pasó de ser una constante a ser una función por partes que distinge las zonas bajo costilla y bajo canal, esta última teniendo un gradiente lineal en el eje $x$.
- Creación del modo de ejecución `QUIK_TEST` para hacer pruebas de funcionamiento en solo dos pasos de tiempo.

## Modelo físico

![alt text](imagenes/Electrodo.svg)

El sistema consiste en una media celda de una BFRV, consiste en una sección por la que existe solo un canal de flujo sobre el electrodo poroso. En la imagen, la placa de presión y la membrana solo son referenciales, no forman parte del modelo. El electrolito ingresa a velocidad constante de $0.25\ ms^{-1}$ por el canal de flujo en $z=0$. Una fracción del electrolito con especies de vanadio y ácido disueltas permea en el electrodo poroso donde se realiza la reacción de transferencia $VO^+_2+2H^++e^-\leftrightarrow VO^{2+}+H_2O$. Como la membrana no está modelada, no hay transporte de protones, por lo que actúa como muro impermeable, al igual que la placa bipolar y las paredes laterales. Se desprecia la cinética electroquímica y los efectos de presión, el enfoque del modelo son el transporte difusivo y convectivo con una cinética de reacción simple de primer orden.

Se asume un flujo laminar isotérmico e incompresible de un fluido newtoniano ($Re  < 2000$) [[1]](https://doi.org/10.1016/j.jpowsour.2016.01.048), con propiedades físicas homogéneas y constantes [[2]](https://doi.org/10.1039/D2TA00690A) a execpción de la porosidad y las propiedades que dependen de esta. Se elimina este supuesto respecto a la investigación de [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746) debido a que se ha demostrado que la placa de presión no comprime uniformemente, lo que produce distintas porosidades [[3]](https://doi.org/10.1016/j.est.2023.108465), por lo que se considera una función por partes con un gradiente lineal en la zona bajo canal. Además, se considera que el estado estacionario se alcanza a los 0.1 s, por lo que primero se calcula el campo de velosidad y después la conservación de especies sobre el perfil de velocidad.
## Modelo matemático
De igual forma que [Ortiz-Alfaro et al. (2027)](https://doi.org/10.1016/j.ces.2026.124746), las ecuaciones gobernantes del modelo son las siguientes. La hidrodinámica de flujo libre se describe mediante las ecuaciones de continuidad y de Darcy-Brinkman-Forchheimer:
$$\nabla \cdot \mathbf{u} = 0$$

$$\frac{1}{\varepsilon}\frac{\partial \mathbf{u}}{\partial t} + \frac{1}{\varepsilon_f^2}\left(\mathbf{u}\cdot\nabla\right)\mathbf{u} = -\nabla p + \frac{\nu}{\varepsilon}\nabla\cdot\left(\nabla\mathbf{u}+(\nabla\mathbf{u})^T\right)-\left(\frac{\nu}{\kappa}+\beta |\mathbf{u}|\right)\mathbf{u}$$

Donde $\mathbf{u}$ es la velocidad en m/s, $p=P/\rho$ es la presión cinemática en $m^2/s^2$, $\rho$ la densidad en $kg/m^3$, $\nu=\mu/\rho$ la viscocidad cinemática en $m^2/s$ y $\mu$ la viscocidad en $Pa\cdot s$. Luego, $\varepsilon$ representa la porosidad (adimensional), $\kappa (\varepsilon)$ la permeabilidad estimada con la fórmula de Kozeny–Carman y $\beta$ el coeficiente de Forchheimer. La fórmula es aplicable a todo el rango de porosidad, si $\varepsilon=1$ se reduce a Navier-Stokes (canal de flujo).

El transporte de especies es gobernado por
$$\varepsilon\frac{\partial c_i}{\partial t}+\nabla\cdot\left(-D'_i\nabla c_i+\mathbf{u}c_i\right)=\sigma_i\left(\frac{4(1-\varepsilon)}{d_f}\right)(k''c_i)$$

Donde $c_i$ es la concentración de la especie $i$ en $mol/m^3$, $D'_i$ es la difusividad efectiva en $m^2/s$ escalada a $\varepsilon/\tau$ (adimensional) en la zona porosa. $\sigma_i$ es el número estequiométrica, $d_f$ el diametro de la fibra cilíndrica del poro en $m$ y $k''$ es la velocidad de reacción superficial de la reacción.

Por último, la porosidad se modela por la siguiente función por partes elaborada a partir del estudio de [Wang et al. (2023)](https://doi.org/10.1016/j.est.2023.108465):

$$\varepsilon(x, y) = \begin{cases} 1.0, & x < h_0 \quad (\text{Canal libre}) \\ \varepsilon_0 - \dfrac{\varepsilon_0 - \varepsilon_1}{h_1 - h_0}(x - h_0), & h_0 \le x \le h_1,\; y \in [0, 0.8]\text{ mm} \quad (\text{Bajo canal}) \\ \varepsilon_{\text{rib}} = 0.88, & h_c \le x \le h_1,\; y \notin [0, 0.8]\text{ mm} \quad (\text{Bajo costilla}) \end{cases}$$

Donde $\varepsilon_0$ es la porosidad sin comprimir en la interfaz electrodo-canal. $\varepsilon_1$ es la porosidad en la interfaz electrodo-membrana igual a la porosidad en la región bajo costilla, es un dato experimental dependiente de la razón de compresión del electrodo $CR = (h_1-h_c)/(h_1-h_0)$. Luego, $h_1$ y $h_0$ son las alturas en el eje x donde termina y empieza la zona bajo canal incluyendo la intrusión, respectivamente, mientras que $h_c$ es la altura donde empieza la zona bajo costilla.

Las condiciones de borde son las mismas del artículo original.

## Modelo computacional
La modelación computacional es la misma que la [original](https://github.com/mrlucx/rfb-species-model). El método numérico es el de volúmenes finitos con el cual se crea una malla de 700000 celdas, no fue necesario cambiarlo. En cuanto a la modificación en `BaseCase`, mediante programación con agentes de IA (declarados en `README.md`):
- se creó el modo `QUIK_TEST` en `Allrun` y
- se implementó el gradiente de porosidad.

Para lo segundo se creó la utilidad de preprocesamiento `setGradedPorosity.C`, esta lee `microstructureProperties` y recorre todas las celdas de la malla , evalúa las coordenadas para clasificar cada celda en canal libre, bajo canal (gradiente lineal en $x$) o bajo costilla y, por último, valida la restricción física $0 < \varepsilon \le 1$ y escribe los campos `porosity` y `epsilon` en la carpeta `0`. De este modo, la modificación solo afecta a la malla y no al método numérico utilizado.

En cuanto a la estabilidad, no se ha evaluado en el modelo completo, pero en el reducido se logra una convergencia satisfactoria.