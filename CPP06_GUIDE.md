# CPP06 - Guia de Estudio y Proyecto

Este documento resume que pide cada ejercicio del modulo CPP06, que conceptos debes dominar y como funciona tu implementacion actual.

## Vision General del Modulo

CPP06 se centra en conversiones de tipo en C++.
La idea principal es entender cuando usar:

- `static_cast`
- `reinterpret_cast`
- `dynamic_cast`

y que riesgos o garantias tiene cada uno.

---

## ex00 - Scalar Converter

### Objetivo del ejercicio

Construir una clase estatica que reciba un literal en forma de string y lo convierta a:

- `char`
- `int`
- `float`
- `double`

incluyendo pseudo-literales (`nan`, `+inf`, `-inf`, `nanf`, `+inff`, `-inff`) y casos imposibles.

### Conceptos que debes dominar

1. Clase utilitaria no instanciable (constructores privados + metodo estatico): evita crear objetos innecesarios y fuerza un uso tipo "herramienta", llamando solo a `ScalarConverter::convert(...)`.
2. Parseo seguro de texto numerico con `strtod`: permite convertir strings a numero real soportando signos, decimales y notacion cientifica sin escribir un parser manual.
3. Deteccion de errores de parseo con `endptr`: sirve para confirmar que todo el string fue consumido; asi detectas entradas invalidas como `12abc`.
4. Rango y validez de conversiones: cada tipo (`char`, `int`) tiene limites; si el valor sale de rango o no es entero cuando hace falta, la conversion debe marcarse como `impossible`.
5. Formato de salida para `float` y `double`: debes controlar precision y sufijos para respetar la salida esperada (`42.0f`, `42.0`, etc.).
6. Casos especiales IEEE (`NaN`, `inf`) con `std::isnan` y `std::isinf`: estos valores no se comportan como numeros normales y requieren tratamiento explicito.

### Funcionamiento del programa

Flujo en alto nivel:

1. `main` valida que haya exactamente 1 argumento.
2. Llama a `ScalarConverter::convert(literal)`.
3. `convert` detecta primero pseudo-literales.
4. Si no es pseudo-literal:
   - Si es un solo caracter no numerico, lo trata como `char`.
   - Si no, intenta parsearlo como numero real.
5. Si el parseo falla, imprime `impossible` para todos los tipos.
6. Si el parseo es valido, imprime cada conversion con reglas de rango y formato.

Reglas importantes de salida:

- `char`:
  - `impossible` si no es finito, no entero o esta fuera de 0..127.
  - `Non displayable` si esta en ASCII no imprimible (<32 o 127).
- `int`:
  - `impossible` si no es entero finito o sale de `INT_MIN..INT_MAX`.
- `float` y `double`:
  - Manejan `nan`/`inf`.
  - Si el valor es entero, se muestra con `.0`.

### Resultado de aprendizaje esperado

Al terminar ex00 debes poder justificar:

- Por que centralizar todo en `double` simplifica el flujo.
- Como decidir si una conversion es valida o imposible.
- Como evitar parseos parciales como `12abc`.

---

## ex01 - Serialization

### Objetivo del ejercicio

Implementar una clase `Serializer` con dos metodos estaticos:

- `serialize(Data*) -> uintptr_t`
- `deserialize(uintptr_t) -> Data*`

No se trata de guardar en disco ni convertir a bytes reales. Se trata de reinterpretar una direccion de memoria como entero y volverla a puntero.

### Conceptos que debes dominar

1. Diferencia entre representacion y contenido: una direccion en memoria representa donde vive un objeto, pero no contiene por si sola una copia del objeto.
2. `reinterpret_cast` y sus usos validos: se usa para reinterpretar bits entre tipos no relacionados; es potente pero debe usarse solo cuando entiendes exactamente la representacion.
3. Tipo `uintptr_t` (entero capaz de almacenar una direccion): garantiza que el puntero cabe en el entero sin truncarse, por eso es el tipo correcto para este ejercicio.
4. Por que este proceso no copia ni transforma el objeto: `serialize` y `deserialize` solo cambian la vista del mismo valor de direccion, el `Data` original sigue siendo el mismo en memoria.

