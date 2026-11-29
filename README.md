# Kirby en la Navidad Negra (1822)

Videojuego 2D desarrollado en **C++17** y **Qt 6** como proyecto final para la asignatura **Informática II** (Universidad de Antioquia, 2026-2), bajo la temática *"Fantasías animadas de la historia de Colombia"*.

---

## Descripción e Historia

La historia se ambienta en la **Navidad Negra de San Juan de Pasto (diciembre de 1822)**, cuando las tropas del batallón Rifles ingresaron a la ciudad en Nochebuena. En esta adaptación animada, **Kirby** llega al centro histórico de Pasto para proteger a los civiles refugiados.

Siguiendo un enfoque familiar y caricaturesco, los enfrentamientos no son letales: al ser derrotados, los enemigos quedan aturdidos y huyen del escenario. Además, Kirby recupera salud consumiendo gastronomía típica de la región (*cuyes*).

---

## Niveles y Mecánicas de Juego

El videojuego cuenta con dos niveles con perspectivas y objetivos diferenciados:

### Nivel 1: Iglesia de Santiago (Vista lateral)
* **Objetivo:** Construir una escalera vertical de 5 tramos (`Escalon`) para alcanzar y soltar la campana superior (`Campana`) antes de que los troncos (`Tronco`) derriben la puerta de la iglesia.
* **Desafíos:** Esquivar troncos que ruedan y caen con física dinámica, calcular los tiempos de oscilación pendular de la campana y enfrentar ráfagas de viento que alteran las trayectorias.

### Nivel 2: Plaza de Nariño (Vista cenital)
* **Objetivo:** Sobrevivir durante **120 segundos** en la plaza principal protegiendo a los civiles.
* **Desafíos:** Evadir patrullas de soldados (`Soldado`), esquivar al Capitán de Rifles (`CapitanRifles`) que gira una bola con cadena (`BolaCadena`), sobrevivir a bombardeos de mortero (`Mortero`) con zonas de advertencia y enfrentar al Oficial Patriota (`OficialPatriota`), controlado por un agente inteligente autónomo.

---

## Controles

| Tecla | Acción |
| :--- | :--- |
| **W A S D** | Desplazar a Kirby por el escenario |
| **Espacio** | Saltar |
| **C** | CANCELAR / CANCELAR EL ESTADO DE GLOBO |
| **X** | Inflarse / Flotar en modo globo |

---

## Arquitectura y Características Técnicas

El proyecto aplica Programación Orientada a Objetos (POO) y está dividido en dos capas estrictamente desacopladas:

* **Capa Lógica (`logica/`):** Implementada únicamente con C++17 estándar y `QtCore` (`qreal`, `QList`, `QPointF`, `QRectF`, `QtMath`), sin dependencias gráficas (`QtWidgets` ni `QtGui`).
* **Capa de Presentación (`gui/`):** Encargada del renderizado 2D mediante `QPainter` (`Lienzo`), la gestión de ventanas y menús (`VentanaPrincipal`) y la reproducción sonora (`Audio` con `QtMultimedia`).

### Componentes principales
1. **Jerarquías de Herencia Propias:** 5 jerarquías base diseñadas sin heredar de clases de Qt (`Entidad`, `Enemigo`, `Proyectil`, `ModeloFisico` y `Nivel`).
2. **Modelos Físicos (`logica/fisica/`):** Simulación de 4 modelos físicos (`MovParabolico`, `MovArmonico`, `MovCircular` y `MovDinamico`) más la perturbación ambiental `Viento`.
3. **Agente Inteligente (`logica/agente/`):** Ciclo de 4 fases implementado en clases independientes (`Percepcion`, `Razonamiento`, `Accion` y `Aprendizaje`), respaldado por `MemoriaNivel` para adaptar el comportamiento del `OficialPatriota` según los aciertos y fallos frente a Kirby.
4. **Dificultad No Trivial (`Dificultad`):** Modos **Fácil**, **Normal** y **Difícil** que ajustan simultáneamente el daño de los troncos (30 / 35 / 45), la intensidad y frecuencia del viento, las ráfagas de mortero, el periodo de oscilación de la campana y el umbral de fallos para el aprendizaje del agente (6 / 4 / 2).
5. **Memoria Dinámica y Excepciones:** Gestión explícita de memoria mediante `new`, `delete` y `delete[]` (incluyendo destructores virtuales y bloqueo de copia `= delete` en `MemoriaNivel`), junto con validación mediante excepciones (`std::invalid_argument`, `std::out_of_range` y `std::runtime_error`) capturadas de forma segura en `main.cpp`.
6. **Audio y Multimedia:** Música de fondo en bucle (`musica_fondo.wav`) y 6 efectos de sonido de eventos (`impacto`, `campana`, `adoquin`, `comer`, `puerta` y `mortero`) embebidos mediante `recursos.qrc`.
