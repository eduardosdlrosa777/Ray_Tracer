# Declaración de uso de Inteligencia Artificial

**Actividad:** Proyecto Final — Ray Tracer
**Fecha:** 7 de diciembre de 2026

**Integrantes**

- Arteaga Sánchez Danhe Mahetsi
- Martínez Reyes Víctor
- Sánchez de la Rosa Eduardo
- Sánchez Segura Luis Yamil Antonio
- Sosa Aranda Miguel

---

## 0. ¿Se usó IA en esta actividad?

- [ ] **No.**
- [x] **Sí.**

## 1. Herramienta(s) utilizada(s)

| Herramienta | Versión o modelo, si lo saben |
|---|---|
| Claude (Anthropic) | Modelo específico no registrado. |
| ChatGPT (OpenAI) | Modelo específico no registrado. |

## 2. Objetivo del uso

| Para qué la usamos | En qué parte del entregable |
|---|---|
| Aclarar conceptos de C++ (`.h` y `.cpp`, referencias `const`, alias de tipos, rutas de inclusión). | Implementación de los módulos. |
| Contrastar el planteamiento de algunos algoritmos con lo visto en clase. | Motor del ray tracer. |
| Diagnosticar errores de compilación al integrar los módulos. | Integración del proyecto. |
| Obtener sugerencias de pruebas unitarias con Google Test. | Pruebas. |

---

## 3. Prompts principales

Las siguientes formulaciones resumen las consultas realizadas.
No son transcripciones literales.

```text
Explica la diferencia entre declarar una función en un .h y definirla en un
.cpp, y por qué aparece "undefined reference" al enlazar.
```

```text
Revisa si este planteamiento es correcto según lo que pide la especificación
y qué casos límite debemos considerar.
```

```text
Al compilar el proyecto completo fallan varios archivos. Ayúdame a
identificar las causas.
```

```text
Propón pruebas con Google Test para estas funciones que cubran los casos
límite.
```

---

## 4. Cómo se incorporó o se descartó lo obtenido

| Qué produjo la herramienta | ¿Aceptado, modificado o descartado? | Por qué |
|---|---|---|
| Explicaciones de conceptos de C++. | Consultado como orientación. | Ayudó a organizar el código en `.h` y `.cpp` y a reutilizar clases entre módulos. |
| Revisión de planteamientos de algoritmos. | Modificado. | Se adaptó a las clases del equipo y se comprobó con lo visto en clase. |
| Diagnóstico de errores de integración. | Aceptado. | Cada responsable corrigió su módulo (nombres de tipos y de archivos). |
| Propuesta de pruebas unitarias. | Aceptado tras revisión. | Se revisaron y ajustaron antes de agregarlas. |

### 4.1. ¿Cómo verificaron que lo incorporado era correcto?

- Se ejecutaron las pruebas unitarias con Google Test.
- Se compararon algunos resultados con cálculos a mano en casos sencillos.
- Se renderizaron las escenas de prueba y se revisaron las imágenes.

---

## 5. Reflexión

### 5.1. ¿Qué limitación concreta observaron en esta actividad?

La herramienta no conocía las convenciones del equipo (nombres de clases y
métodos), así que parte de lo propuesto tuvo que adaptarse para que los
módulos encajaran entre sí.

### 5.2. ¿Qué harían distinto la próxima vez?

Acordar desde el inicio los nombres de clases y la forma de compilar el
proyecto completo, y conservar los prompts originales conforme se usan.

---

## Firma

Declaramos que entendemos y podemos explicar todo lo que entregamos,
independientemente de las herramientas que hayamos utilizado.

| Nombre | Número de cuenta |
|---|---|
| Arteaga Sánchez Danhe Mahetsi | 323122748 |
| Martínez Reyes Víctor | 323144834 |
| Sánchez de la Rosa Eduardo | 426008938 |
| Sánchez Segura Luis Yamil Antonio | 323028774 |
| Sosa Aranda Miguel | 323174826 |