# Reflexión sobre el proyecto final de CS-300

## ¿Cuál fue el problema que estaba resolviendo en los proyectos de este curso?

En este proyecto desarrollé un sistema de asesoría de cursos para ABCU. El programa debía cargar la información desde un archivo, mostrar el catálogo en orden alfanumérico y permitir que un asesor consultara un curso junto con sus prerrequisitos. Sin embargo, el problema no se limitaba a leer y mostrar datos. También tuve que comprobar que cada línea incluyera un número y un título, que no hubiera cursos duplicados y que cada prerrequisito correspondiera a un curso del archivo. Al mismo tiempo, el proyecto me pedía comparar varias estructuras de datos para decidir cuál convenía utilizar según el tiempo de ejecución, la memoria y la dificultad de implementación.

## ¿Cómo abordó el problema? Considere por qué es importante comprender las estructuras de datos.

Para abordarlo, dividí el programa en cuatro tareas que incluyeron leer y validar el archivo, almacenar los cursos, buscar un curso e imprimir la lista ordenada. Luego trabajé con un vector, una tabla hash y un árbol binario de búsqueda. Al compararlos entendí mejor por qué la elección de una estructura cambia el funcionamiento de todo el programa. Con el vector, buscar un curso obliga a recorrer los elementos. El árbol permite obtener la lista ordenada mediante un recorrido en orden, aunque pierde eficiencia si queda desbalanceado. Por su parte, la tabla hash permite búsquedas de O(1) en promedio, pero sus claves deben ordenarse antes de imprimir el catálogo. Como los asesores necesitan cargar los datos y hacer consultas con frecuencia, elegí la tabla hash con encadenamiento para la versión final.

## ¿Cómo superó los obstáculos que encontró durante las actividades o el proyecto?

Cuando encontraba un obstáculo, trataba de reducirlo a un problema más concreto. La validación de los prerrequisitos fue uno de los primeros, porque un prerrequisito podía aparecer antes que su curso en el archivo. Para resolverlo, separé el proceso en dos etapas. Primero leí todos los cursos y después comprobé las referencias. Así, el resultado ya no dependía del orden de las líneas. También agregué validaciones para archivos vacíos, líneas incompletas, cursos repetidos y entradas de menú que no fueran números.

El manejo de la tabla hash trajo otros problemas. Usé encadenamiento para las colisiones y convertí los números de curso a mayúsculas para que las búsquedas fueran consistentes. La memoria dinámica exigió especial cuidado, ya que una copia incorrecta podía provocar una doble liberación. Por eso implementé un destructor, un constructor de copia y un operador de asignación con copia profunda. Por último, cambié la recarga para que los datos anteriores se conservaran si el nuevo archivo tenía errores.

## ¿De qué manera su trabajo en este proyecto ha ampliado su enfoque en el diseño de software y el desarrollo de programas?

Antes tendía a pensar primero en cómo escribir el código. Después de este proyecto, dedico más tiempo a entender los datos y las operaciones que el programa realizará. El análisis de complejidad me ayudó a sustentar mis decisiones en lugar de elegir una estructura solo porque me resultara familiar. También aprendí que una mejora en una operación puede complicar otra. Por ejemplo, la tabla hash agiliza las búsquedas, aunque añade trabajo cuando se necesita una lista ordenada. Ahora procuro considerar esas diferencias junto con los errores de entrada y el uso de memoria antes de decidir cómo construir una solución.

## ¿Cómo ha evolucionado su trabajo en este proyecto en la forma de escribir programas que sean de fácil mantenimiento, legibles y adaptables?

En la versión final organicé el código según las responsabilidades de cada parte. Funciones como `cargarCursos`, `imprimirListaOrdenada` e `imprimirInformacionCurso` tienen propósitos claros, mientras que la clase de la tabla hash reúne las operaciones relacionadas con esa estructura. Esta separación me permitió trabajar en una parte sin tener que repasar todo el programa. También usé nombres descriptivos y comentarios en los puntos que podían causar confusión, especialmente en las colisiones y la copia profunda. Si tuviera que modificar el programa más adelante, podría cambiar la validación o la impresión sin reescribir la tabla hash. Esa posibilidad de hacer cambios acotados es, para mí, una de las mejoras más importantes que surgieron de este proyecto.