### Funcionamiento del programa

Flujo actual de tu `main`:

1. Crea un `Data data` local con campos (`id`, `name`, `score`).
2. Llama a `Serializer::serialize(&data)` y obtiene un entero (`uintptr_t`).
3. Llama a `Serializer::deserialize(serialized)` y recupera un `Data*`.
4. Muestra direcciones y comprueba si son el mismo puntero.
5. Imprime contenido para verificar que apunta al mismo objeto.

Punto clave:

- `serialize` y `deserialize` son operaciones inversas de reinterpretacion.
- Si la direccion recuperada coincide, no hubo perdida de identidad del objeto.

### Resultado de aprendizaje esperado

Al terminar ex01 debes poder explicar:

- Que `reinterpret_cast` no convierte semantica de datos, solo interpreta bits.
- Por que `uintptr_t` es el tipo correcto para direcciones en este contexto.
- Que esta serializacion es academica, no una serializacion persistente real.

---

## ex02 - Identify Real Type

### Objetivo del ejercicio

Practicar RTTI y `dynamic_cast` para identificar el tipo real de un objeto derivado (`A`, `B`, `C`) accedido via `Base*` o `Base&`.

### Conceptos que debes dominar

1. Polimorfismo y herencia: permiten manipular objetos derivados (`A`, `B`, `C`) a traves de una interfaz comun (`Base`).
2. Necesidad de destructor virtual en la base: asegura destruccion correcta al hacer `delete` sobre un `Base*` que apunta a una clase derivada.
3. RTTI (Run-Time Type Information): mecanismo de C++ para conocer el tipo real del objeto en tiempo de ejecucion.
4. `dynamic_cast` con punteros (retorna `NULL` si falla): ideal cuando quieres comprobar tipo sin excepciones, usando una validacion simple por puntero nulo.
5. `dynamic_cast` con referencias (lanza `std::bad_cast` si falla): obliga a manejar errores con `try/catch`, util para demostrar diferencia semantica frente al caso de punteros.

### Funcionamiento del programa

Arquitectura:

- `Base` tiene destructor virtual.
- `A`, `B`, `C` heredan de `Base`.
- `generate()` crea aleatoriamente `new A`, `new B` o `new C`.
- `identify(Base*)` prueba cast a `A*`, `B*`, `C*` y detecta por `NULL`.
- `identify(Base&)` prueba cast a `A&`, `B&`, `C&` dentro de `try/catch`.

Flujo de `main`:

1. Inicializa semilla aleatoria (`std::srand(std::time(NULL))`).
2. Obtiene `Base*` desde `generate()`.
3. Identifica por puntero.
4. Identifica por referencia.
5. Libera memoria con `delete`.

### Resultado de aprendizaje esperado

Al terminar ex02 debes dominar:

- Cuando usar `dynamic_cast` en lugar de `static_cast`.
- Diferencia practica entre cast de puntero y cast de referencia.
- Por que una clase base polimorfica necesita al menos un metodo virtual.

---

## Checklist de Defensa (practico)

### ex00

- Explicar pseudo-literales y casos imposibles.
- Mostrar por que `char` puede ser `Non displayable`.
- Justificar parseo completo con `strtod` + `endptr`.

### ex01

- Explicar por que no hay copia de `Data`.
- Justificar `uintptr_t` y `reinterpret_cast`.
- Diferenciar este ejercicio de una serializacion real (archivo/red).

### ex02

- Explicar por que `Base` necesita destructor virtual.
- Explicar `dynamic_cast` puntero vs referencia.
- Defender uso de `try/catch` en `identify(Base&)`.

---

## Comandos utiles

Desde cada carpeta:

- `make re`
- `./convert <literal>` en ex00
- `./serializer` en ex01
- `./identify` en ex02

Con esto tienes una vista completa de objetivos, teoria y funcionamiento real de tu proyecto CPP06.
