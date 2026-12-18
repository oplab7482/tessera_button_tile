# Tile de botones HA

Una tile para entidades `button` de Home Assistant. Muestra el icono y el nombre de la entidad, ejecuta `button.press` al tocarla y puede colorear la tarjeta según hasta cuatro coincidencias exactas de nombre.

## Configuración

1. Añade **HA Button Tile** a una pantalla en Tessera y compílala.
2. En Layout, añade la tile **Button** y selecciona una entidad de botón de Home Assistant.
3. Opcionalmente, escribe hasta cuatro nombres exactos y elige un color para cada regla. Activa **Invertir coincidencia** para aplicar una regla cuando el nombre de la entidad sea distinto al texto indicado. Un nombre vacío desactiva esa regla; si ninguna condición se cumple, se conserva el color normal elegido en Tessera.

## A tener en cuenta

- La tile sigue el nombre y el icono de la entidad cuando cambian. No utiliza el estado de la entidad.
- La coincidencia del nombre es exacta y distingue mayúsculas de minúsculas. Una regla invertida coincide con cualquier nombre no vacío distinto del indicado; por eso importa el orden y se aplica la primera regla que se cumple.
- El icono se lee del atributo `icon` de la entidad. Si no está en el conjunto de iconos incluido en Tessera, se muestra el icono genérico de botón.
- Al tocar la tile, se ejecuta la acción `button.press` de Home Assistant para la entidad seleccionada.
